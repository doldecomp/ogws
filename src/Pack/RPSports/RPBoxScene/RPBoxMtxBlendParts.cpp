#include <Pack/RPSports/RPBoxScene/RPBoxMtxBlendParts.h>
#include <Pack/RPUtility/RPUtlDohMath.h>


using namespace nw4r::math;

extern f32 lbl_804BDC30;
extern const s8 lbl_804C4E08[];

namespace RPBoxMtxBlendParts {
struct BoxerState {
    u8 unk_0x0[0x148];
    int side;
    u8 unk_0x14C[0x4D4 - 0x14C];
    int state;
};

Multi::Multi() : RPBoxMtxBlend(Clamp) {}

void Multi::fn_802F5748() {
    RPBoxMtxBlend::fn_802F5748();
}

void Multi::Reset() {
    RPBoxMtxBlend::Reset();
    mPhase = mAngles[0] = mAngles[1] = 0.0f;
    mAngles[2] = 0.0f;
    mScale = 1.0f;
    mIndex = -1;
    PSMTXIdentity(mTarget);
    PSMTXIdentity(mStart);
    PSMTXIdentity(mResult);
}

Cycle::Cycle() : RPBoxMtxBlend(Loop) {}

void Cycle::fn_802F5748() {
    RPBoxMtxBlend::fn_802F5748();
}

void Cycle::Reset() {
    RPBoxMtxBlend::Reset();
    PSMTXIdentity(mMatrix);
}

void Cycle::Update() {
    RPBoxMtxBlend::Advance(0.0f);
}

Turn::Turn() : RPBoxMtxBlend(Clamp) {}

void Turn::fn_802F5748() {
    RPBoxMtxBlend::fn_802F5748();
}

void Turn::Reset() {
    RPBoxMtxBlend::Reset();
    PSMTXIdentity(mMatrix);
}

static inline void BlendRotation(MTX34& result, const MTX34& start,
                                 const MTX34& target, f32 weight) {
    VEC3 pos(start._03, start._13, start._23);
    Quaternion rotation, a, b;
    C_QUATMtx(&a, start);
    C_QUATMtx(&b, target);
    C_QUATSlerp(&a, &b, &rotation, weight);
    PSMTXQuat(result, &rotation);
    result._03 = pos.x;
    result._13 = pos.y;
    result._23 = pos.z;
}

static inline void Approach(f32& out, f32 weight, f32 target, f32 step) {
    f32 delta = target - weight;
    if (FAbs(delta) <= step) {
        out = target;
    } else {
        out = weight + step * (delta > 0.0f ? 1.0f : -1.0f);
    }
}

void Turn::Update(const BoxerState& boxer) {
    static const _VEC3 angles = {0.0f, -1.403f, 0.0f};
    f32 target = 0.0f;
    if (boxer.state == 9) {
        target = 1.0f;
    }
    Approach(mWeight, mWeight, target, 0.2f * lbl_804BDC30);

    PSMTXRotRad(mMatrix, 'y', angles.y * lbl_804C4E08[boxer.side]);
    BlendRotation(mMatrix, RPUtlDohMath::MTX34_IDENT, mMatrix, mWeight);
}
}
