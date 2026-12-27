#ifndef RP_GOL_MATH_H
#define RP_GOL_MATH_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

struct RPGolVector2 {
    f32 x;
    f32 z;

    RPGolVector2(f32 dx, f32 dz) : x(dx), z(dz) {}
    ~RPGolVector2();
    f32 LengthSq() const { return x * x + z * z; }
};

namespace RPGolMath {
extern RPGolVector2 UnitX;
extern RPGolVector2 UnitZ;

void Difference(nw4r::math::VEC2& out, const nw4r::math::VEC3& from,
                const nw4r::math::VEC3& to);
void Difference(nw4r::math::VEC2& out, const nw4r::math::VEC3& from,
                const nw4r::math::VEC2& to);
void Difference(nw4r::math::VEC2& out, const nw4r::math::VEC2& from,
                const nw4r::math::VEC3& to);
f32 Normalize(nw4r::math::VEC2& v);
void SetHeading(nw4r::math::VEC2& v, f32 radians);
f32 Heading(const nw4r::math::VEC2& v);
void Rotate(const nw4r::math::VEC2& v, nw4r::math::VEC2& out, f32 radians);
void Rotate(nw4r::math::VEC2& v, f32 radians, bool normalize);
f32 Elevation(const nw4r::math::VEC2& axis, const nw4r::math::VEC3& v);
f32 SignedAngle(const nw4r::math::VEC2& from, const nw4r::math::VEC2& to);
}

// These entry points are also used by the club, camera and cup.
extern "C" void fn_802A3758(const nw4r::math::VEC2*, nw4r::math::VEC3*, f32);
extern "C" void fn_802A37C8(nw4r::math::VEC2*, const nw4r::math::VEC3*);
extern "C" void fn_802A39E0(f32*, const f32*);

#endif
