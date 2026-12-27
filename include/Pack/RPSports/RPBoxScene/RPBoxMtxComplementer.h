#ifndef RP_BOX_MTX_COMPLEMENTER_H
#define RP_BOX_MTX_COMPLEMENTER_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

class RPBoxMtxComplementer {
public:
    enum Mode { Blend, PreserveY };
    void Reset();
    void Update();
    void SetWeight(f32 weight) { mWeight = weight; }
    nw4r::math::MTX34& GetStart() { return mStart; }
    const nw4r::math::MTX34& GetResult() const { return mResult; }

private:
    Mode mMode;
    nw4r::math::MTX34 mTarget;
    nw4r::math::MTX34 mStart;
    f32 mWeight;
    nw4r::math::MTX34 mResult;
};
#endif
