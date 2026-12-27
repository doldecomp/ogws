#include <Pack/RPSports/RPBoxScene/RPBoxPosture.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBallPhysics.h>
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>
#include <Pack/RPSports/RPBoxScene/RPBoxCameraBase.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/RPUtility/RPUtlRandom.h>

using namespace nw4r::math;

extern f32 lbl_804BDC30;
extern "C" void fn_801BA284(BoxBallPhysics*, const VEC3&, f32, f32, f32);
extern "C" void fn_801BA41C(BoxBallPhysics*, const VEC3&, const VEC3&, f32, f32);

static RPBoxCurve sPostureCurve(3.0f, 0.5f);

static inline f32 Blend(f32 a, f32 b, f32 t) {
    return a * (1.0f - t) + b * t;
}

void BoxPostureSway::Update(BoxDirectorPlayer* player) {
    f32 weight = 1.0f - player->postureInput->weight;
    f32 rate = Blend(mRateA, mRateB, weight);
    mPhase += rate * lbl_804BDC30;
    if (mPhase > 2.0f) {
        mPhase -= 2.0f;
        mDrift += mJitter * (2.0f * (RPUtlRandom::getF32() - 0.5f));
    }
    f32 split = Blend(mSplitA, mSplitB, weight);
    f32 phase = mPhase;
    if (phase > 1.0f) {
        phase -= 1.0f;
    }
    f32 amplitude, angle;
    if (phase <= split) {
        angle = phase / split;
        amplitude = Blend(mRiseA, mRiseB, weight);
    } else {
        angle = 1.0f + (phase - split) / (1.0f - split);
        amplitude = Blend(mFallA, mFallB, weight);
    }
    mOffset.y = amplitude * SinFIdx(40.7436638f * (3.1415927f * angle));
}

f32 RPBoxPosture::GetHeight() const {
    return 5.1f;
}

void RPBoxPosture::GetMatrix(MTX34* out) const {
    mpPhysics->GetMatrix(out);
}

void RPBoxPosture::ApplyImpulse(BoxDirectorPlayer* player, const VEC3& impulse) {
    if (mState.current != 2) {
        mImpulse = impulse;
        if (PSVECMag(mImpulse) > 0.0f) {
            VEC3 world;
            VEC3TransformNormal(&world, &player->localMatrix, &mImpulse);
            fn_801BA284(mpPhysics, world, 0.0f, 0.0f, 1.0f);
            mImpulse = RPUtlDohMath::VEC3_ZERO;
        }
    }
}

void RPBoxPosture::ApplyHit(const VEC3& point, const VEC3& direction,
                            f32 strength, f32 power, f32 torque) {
    mStart = 0.0f;
    mDuration = 16.0f * strength;
    mRecovery = 20.0f * strength;
    mTime = 0.0f;
    f32 t = strength * 0.05f;
    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }
    f32 p = t * power;
    f32 q = t * torque;
    f32 force = Blend(6.0f, 12.0f, p);
    f32 spin = Blend(0.1f, 0.22f, q);
    BoxBallPhysics* body = mpPhysics;
    VEC3 delta(point.x - body->position.x, point.y - body->position.y,
               point.z - body->position.z);
    fn_801BA41C(body, delta, direction, 0.0f, spin);
    body = mpPhysics;
    body->lateral += direction.x * force;
    body->vertical += direction.y * force;
    body->depth += direction.z * force;
}

inline void RPBoxPosture::BlendPose(MTX34& physics, MTX34& result, MTX34& local) {
    mpPhysics->GetMatrix(&physics);
    physics._03 = physics._23 = 0.0f;
    PSMTXCopy(mLocal, local);
    PSMTXConcat(physics, local, result);
    PSMTXCopy(mBase, mBlend.GetStart());
    mBlend.Update();
    PSMTXConcat(result, mBlend.GetResult(), result);
    PSMTXConcat(mpPlayer->matrix, result, mWorld);
    const MTX34& body = mpPlayer->body->matrix;
    f32 weight = 1.0f - mWeight;
    VEC3 position(mWorld._03, mWorld._13, mWorld._23);
    Quaternion rotation, a, b;
    C_QUATMtx(&a, mWorld);
    C_QUATMtx(&b, body);
    C_QUATSlerp(&a, &b, &rotation, weight);
    PSMTXQuat(mWorld, &rotation);
    mWorld._03 = position.x;
    mWorld._13 = position.y;
    mWorld._23 = position.z;
}

void RPBoxPosture::UpdateMatrix() {
    MTX34 physics, result, local;
    BlendPose(physics, result, local);
}

void RPBoxPosture::UpdateGround() {
    VEC3 position = mpPhysics->position;
    position.y = 0.0f;
    mGround._03 = position.x;
    mGround._13 = position.y;
    mGround._23 = position.z;
}

void RPBoxPosture::InitializePose() {
    Reset();
    MTX34 local, result, physics;
    BlendPose(physics, result, local);
}

RPBoxPosture::RPBoxPosture(BoxDirectorPlayer* player)
    : mpPlayer(player), mpSway(NULL), mpPhysics(NULL) {
    mpSway = new BoxPostureSway();
    mpPhysics = new BoxBallPhysics;
}

BoxPostureState::~BoxPostureState() {}
BoxPostureSway::~BoxPostureSway() {}
RPBoxPosture::~RPBoxPosture() {}

extern "C" void fn_801BA6B0(BoxBallPhysics*, f32, f32, f32, f32);
extern const VEC3 lbl_803915AC;

void RPBoxPosture::Reset() {
    mpSway->Reset();
    PSMTXIdentity(mGround);
    PSMTXIdentity(mLocal);
    PSMTXIdentity(mBase);
    PSMTXIdentity(mTarget);
    PSMTXIdentity(mWorld);
    mState.last = mState.previous = mState.next = -1;
    mState.frame = mState.oldFrame = 0.0f;
    mState.counter = 0;
    mState.current = mState.next = 0;
    mUnk1EC = -1.0f;
    mUnk1F0 = 0.0f;
    mUnk1E0 = mUnk200 = mUnk1F4 = RPUtlDohMath::VEC3_ZERO;
    mTime = mStart = -1.0f;
    mDuration = mRecovery = 0.0f;
    mUnk24C = 1.0f;
    mUnk20C = mUnk218 = mUnk224 = RPUtlDohMath::VEC3_ZERO;
    mOffset = RPUtlDohMath::VEC3_ZERO;
    mImpulse = RPUtlDohMath::VEC3_ZERO;
    mUnk1D4 = RPUtlDohMath::VEC3_ZERO;
    mBlend.Reset();
    mpPhysics->Reset();
    BoxBallPhysics* initial = mpPhysics;
    initial->position.y = GetHeight();
    BoxBallPhysics* physics = mpPhysics;
    physics->mass = 2.0f;
    physics->inverseMass = 0.5f;
    fn_801BA6B0(mpPhysics, lbl_803915AC.x, lbl_803915AC.y, lbl_803915AC.z, 1.0f);
    mUnk1D0 = 0.0f;
    mUnk1C8 = 1.0f;
    mUnk1CC = 0.0f;
    mUnk25C = 1.0f;
    mWeight = 1.0f;
    mUnk26C = 0.0f;
    mUnk264 = 0.0f;
    mUnk268 = 0;
    mUnk250 = RPUtlDohMath::VEC3_ZERO;
    mUnk270 = 0.0f;
}
