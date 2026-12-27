#ifndef RP_GOL_UTL_MTX2_H
#define RP_GOL_UTL_MTX2_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

namespace RPGolUtlMtx2 {
void ConcatKeepPosition(const nw4r::math::MTX34& transform,
                        nw4r::math::MTX34& model);
void SetBallMatrix(const nw4r::math::VEC3& position, nw4r::math::MTX34& model,
                   f32 verticalScale, f32 radialScale);
}

#endif
