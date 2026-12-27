#include <Pack/RPSports/RPGolScene/RPGolUtlMtx2.h>

using namespace nw4r::math;

namespace RPGolUtlMtx2 {
void SetBallMatrix(const VEC3& position, MTX34& model,
                   f32 verticalScale, f32 radialScale) {
    f32 z, y, x;
    x = position.x;
    y = position.y;
    z = position.z;
    f32 zero = 0.0f;
    f32 sy = -verticalScale;
    f32 sx = -radialScale;
    model._00 = sx;
    model._11 = sy;
    model._22 = radialScale;
    model._01 = model._02 = zero;
    model._10 = model._12 = zero;
    model._20 = model._21 = zero;
    model._03 = x;
    model._13 = y;
    model._23 = z;
}

void ConcatKeepPosition(const MTX34& transform, MTX34& model) {
    f32 x = model._03;
    f32 y = model._13;
    f32 z = model._23;
    MTX34Mult(&model, &transform, &model);
    model._03 = x;
    model._13 = y;
    model._23 = z;
}
}
