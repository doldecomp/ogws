#include <Pack/RPSports/RPBoxScene/RPBoxBallManager.h>
#include <Pack/RPSports/RPBoxScene/RPBoxCollider.h>
#include <Pack/RPSports/RPBoxScene/RPBoxField.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

using namespace nw4r::math;
class RPSysEffect;

struct BoxBallPhysics {
    f32 Mass() const { return mass; }
    void Gravity(f32 g) { vertical -= g * Mass(); }
    f32 mass;
    u8 pad[0x90 - 4];
    f32 vertical;
    u8 pad94[0xE4 - 0x94];
    virtual ~BoxBallPhysics();
    virtual void Reset();
};

struct BoxBallState : BoxBallStateData {
    BoxBallState() { Init(); }
    virtual ~BoxBallState();
};

class RPBoxBallCollider : public RPBoxCollider {
public:
    explicit RPBoxBallCollider(RPBoxBall* ball);
    virtual ~RPBoxBallCollider();
    virtual void Init();
    virtual void VF_0x1C(RPBoxCollider*, BoxCollisionContact*, f32);

    bool Moving() const { return int(mUnk20) == 1; }
    void Sum(VEC3& out) const {
        out.x = mVelocity.x + mAcceleration.x;
        out.y = mVelocity.y + mAcceleration.y;
        out.z = mVelocity.z + mAcceleration.z;
    }
private:
    RPBoxBall* owner;
};

class RPBoxBall {
public:
    RPBoxBall(u8 i, RPBoxBallManager* manager)
        : id(i), type(0), parent(manager), model(NULL), shadow(NULL) {
        collider = new RPBoxBallCollider(this);
        physics = new BoxBallPhysics;
    }
    void Reset() {
        physics->Reset();
        state.Reset();
    }
    f32 GravityRate() const { return !hit ? 0.08f : 0.3f; }
    void ApplyGravity() {
        if (!Pending()) return;
        if (Current() == 2) {
            f32 gravity = GravityRate();
            physics->Gravity(gravity);
        }
        flags = 0;
    }
    int Current() const { return state.current; }
    bool Active() const { return state.current == 1 || state.current == 2; }
    bool Pending() const { return Active() || state.next == 1; }
    u8 id;
    int type;
    RPBoxBallManager* parent;
    u32 unknownC;
    RPGrpModel* model;
    RPGrpModel* shadow;
    BoxBallPhysics* physics;
    RPSysEffect* effect;
    RPBoxBallCollider* collider;
    BoxBallState state;
    VEC3 position;
    u16 flags;
    u8 status;
    bool enabled, hit;
    int result, unknown5C;
};

inline RPBoxBallCollider::RPBoxBallCollider(RPBoxBall* ball) : owner(ball) {
    BoxCollisionInfo* info = new BoxCollisionInfo;
    info->flags = 3;
    info->mask = owner->id;
    info->type = 0;
    info->id = 0;
    info->owner = owner;
    mpInfo = info;
}

extern "C" {
void fn_802FA478(RPBoxBall*);
void fn_802FA3A4(RPBoxBall*, BoxDirectorPlayer*);
void fn_801C01C8(RPBoxCollider*, RPBoxCollider*, f32);
void fn_801BA284(BoxBallPhysics*, const VEC3&, f32, f32, f32);
void fn_802FB494(RPBoxBallManager*);
}
extern const f32 lbl_80390FE8[][11];

void RPBoxBallManager::Start() { state.next = 1; }
void RPBoxBallManager::Stop() { state.next = 5; }

RPBoxBallCollider::~RPBoxBallCollider() {}
BoxBallManagerState::~BoxBallManagerState() {}

RPBoxBallManager::RPBoxBallManager() {
    for (int i = 0; i < 128; ++i) {
        balls[i] = new RPBoxBall(i, this);
    }
}

RPBoxBallManager::~RPBoxBallManager() {}
void RPBoxBallManager::Create() {}

void RPBoxBallManager::Reset() {
    for (int i = 0; i < 128; ++i) {
        balls[i]->Reset();
    }
    state.Reset();
    mode = 0;
    speed = 1;
    ended = false;
    delay = 10;
    timer = 0;
    for (int i = 0; i < 2; ++i) {
        PSMTXIdentity(matrices[i]);
        index[i] = 0;
        positions[i] = RPUtlDohMath::VEC3_ZERO;
        directions[i] = RPUtlDohMath::AXIS_ZP;
    }
    for (int i = 0; i < 4; ++i) {
        slots[i].type = 0;
        slots[i].time = 0;
    }
    ready = false;
    count = 0;
    frame = 0;
    shots = 0;
    misses = 0;
    fn_802FB494(this);
}

void RPBoxBallManager::VF_0x1C() {
    for (int i = 0; i < 128; ++i) {
        balls[i]->ApplyGravity();
    }
}

void RPBoxBallManager::VF_0x20() {
    for (int i = 0; i < 128; ++i) fn_802FA478(balls[i]);
}

void RPBoxBallManager::TestField(BoxManagedObject* field) {
    for (int i = 0; i < 128; ++i) {
        if (balls[i]->state.current == 2) {
            reinterpret_cast<RPBoxField*>(field)->TestCollisions(balls[i]->collider);
        }
    }
}

void RPBoxBallManager::TestPlayer(BoxDirectorPlayer* player) {
    for (int i = 0; i < 128; ++i) {
        if (balls[i]->state.current == 2) fn_802FA3A4(balls[i], player);
    }
}

void RPBoxBallManager::TestBalls() {
    for (int i = 0; i < 128; ++i) {
        if (balls[i]->state.current != 2) continue;
        for (int j = i + 1; j < 128; ++j) {
            if (balls[j]->state.current == 2) {
                fn_801C01C8(balls[i]->collider, balls[j]->collider, 0.5f);
            }
        }
    }
}

void RPBoxBallManager::UpdatePhysics() {
    for (int i = 0; i < 128; ++i) {
        RPBoxBall* ball = balls[i];
        if (ball->state.current != 2 || !ball->collider->Moving()) continue;
        VEC3 sum;
        ball->collider->Sum(sum);
        fn_801BA284(ball->physics, sum, lbl_80390FE8[ball->type][4],
                    lbl_80390FE8[ball->type][5], 1.0f);
    }
}

bool RPBoxBallManager::IsDone() const {
    for (int i = 0; i < 128; ++i) {
        if (balls[i]->Pending() && !balls[i]->result) return false;
    }
    return true;
}

BoxBallState::~BoxBallState() {}
void RPBoxBallCollider::Init() {}
