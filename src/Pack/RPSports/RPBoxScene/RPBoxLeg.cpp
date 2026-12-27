#include <Pack/RPSports/RPBoxScene/RPBoxLeg.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/RPSports/RPBoxScene/RPBoxCollider.h>

using namespace nw4r::math;

class BoxLegColliderBase : public RPBoxCollider {
protected:
    BoxLegColliderBase(RPBoxLegBody* body, RPBoxLeg* leg, u8 index)
        : mpBody(body), mpLeg(leg), mIndex(index) {}
    RPBoxLegBody* mpBody;
    RPBoxLeg* mpLeg;
    u8 mIndex;
};

class RPBoxLegCollider : public BoxLegColliderBase {
public:
    RPBoxLegCollider(RPBoxLegBody* body, RPBoxLeg* leg, u8 index)
        : BoxLegColliderBase(body, leg, index) {}
    virtual ~RPBoxLegCollider();
    virtual void Init();
    virtual void ResetMotion();
    virtual void VF_0x14();
    virtual bool VF_0x18();
    virtual void VF_0x1C(RPBoxCollider*, BoxCollisionContact*, f32);
    void SetIndex(int index) { mInitialIndex = index; }

};

class RPBoxLegBody {
    struct Slot {
        RPBoxLegCollider* collider;
        u8 unk4[0x38];
    };

public:
    void CreateColliders(RPBoxLeg* leg);
    f32 scale;
    u8 unk4[0x90 - 4];
    f32 force;
    u8 unk94[0xE8 - 0x94];
    u8 count;
    Slot* slots;
};

extern "C" {
void fn_802D87F4(RPBoxLegBase*, int, int, f32);
void fn_802D8820(RPBoxLegBase*, int, f32);
void fn_802D8BFC(RPBoxLegBase*, u32);
void fn_802D8C18(RPBoxLegBase*);
void fn_802D8C24(RPBoxLegBase*);
void fn_802D8E0C(RPBoxLegBase*);
void fn_802D8E28(RPBoxLegBase*);
void fn_801C1084(RPBoxLegBody*);
void fn_801C1220(RPBoxLegBody*, u8, const VEC3*, f32);
}

void RPBoxLegCollider::VF_0x1C(RPBoxCollider*, BoxCollisionContact* contact, f32) {
    VEC3 point;
    VEC3Add(&point, reinterpret_cast<const VEC3*>(&mCenter), contact->offset);
}

void RPBoxLegCollider::ResetMotion() {
    mUnk20 = 0;
    mAcceleration.x = mAcceleration.y = mAcceleration.z = 0.0f;
    mVelocity.x = mVelocity.y = mVelocity.z = 0.0f;
}

void RPBoxLegCollider::Init() {
    BoxCollisionInfo* info = new BoxCollisionInfo;
    info->flags = 0;
    info->type = 1;
    info->id = mIndex;
    info->owner = mpLeg;
    mpInfo = info;
}

void RPBoxLeg::EnableBlend(int enabled) {
    if (enabled) {
        mLegFlags |= 0x20;
        fn_802D87F4(this, 1, 1, 0.1f);
    } else {
        mLegFlags &= ~0x20;
        fn_802D8820(this, 1, 1.0f);
    }
}

void RPBoxLeg::ResetWeight(f32 weight) {
    mStep = 0;
    mWeight = weight;
    mUpper.SetWeight(0.0f);
    mLower.SetWeight(0.0f);
    mLegFlags &= ~0x80;
}

void RPBoxLeg::SetWeight(f32 weight) {
    mStep = 0;
    mWeight = weight;
    mUpper.SetWeight(weight);
    mLower.SetWeight(weight);
    if (weight > 0.0f) {
        mLegFlags |= 0x80;
        return;
    }
    mLegFlags &= ~0x80;
}

bool RPBoxLeg::IsBlending() const {
    return (mLegFlags & 0x80) != 0;
}

void RPBoxLeg::SetEvents(u32 events) {
    fn_802D8BFC(this, events);
}

