#ifndef RP_BOX_MTX_BLEND_PARTS_H
#define RP_BOX_MTX_BLEND_PARTS_H
#include <Pack/RPSports/RPBoxScene/RPBoxMtxBlend.h>

#include <nw4r/math.h>

namespace RPBoxMtxBlendParts {
struct BoxerState;

class Multi : public RPBoxMtxBlend {
public:
    Multi();
    virtual ~Multi() {}
    virtual void fn_802F5748();
    virtual void Reset();

private:
    f32 mPhase;
    s8 mIndex;
    f32 mScale;
    f32 mAngles[3];
    nw4r::math::MTX34 mStart;
    nw4r::math::MTX34 mTarget;
    nw4r::math::MTX34 mResult;
};

class Cycle : public RPBoxMtxBlend {
public:
    Cycle();
    virtual ~Cycle() {}
    virtual void fn_802F5748();
    virtual void Reset();
    void Update();

private:
    nw4r::math::MTX34 mMatrix;
};

class Turn : public RPBoxMtxBlend {
public:
    Turn();
    virtual ~Turn() {}
    virtual void fn_802F5748();
    virtual void Reset();
    void Update(const BoxerState& boxer);

private:
    nw4r::math::MTX34 mMatrix;
};
}

#endif
