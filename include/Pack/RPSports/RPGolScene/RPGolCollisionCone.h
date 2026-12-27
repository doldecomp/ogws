#ifndef RP_GOL_COLLISION_CONE_H
#define RP_GOL_COLLISION_CONE_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

namespace RPGolCollisionCone {
bool Contains(const nw4r::math::VEC3& point, const nw4r::math::VEC3& base,
              f32 radius, f32 height);
}

#endif
