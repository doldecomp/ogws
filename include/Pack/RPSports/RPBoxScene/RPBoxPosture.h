#ifndef RP_BOX_POSTURE_H
#define RP_BOX_POSTURE_H
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/RPSports/RPBoxScene/RPBoxMtxComplementer.h>

struct BoxDirectorPlayer;
struct BoxBallPhysics;

class BoxPostureState {
public:
    int current, next, last, previous;
    f32 frame, oldFrame;
    int counter;

    BoxPostureState() {
        next = -1;
        current = last = previous = -1;
        frame = oldFrame = 0.0f;
        counter = 0;
    }
    virtual ~BoxPostureState();
};

class BoxPostureBlend : public RPBoxMtxComplementer {
public:
    virtual ~BoxPostureBlend() {}
};

class BoxPostureSway {
    nw4r::math::VEC3 mOffset;
    f32 mPhase;
    f32 mUnknown10;
    f32 mRateA, mRateB;
    f32 mSplitA, mSplitB;
    f32 mRiseA, mFallA, mRiseB, mFallB;
    f32 mJitter, mUnknown38, mUnknown3C, mDrift;

public:
    BoxPostureSway()
        : mRateA(0.02f), mRateB(0.03f), mSplitA(0.6f), mSplitB(0.5f),
          mRiseA(0.5f), mFallA(0.5f), mRiseB(0.5f), mFallB(0.5f),
          mJitter(0.2f), mUnknown38(0.3f), mUnknown3C(0.2f) {}
    virtual ~BoxPostureSway();
    void Update(BoxDirectorPlayer* player);
    void Reset() {
        mPhase = 0.0f;
        mUnknown10 = 1.0f;
        mOffset = RPUtlDohMath::VEC3_ZERO;
        mDrift = 0.0f;
    }
};

class RPBoxPosture {
    friend class RPBoxCtrlCpu;
    friend class RPBoxGlove;
    BoxDirectorPlayer* mpPlayer;
    nw4r::math::MTX34 mGround;
    nw4r::math::MTX34 mWorld;
    nw4r::math::MTX34 mBase;
    nw4r::math::MTX34 mTarget;
    nw4r::math::VEC3 mOffset;
    BoxPostureBlend mBlend;
    BoxPostureSway* mpSway;
    BoxPostureState mState;
    nw4r::math::MTX34 mLocal;
    BoxBallPhysics* mpPhysics;
    u32 mUnk1C4;
    f32 mUnk1C8, mUnk1CC, mUnk1D0;
    nw4r::math::VEC3 mUnk1D4, mUnk1E0;
    f32 mUnk1EC, mUnk1F0;
    nw4r::math::VEC3 mUnk1F4, mUnk200, mUnk20C, mUnk218, mUnk224;
    nw4r::math::VEC3 mImpulse;
    f32 mTime, mStart, mDuration, mRecovery;
    f32 mUnk24C;
    nw4r::math::VEC3 mUnk250;
    f32 mUnk25C, mWeight, mUnk264;
    int mUnk268;
    f32 mUnk26C, mUnk270;

    inline void BlendPose(nw4r::math::MTX34& physics, nw4r::math::MTX34& result,
                          nw4r::math::MTX34& local);
public:
    explicit RPBoxPosture(BoxDirectorPlayer* player);
    virtual ~RPBoxPosture();
    f32 GetHeight() const;
    void GetMatrix(nw4r::math::MTX34* out) const;
    void ApplyImpulse(BoxDirectorPlayer* player, const nw4r::math::VEC3& impulse);
    void ApplyHit(const nw4r::math::VEC3& point, const nw4r::math::VEC3& direction,
                  f32 strength, f32 power, f32 torque);
    void UpdateMatrix();
    void UpdateGround();
    void InitializePose();
    void Reset();
};

#endif
