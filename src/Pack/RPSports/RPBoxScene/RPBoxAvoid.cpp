#include <Pack/RPSports/RPBoxScene/RPBoxAvoid.h>
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>

extern f32 lbl_804BDC30;

struct BoxCollisionInfo {
    u32 flags;
    u16 mask;
    u8 type;
    u16 id;
    RPBoxAvoid* owner;
};

class RPBoxCollider {
protected:
    u8 mFlags;
    u8 mEnabled;
    int mShape;
    Vec mCenter;
    Vec mSize;
    u32 mUnk20;
    Vec mVelocity;
    Vec mAcceleration;
    u32 mUnk3C;
    BoxCollisionInfo* mpInfo;
    f32 mRadius;
    u8 mUnk48[0x14];

public:
    RPBoxCollider() {
        mFlags = 0;
        mEnabled = 1;
        mShape = 0;
        mCenter.x = 0.0f;
        mCenter.y = 0.0f;
        mCenter.z = 0.0f;
        mSize.x = 0.0f;
        mSize.y = 0.0f;
        mSize.z = 0.0f;
        mAcceleration.x = mAcceleration.y = mAcceleration.z = 0.0f;
        mVelocity.x = mVelocity.y = mVelocity.z = 0.0f;
        mpInfo = NULL;
    }
    virtual ~RPBoxCollider() {}
    virtual void Init();
    virtual void ResetMotion();
    virtual void VF_0x14();
    virtual bool VF_0x18();
    virtual void VF_0x1C();

    void SetSphere(f32 radius) {
        mShape = 1;
        mRadius = radius;
        if (!(mFlags & 1)) {
            mSize.x = mSize.y = mSize.z = radius;
        }
    }

    void SetCenter(const Vec& center) {
        mCenter.x = center.x;
        mCenter.y = center.y;
        mCenter.z = center.z;
    }
};

class RPBoxAvoidCollider : public RPBoxCollider {
public:
    explicit RPBoxAvoidCollider(RPBoxAvoid* owner) : mpOwner(owner) {
        BoxCollisionInfo* info = new BoxCollisionInfo;
        info->flags = 0;
        info->mask = 0xFF;
        info->type = 7;
        info->id = 0;
        info->owner = mpOwner;
        mpInfo = info;
    }
    virtual ~RPBoxAvoidCollider() {}
    virtual void VF_0x1C();

private:
    RPBoxAvoid* mpOwner;
};

RPBoxAvoid::RPBoxAvoid() {
    mNextState = -1;
    mState = mLastState = mPreviousState = -1;
    mTime = mLastTime = 0.0f;
    mCounter = 0;
    mpCollider = NULL;
    mpCollider = new RPBoxAvoidCollider(this);
    mpCollider->Init();
}

inline void RPBoxAvoid::ResetState() {
    mLastState = mPreviousState = -1;
    mCounter = 0;
    mTime = mLastTime = 0.0f;
    mState = mNextState = 0;
}

void RPBoxAvoid::Reset() {
    ResetState();
    mEnabled = false;
}

inline void RPBoxAvoid::AdvanceState(f32 step) {
    mLastTime = mTime;
    if (mNextState != -1) {
        int current = mState;
        if (mNextState != current) {
            mLastState = current;
            mState = mNextState;
        }
        mNextState = -1;
    }

    int& before = mLastState;
    if (mState != before) {
        mPreviousState = mLastState;
        mTime = mLastTime = 0.0f;
        mCounter = 0;
    } else {
        mTime += step;
    }
    mLastState = mState;
}

void RPBoxAvoid::Update(const Vec& position, const Mtx world, const Mtx local,
                        bool active) {
    if (!mEnabled || !(lbl_804BF958->rules->flags & 8)) {
        ResetState();
        return;
    }

    if (active) {
        if (mState == 2) {
            mNextState = 4;
        }
    } else if (mState != 4) {
        mNextState = 1;
    }

    AdvanceState(lbl_804BDC30);
    f32 time = mTime;
    switch (GetState()) {
    case 0:
        break;
    case 1:
        if (time >= 30.0f) {
            mNextState = 2;
        }
        break;
    case 2:
        PSMTXMultVec(local, &position, &mLocalPosition);
        break;
    case 4:
        mpCollider->SetSphere(2.0f);
        break;
    case 3:
        mpCollider->SetSphere(4.0f);
        break;
    }

    Vec center;
    PSMTXMultVec(world, &mLocalPosition, &center);
    mpCollider->SetCenter(center);
}

void RPBoxAvoidCollider::VF_0x1C() {}
