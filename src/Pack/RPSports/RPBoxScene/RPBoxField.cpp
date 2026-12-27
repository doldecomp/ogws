#include <Pack/RPSports/RPBoxScene/RPBoxSound.h>
#include <Pack/RPSports/RPBoxScene/RPBoxField.h>
#include <Pack/RPSports/RPBoxScene/RPBoxCollider.h>
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>
#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>

class RPBoxFieldCollider : public RPBoxCollider {
public:
    RPBoxFieldCollider(RPBoxField* owner, u8 type) : mpOwner(owner), mType(type) {}
    virtual ~RPBoxFieldCollider();
    virtual void Init();
    virtual void ResetMotion();
    virtual void VF_0x1C(RPBoxCollider*, BoxCollisionContact*, f32);

private:
    RPBoxField* mpOwner;
    u8 mType;
};

struct BoxModelQueue {
    u32 unk0;
    u16 count;
    u16 unk6;
    RPGrpModel* models[];

    void Push(RPGrpModel* model) {
        models[count++] = model;
    }
};

extern BoxModelQueue* lbl_804BF6B8;
extern const u16 lbl_804C53D0;
extern "C" {
void fn_801C0FF4(RPBoxCollider*, RPBoxCollider*, f32);
void fn_801C01C8(RPBoxCollider*, RPBoxCollider*, f32);
}

const char* lbl_803C90B8[] = {
    "box_ring", "box_hall", "box_light", "box_corner_B", "box_corner_R",
    "box_corner_W1", "box_corner_W2", NULL,
};
const char* lbl_804BE8D8[] = {"box_gym", NULL};
const char* lbl_804BE8E0[] = {"box_ring", "box_gym"};
const char* lbl_803C90D8[] = {
    "EnvMain/scene_Light_MainGame.plight",
    "EnvMiniGame/scene_Light_MiniGame03.plight",
    "EnvMiniGame/scene_Light_MiniGame02.plight",
    "EnvMiniGame/scene_Light_MiniGame01.plight",
};
const char* lbl_804BE8E8[] = {
    "EnvMain/scene_Lm_MainGame.plmap", "EnvMiniGame/scene_Lm_MiniGame.plmap",
};
const char* lbl_804BE8F0[] = {
    "EnvMain/box_ring.pblm", "EnvMiniGame/box_gym.pblm",
};
const char* lbl_804BE8F8[] = {"box_rope", "box_rope_kage"};

RPBoxRope::RPBoxRope(u8 index) : mIndex(index) {
    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, RPBoxScene::GetStageFile("G3D/box_ring.brres"));
    for (int i = 0; i < 2; ++i) {
        mpModels[i] = RPGrpModel::Construct(handle, lbl_804BE8F8[i], 3, 0, 0);
        mpModels[i]->CreateRecord(lbl_804C53D0);
    }
}

RPBoxRope::Point::~Point() {}

RPBoxRope::Point::Point() {
    acceleration.x = acceleration.y = acceleration.z = 0.0f;
    velocity.x = velocity.y = velocity.z = 0.0f;
}

void RPBoxFieldCollider::VF_0x1C(RPBoxCollider*, BoxCollisionContact*, f32) {}

void RPBoxFieldCollider::ResetMotion() {
    mUnk20 = 0;
    mAcceleration.x = mAcceleration.y = mAcceleration.z = 0.0f;
    mVelocity.x = mVelocity.y = mVelocity.z = 0.0f;
}

void RPBoxFieldCollider::Init() {
    BoxCollisionInfo* info = new BoxCollisionInfo;
    info->flags = 1;
    info->mask = 0;
    info->type = mType;
    info->id = 0;
    info->owner = mpOwner;
    mpInfo = info;
}

bool RPBoxField::CheckFlag() const {
    return (mFlags & 4) != 0;
}

void RPBoxField::VF_0x24() {}

void RPBoxField::VF_0x20() {
    int i, j;
    switch (mMode) {
    case 0:
        for (i = 0; i < 7; ++i) {
            if (i <= 2) {
                mpModels[i]->UpdateFrame();
                mpModels[i]->Calc();
            }
            lbl_804BF6B8->Push(mpModels[i]);
        }
        for (i = 0; i < 4; ++i) {
            RPBoxRope* rope = mpRopes[i];
            for (j = 0; j < 2; ++j) {
                rope->mpModels[j]->Calc();
                lbl_804BF6B8->Push(rope->mpModels[j]);
            }
        }
        break;
    case 1:
        i = 7;
        mpModels[i]->Calc();
        lbl_804BF6B8->Push(mpModels[i]);
        lbl_804BF958->sound->HoldTraining();
        break;
    }
}

void RPBoxField::ResolveCollisions(RPBoxCollider* collider) {
    fn_801C0FF4(collider, mpFloor, 1.0f);
    switch (mMode) {
    case 0:
        break;
    case 1:
        for (int i = 0; i < 5; ++i) {
            fn_801C0FF4(collider, mpBounds[i], 1.0f);
        }
        break;
    }
}

void RPBoxField::TestCollisions(RPBoxCollider* collider) {
    fn_801C01C8(collider, mpFloor, 1.0f);
    switch (mMode) {
    case 0:
        break;
    case 1:
        for (int i = 0; i < 5; ++i) {
            fn_801C01C8(collider, mpBounds[i], 1.0f);
        }
        break;
    }
}

void RPBoxField::ResetRopes() {
    switch (mMode) {
    case 0:
        for (int i = 0; i < 4; ++i) {
            mpRopes[i]->Reset();
        }
        break;
    }
    mpFloor->ResetMotion();
}

void RPBoxField::VF_0x1C() {
    Vec center;
    f32 height = lbl_804BF958->roster->Get(0)->matrix.m[1][3];
    center.x = 0.0f;
    center.y = height;
    center.z = 0.0f;
    mpFloor->SetCenter(center);
}

void RPBoxField::VF_0x18() {
    switch (mMode) {
    case 0:
        UpdateRing();
        break;
    }
}

RPBoxField::~RPBoxField() {}

RPBoxField::RPBoxField() : mFlags(0) {
    for (int i = 0; i < 8; ++i) {
        mpModels[i] = NULL;
    }
}

RPBoxFieldState::~RPBoxFieldState() {}
RPBoxFieldCollider::~RPBoxFieldCollider() {}
RPBoxRope::~RPBoxRope() {}

extern f32 lbl_804BDC30;

void RPBoxField::SimulateRopes() {
    switch (mMode) {
    case 0:
        for (int i = 0; i < 4; ++i) {
            RPBoxRope* rope = mpRopes[i];
            Vec normal;
            PSVECCrossProduct(&rope->mAxis, &rope->mUp, &normal);
            for (int j = 1; j < 8; ++j) {
                RPBoxRope::Point& point = rope->mPoints[j];
                nw4r::math::VEC3 delta;
                delta.x = point.velocity.x + point.acceleration.x;
                delta.y = point.velocity.y + point.acceleration.y;
                delta.z = point.velocity.z + point.acceleration.z;
                if (PSVECMag(delta) > 0.0f) {
                    point.position += delta;
                    f32 step = -0.004f * lbl_804BDC30;
                    delta.x += normal.x * step;
                    delta.y += normal.y * step;
                    delta.z += normal.z * step;
                    point.rest.x += delta.x * 5.0f;
                    point.rest.y += delta.y * 5.0f;
                    point.rest.z += delta.z * 5.0f;
                }
            }
        }
        break;
    }
}
