#include <Pack/RPSports/RPGolScene/RPGolMath.h>

using namespace nw4r::math;

namespace RPGolMath {
RPGolVector2 UnitX(1.0f, 0.0f);
RPGolVector2 UnitZ(0.0f, 1.0f);

static inline void SinCos(f32& sine, f32& cosine, f32 radians) {
    SinCosFIdx(&sine, &cosine, (128.0f / NW4R_MATH_PI) * radians);
}

static inline f32 Angle(f32 y, f32 x) {
    return (NW4R_MATH_PI / 128.0f) * Atan2FIdx(y, x);
}
}

extern "C" void fn_802A39E0(f32* out, const f32* v) {
    f32 z, x;
    x = v[0];
    z = v[2];
    out[0] = x;
    out[1] = z;
}

namespace RPGolMath {
void Difference(VEC2& out, const VEC3& from, const VEC3& to) {
    f32 z, x;
    x = to.x - from.x;
    z = to.z - from.z;
    out.x = x;
    out.y = z;
}

void Difference(VEC2& out, const VEC3& from, const VEC2& to) {
    f32 z, x;
    x = to.x - from.x;
    z = to.y - from.z;
    out.x = x;
    out.y = z;
}

void Difference(VEC2& out, const VEC2& from, const VEC3& to) {
    f32 z, x;
    x = to.x - from.x;
    z = to.z - from.y;
    out.x = x;
    out.y = z;
}

f32 Normalize(VEC2& v) {
    f32 length = FSqrt(v.x * v.x + v.y * v.y);
    if (!(length < 1.17549435e-38f)) {
        f32 inv = 1.0f / length;
        f32 z, x;
        x = v.x * inv;
        z = v.y * inv;
        v.x = x;
        v.y = z;
    }
    return length;
}

void SetHeading(VEC2& v, f32 radians) {
    f32 sine, cosine;
    SinCos(sine, cosine, radians);
    v.x = sine;
    v.y = cosine;
}

f32 Heading(const VEC2& v) {
    return Angle(v.x, v.y);
}
}

extern "C" void fn_802A37C8(VEC2* out, const VEC3* v) {
    f32 z, x;
    x = v->x;
    z = v->z;
    out->x = x;
    out->y = z;
    RPGolMath::Normalize(*out);
}

extern "C" void fn_802A3758(const VEC2* direction, VEC3* out, f32 elevation) {
    f32 sine, cosine;
    RPGolMath::SinCos(sine, cosine, elevation);
    f32 z, x;
    x = direction->x;
    z = direction->y;
    out->x = x * cosine;
    out->y = sine;
    out->z = z * cosine;
}

namespace RPGolMath {
void Rotate(const VEC2& v, VEC2& out, f32 radians) {
    f32 sine, cosine;
    SinCos(sine, cosine, radians);
    f32 x = v.x;
    f32 z = v.y;
    out.x = x * cosine - z * sine;
    out.y = x * sine + z * cosine;
}

void Rotate(VEC2& v, f32 radians, bool normalize) {
    VEC2 original;
    original.x = v.x;
    original.y = v.y;
    f32 cosine, sine;
    SinCos(sine, cosine, radians);
    f32 x, z;
    x = original.x;
    z = original.y;
    v.x = x * cosine - z * sine;
    v.y = x * sine + z * cosine;
    if (normalize) {
        Normalize(v);
    }
}

f32 Elevation(const VEC2& axis, const VEC3& v) {
    return Angle(v.y, axis.x * v.x + axis.y * v.z);
}

f32 SignedAngle(const VEC2& from, const VEC2& to) {
    return Angle(from.x * to.y - from.y * to.x, from.x * to.x + from.y * to.y);
}
}
