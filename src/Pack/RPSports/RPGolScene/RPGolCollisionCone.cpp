#include <Pack/RPSports/RPGolScene/RPGolCollisionCone.h>

using namespace nw4r::math;

extern "C" VEC3 fn_80296E30(const VEC3& lhs, const VEC3& rhs);

namespace RPGolCollisionCone {
static inline f32 radiusAtHeight(f32 y, f32 bottom, f32 top,
                                 f32 radius, f32 tipRadius) {
    f32 range = top - bottom;
    if (range == 0.0f) {
        return radius;
    }
    return radius + (tipRadius - radius) * (y - bottom) / range;
}

bool Contains(const VEC3& point, const VEC3& base, f32 radius, f32 height) {
    VEC3 offset = fn_80296E30(point, base);
    if (offset.y > height) {
        return false;
    }
    if (offset.y < 0.0f) {
        return false;
    }
    f32 limit = radiusAtHeight(offset.y, 0.0f, height, radius, 0.0f);
    VEC2 horizontal(offset.x, offset.z);
    if (horizontal.x * horizontal.x + horizontal.y * horizontal.y > limit * limit) {
        return false;
    }
    return true;
}
}
