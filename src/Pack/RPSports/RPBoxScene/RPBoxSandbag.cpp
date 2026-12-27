#include <Pack/RPSports/RPBoxScene/RPBoxSandbag.h>
#include <Pack/RPSports/RPBoxScene/RPBoxCollider.h>
#include <Pack/RPSports/RPBoxScene/RPBoxField.h>
#include <Pack/RPSports/RPBoxScene/RPBoxLifeRing.h>
#include <Pack/RPSports/RPBoxScene/RPBoxPunch.h>
#include <Pack/RPSports/RPBoxScene/RPBoxLeg.h>
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>

using namespace nw4r::math;

struct BoxBagState : BoxBallStateData {
    BoxBagState() { Init(); }
    virtual ~BoxBagState();
};

class BoxBagBody;
class BoxBagColliderBase : public RPBoxCollider {
protected:
    BoxBagColliderBase(BoxBagBody* body, RPBoxBag* bag, u8 index)
        : mpBody(body), mpBag(bag), mIndex(index) {}
    BoxBagBody* mpBody;
    RPBoxBag* mpBag;
    u8 mIndex;
};

class BoxBagCollider : public BoxBagColliderBase {
public:
    BoxBagCollider(BoxBagBody* body, RPBoxBag* bag, u8 index)
        : BoxBagColliderBase(body, bag, index) {}
    virtual ~BoxBagCollider();
    virtual void Init();
    virtual void VF_0x1C(RPBoxCollider*, BoxCollisionContact*, f32);
    void SetIndex(int index) { mInitialIndex = index; }
};

class BoxBagBody {
    struct Slot {
        BoxBagCollider* collider;
        u8 unk4[0x38];
    };

public:
    void CreateColliders(RPBoxBag* bag);
    u8 unk0[0x68];
    VEC3 position;
    u8 unk74[0xE8 - 0x74];
    u8 count;
    Slot* slots;
};

struct BoxBagTarget : BoxPunchTarget {
    virtual void GetOffset(VEC3&, const VEC3&, const VEC3&) = 0;
};

class RPBoxBag : public IRPGrpModelCallback, public BoxBagTarget {
public:
    RPBoxBag(RPBoxSandbag*, u8);
    virtual ~RPBoxBag();
    virtual void EditWorldMtx(RPGrpModel*);
    virtual bool Hit(RPBoxPunch*, f32, f32);
    virtual void GetOffset(VEC3&, const VEC3&, const VEC3&);
    bool Active() const { return state.current != 0 && state.current != 1; }
    bool Falling() const { return state.current == 4 || state.next == 4 || state.current == 3; }
    void Simulate();
    void Draw();
    inline void DrawShadow();
    void LoadResource();
    void Reset() {
        state.Reset();
        life = previousLife = 1.0f;
        scale = 1.0f;
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)
            ->GetDrawPathShadowTexture()->SetTexture(shadow);
    }
    u8 index;
    RPBoxSandbag* manager;
    u8 unk10[0x18];
    RPGrpShadowTexture* shadow;
    BoxBagState state;
    u8 unk4C[0x88 - 0x4C];
    BoxBagBody* body;
    u8 unk8C[0x10];
    f32 life;
    u32 unkA0;
    f32 previousLife, scale;
    u8 unkAC[0xC];
    f32 shadowWeight;
    u8 unkBC[0x110 - 0xBC];
};

extern "C" {
void fn_801C1220(BoxBagBody*, u8, const VEC3*, f32);
int fn_801C0D90(BoxBagBody*, VEC3*);
void fn_801BA284(BoxBagBody*, const VEC3&, f32, f32, f32);
void fn_801C0F28(BoxBagBody*, BoxBagBody*, f32);
}
extern const f32 lbl_804C53F8[2];

void BoxBagCollider::Init() {
    BoxCollisionInfo* info = new BoxCollisionInfo;
    info->flags = 2;
    info->mask = mpBag->index;
    info->id = mIndex;
    info->owner = mpBag;
    mpInfo = info;
}

void BoxBagBody::CreateColliders(RPBoxBag* bag) {
    for (int i = 0; i < count; ++i) {
        slots[i].collider = new BoxBagCollider(this, bag, i);
        slots[i].collider->SetIndex(i);
        slots[i].collider->Init();
        VEC3 center(0.0f, 0.0f, 0.0f);
        fn_801C1220(this, i, &center, 0.0f);
    }
}

BoxBagState::~BoxBagState() {}

bool RPBoxSandbag::IsDone() const { return session.current == 2; }

bool RPBoxSandbag::GetPosition(VEC3& out) const {
    if (current != NULL) {
        out = current->body->position;
        return true;
    }
    return false;
}

void RPBoxSandbag::VF_0x24() {}

