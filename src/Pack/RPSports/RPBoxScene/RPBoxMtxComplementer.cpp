#include <Pack/RPSports/RPBoxScene/RPBoxMtxComplementer.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

using namespace nw4r::math;

static inline void Interpolate(MTX34& result, const MTX34& start,
                               const MTX34& target, f32 weight) {
    if (weight <= 0.0f) {
        PSMTXCopy(start, result);
    } else if (weight >= 1.0f) {
        PSMTXCopy(target, result);
    } else {
        VEC3 pos;
        Quaternion rotation, a, b;
        pos.z = (1.0f - weight) * start._23 + weight * target._23;
        pos.y = (1.0f - weight) * start._13 + weight * target._13;
        pos.x = (1.0f - weight) * start._03 + weight * target._03;
        C_QUATMtx(&a, start);
        C_QUATMtx(&b, target);
        C_QUATSlerp(&a, &b, &rotation, weight);
        PSMTXQuat(result, &rotation);
        result._03 = pos.x;
        result._13 = pos.y;
        result._23 = pos.z;
    }
}

void RPBoxMtxComplementer::Reset() {
    PSMTXIdentity(mResult);
    PSMTXIdentity(mTarget);
    PSMTXIdentity(mStart);
    mMode = Blend;
    mWeight = 0.0f;
}

void RPBoxMtxComplementer::Update() {
    switch (mMode) {
    case Blend:
        Interpolate(mResult, mStart, mTarget, mWeight);
        break;
    case PreserveY:
        Interpolate(mResult, mStart, mTarget, mWeight);
        VEC3 up;
        up.x = mStart._01;
        up.y = mStart._11;
        up.z = mStart._21;
        mResult._01 = up.x;
        mResult._11 = up.y;
        mResult._21 = up.z;
        RPUtlDohMath::MTX34Normalize(&mResult, &mResult, RPUtlDohMath::AxisOrder_YZ);
        break;
    }
}