void RPBoxLeg::UpdateImpact() {
    fn_802D8C24(this);
    mPosition.x = mMatrix._03;
    mPosition.y = mMatrix._13;
    mPosition.z = mMatrix._23;
    UpdateMatrices();
    VEC3Sub(&mDelta, &mPosition, &mPrevious);
    if (mEventFlags & 0x1000) {
        if (!(mLegFlags & 0x10)) {
            mImpact = 2.5f * PSVECMag(mDelta);
            if (mImpact < 0.0f) {
                mImpact = 0.0f;
            } else if (mImpact > 1.0f) {
                mImpact = 1.0f;
            }
        } else {
            mImpact = 0.0f;
        }
        mLegFlags |= 0x10;
    } else {
        mLegFlags &= ~0x10;
        mImpact = 0.0f;
    }
    mPrevious = mPosition;
}

void RPBoxLeg::FinishFrame() {
    fn_802D8C18(this);
    fn_801C1084(mpLegBody);
}

void RPBoxLeg::ApplyForce(f32 force) {
    mpBody->force += force * mpBody->scale;
}

void RPBoxLeg::ClearImpact() {
    fn_802D8E0C(this);
    mImpact = 0.0f;
}

void RPBoxLeg::Prepare() {
    fn_802D8E28(this);
}

void RPBoxLeg::Restart() {
    Reset();
    mLegFlags &= ~0x80;
}

void RPBoxLegBody::CreateColliders(RPBoxLeg* leg) {
    for (int i = 0; i < count; ++i) {
        slots[i].collider = new RPBoxLegCollider(this, leg, i);
        slots[i].collider->SetIndex(i);
        slots[i].collider->Init();
        VEC3 center(0.0f, 0.0f, 0.0f);
        fn_801C1220(this, i, &center, 0.0f);
    }
}

RPBoxLeg::RPBoxLeg(RPBoxBoxer* boxer, int side)
    : RPBoxLegBase(boxer), mSide(side), mpLegBody(NULL) {}

RPBoxLegState::~RPBoxLegState() {}
RPBoxLegCollider::~RPBoxLegCollider() {}
void RPBoxLegCollider::VF_0x14() {}
bool RPBoxLegCollider::VF_0x18() { return false; }
RPBoxLeg::~RPBoxLeg() {}
int RPBoxLeg::GetType() const { return 3; }

static inline void SetAxes(RPBoxMtxComplementer& blend, const VEC3* x, const VEC3* y) {
    if (x != NULL) {
        blend.GetStart()._00 = x->x;
        blend.GetStart()._10 = x->y;
        blend.GetStart()._20 = x->z;
    }
    if (y != NULL) {
        blend.GetStart()._01 = y->x;
        blend.GetStart()._11 = y->y;
        blend.GetStart()._21 = y->z;
    }
    RPUtlDohMath::MTX34Normalize(&blend.GetStart(), &blend.GetStart(), RPUtlDohMath::AxisOrder_YX);
}

void RPBoxLeg::UpdateMatrices() {
    mUpper.Update();
    mLower.Update();
    VEC3 upper, lower, axis, upperDir, lowerDir;
    upper.x = mUpper.GetResult()._03;
    upper.y = mUpper.GetResult()._13;
    upper.z = mUpper.GetResult()._23;
    lower.x = mLower.GetResult()._03;
    lower.y = mLower.GetResult()._13;
    lower.z = mLower.GetResult()._23;
    axis.x = mMatrix._00;
    axis.y = mMatrix._10;
    axis.z = mMatrix._20;
    VEC3Sub(&upperDir, &upper, &lower);
    PSVECNormalize(upperDir, upperDir);
    SetAxes(mUpper, &axis, &upperDir);
    VEC3Sub(&lowerDir, &lower, &mPosition);
    PSVECNormalize(lowerDir, lowerDir);
    SetAxes(mLower, &axis, &lowerDir);
    mUpper.Update();
    mLower.Update();
}