void RPBoxSandbag::UpdatePhysics() {
    RPBoxBag* bag;
    for (int i = 0; i < 4; ++i) {
        bag = bags[i];
        VEC3 sum;
        if (bag->Active() && fn_801C0D90(bag->body, &sum)) {
            fn_801BA284(bag->body, sum, lbl_804C53F8[0], lbl_804C53F8[1], 1.0f);
        }
    }
}

void RPBoxSandbag::TestBags() {
    for (int i = 0; i < 4; ++i) {
        if (!bags[i]->Active() || bags[i] == current) continue;
        for (int j = i + 1; j < 4; ++j) {
            if (bags[j]->Active() && bags[j] != current) {
                fn_801C0F28(bags[i]->body, bags[j]->body, 0.5f);
            }
        }
    }
}

void RPBoxSandbag::TestField(BoxManagedObject* field) {
    for (int i = 0; i < 4; ++i) {
        if (bags[i]->Active() && bags[i]->Falling()) {
            reinterpret_cast<RPBoxField*>(field)->ResolveCollisions(
                reinterpret_cast<RPBoxCollider*>(bags[i]->body));
        }
    }
}

void RPBoxSandbag::Simulate() {
    for (int i = 0; i < 4; ++i) {
        if (bags[i]->Active()) bags[i]->Simulate();
    }
}

void RPBoxSandbag::VF_0x20() {
    for (int i = 0; i < 4; ++i) {
        if (bags[i]->Active()) bags[i]->Draw();
    }
}

void RPBoxSandbag::VF_0x1C() {}

void RPBoxSandbag::Reset() {
    for (int i = 0; i < 4; ++i) {
        bags[i]->Reset();
    }
    current = NULL;
    session.Reset();
    timer = 0;
    counter = 0;
    round.Reset();
    life->Reset();
    hits = score = 0;
}

void RPBoxSandbag::LoadResource() {
    for (int i = 0; i < 4; ++i) {
        bags[i]->LoadResource();
    }
    life = new RPBoxLifeRing();
    life->Create(0, 1);
}

void RPBoxSandbag::Create() {}
RPBoxSandbag::~RPBoxSandbag() {}

RPBoxSandbag::RPBoxSandbag() : color((GXColor){145, 125, 115, 255}) {
    for (int i = 0; i < 4; ++i) {
        bags[i] = new RPBoxBag(this, i);
    }
}

BoxBagRound::~BoxBagRound() {}
BoxBagSession::~BoxBagSession() {}
BoxBagCollider::~BoxBagCollider() {}
RPBoxBag::~RPBoxBag() {}
void RPBoxSandbag::Stop() { session.next = 2; }
void RPBoxSandbag::Start() { session.next = 1; }

class BoxBagArm : public RPBoxLegBase {
public:
    u8 unk148[0xC];
    RPBoxCollider* collider;
};

extern "C" void fn_802D0C84(BoxBagArm*, int);
extern "C" int fn_801C0FF4(RPBoxCollider*, RPBoxCollider*, f32);
extern "C" void DrawQuad__Q23EGG13ShadowTextureCFRCQ34nw4r4math5MTX34RC8_GXColor(
    RPGrpShadowTexture*, const MTX34&, const GXColor&);

static inline void CheckPlayer(RPBoxBag* bag, BoxDirectorPlayer* player) {
    BoxBagArm* arm;
    for (int j = 0; j < 2; ++j) {
        arm = reinterpret_cast<BoxBagArm*>(player->actions[j]);
        fn_802D0C84(arm, 0);
        if (!arm->IsBlending()) continue;
        for (int k = 0; k < 4; ++k) {
            if (fn_801C0FF4(reinterpret_cast<RPBoxCollider*>(bag->body),
                            arm->collider, 0.5f)) {
                arm->SetEvents(0x400);
            }
        }
    }
}

void RPBoxSandbag::TestPlayer(BoxDirectorPlayer* player) {
    for (int i = 0; i < 4; ++i) {
        if (bags[i]->Active()) CheckPlayer(bags[i], player);
    }
}

inline void RPBoxBag::DrawShadow() {
    MTX34 transform;
    PSMTXScale(transform, 80.0f, 1.0f, 80.0f);
    PSMTXTransApply(transform, transform, body->position.x, 0.1f, body->position.z);
    f32 weight = shadowWeight * (1.0f - scale);
    GXColor tint;
    tint.r = 255.0f * (1.0f - weight) + manager->color.r * weight;
    tint.g = 255.0f * (1.0f - weight) + manager->color.g * weight;
    tint.b = 255.0f * (1.0f - weight) + manager->color.b * weight;
    tint.a = manager->color.a;
    DrawQuad__Q23EGG13ShadowTextureCFRCQ34nw4r4math5MTX34RC8_GXColor(
        shadow, transform, tint);
}

void RPBoxSandbag::DrawShadows() {
    for (int i = 0; i < 4; ++i) {
        if (bags[i]->Active()) bags[i]->DrawShadow();
    }
}
