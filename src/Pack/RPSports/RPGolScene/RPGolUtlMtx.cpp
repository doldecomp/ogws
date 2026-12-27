#include <Pack/RPSports/RPGolScene/RPGolUtlMtx.h>

using namespace nw4r::math;

extern "C" void fn_8029605C(VEC3*, const VEC3*);
extern "C" void fn_802A3758(const VEC2*, VEC3*, f32);

static inline void Set(VEC3& dst, f32 x, f32 y, f32 z) {
    dst.x = x;
    dst.y = y;
    dst.z = z;
}

inline RPGolUtlMtx::RPGolUtlMtx(const VEC3& scale) {
    Set(x, scale.x, 0.0f, 0.0f);
    Set(y, 0.0f, scale.y, 0.0f);
    Set(z, 0.0f, 0.0f, scale.z);
}

const RPGolUtlMtx RPGolUtlMtx::Identity(VEC3(1.0f, 1.0f, 1.0f));

void RPGolUtlMtx::BuildAxes() {
    f32 vertical = z.y > 0.0f ? z.y : -z.y;
    if (1.41421356f * vertical < 1.0f) {
        Set(x, z.z, 0.0f, -z.x);
        fn_8029605C(&x, &x);
        VEC3Cross(&y, &z, &x);
    } else {
        Set(y, 0.0f, z.z, -z.y);
        fn_8029605C(&y, &y);
        VEC3Cross(&x, &y, &z);
    }
}

void RPGolUtlMtx::Orthonormalize() {
    VEC3Cross(&x, &y, &z);
    fn_8029605C(&x, &x);
    VEC3Cross(&z, &x, &y);
}

void RPGolUtlMtx::MultiplyTranspose(const RPGolUtlMtx& a, const RPGolUtlMtx& b) {
    Set(x, b.x.x * a.x.x + b.y.x * a.y.x + b.z.x * a.z.x,
           b.x.x * a.x.y + b.y.x * a.y.y + b.z.x * a.z.y,
           b.x.x * a.x.z + b.y.x * a.y.z + b.z.x * a.z.z);
    Set(y, b.x.y * a.x.x + b.y.y * a.y.x + b.z.y * a.z.x,
           b.x.y * a.x.y + b.y.y * a.y.y + b.z.y * a.z.y,
           b.x.y * a.x.z + b.y.y * a.y.z + b.z.y * a.z.z);
    Set(z, b.x.z * a.x.x + b.y.z * a.y.x + b.z.z * a.z.x,
           b.x.z * a.x.y + b.y.z * a.y.y + b.z.z * a.z.y,
           b.x.z * a.x.z + b.y.z * a.y.z + b.z.z * a.z.z);
}

void RPGolUtlMtx::SetHeading(const VEC2& direction) {
    f32 u = direction.x;
    f32 v = direction.y;
    Set(z, u, 0.0f, v);
    Set(x, z.z, 0.0f, -z.x);
    Set(y, 0.0f, 1.0f, 0.0f);
}

void RPGolUtlMtx::SetDirection(const VEC3& direction) {
    z.x = direction.x;
    z.y = direction.y;
    z.z = direction.z;
    BuildAxes();
}

void RPGolUtlMtx::SetPitch(const VEC2& direction, f32 angle) {
    fn_802A3758(&direction, &z, angle);
    BuildAxes();
}

void RPGolUtlMtx::SetRotationX(f32 angle) {
    f32 s, c;
    SinCosRad(&s, &c, angle);
    Set(x, 1.0f, 0.0f, 0.0f);
    Set(y, 0.0f, c, s);
    Set(z, 0.0f, -s, c);
}

void RPGolUtlMtx::SetRotationY(f32 angle) {
    f32 s, c;
    SinCosRad(&s, &c, angle);
    Set(x, c, 0.0f, -s);
    Set(y, 0.0f, 1.0f, 0.0f);
    Set(z, s, 0.0f, c);
}

void RPGolUtlMtx::SetForwardUp(const VEC3& forward, const VEC3& up) {
    z.x = forward.x;
    z.y = forward.y;
    z.z = forward.z;
    VEC3Cross(&x, &up, &z);
    fn_8029605C(&x, &x);
    VEC3Cross(&y, &z, &x);
}

void RPGolUtlMtx::SetUpForward(const VEC3& up, const VEC3& forward) {
    y.x = up.x;
    y.y = up.y;
    y.z = up.z;
    VEC3Scale(&z, &y, VEC3Dot(&forward, &y));
    VEC3Sub(&z, &forward, &z);
    fn_8029605C(&z, &z);
    VEC3Cross(&x, &y, &z);
}

static inline void ViewRow(f32* out, const VEC3& axis, const VEC3& eye) {
    out[0] = axis.x;
    out[1] = axis.y;
    out[2] = axis.z;
    out[3] = -VEC3Dot(&axis, &eye);
}

void RPGolUtlMtx::MakeView(const VEC3& eye, Mtx out) const {
    ViewRow(out[0], x, eye);
    ViewRow(out[1], y, eye);
    ViewRow(out[2], z, eye);
}

void RPGolUtlMtx::ApplyRotation(const Mtx transform) {
    RPGolUtlMtx a;
    Set(a.x, x.x, y.x, z.x);
    Set(a.y, x.y, y.y, z.y);
    Set(a.z, x.z, y.z, z.z);
    Set(x, a.x.x * transform[0][0] + a.x.y * transform[1][0] + a.x.z * transform[2][0],
           a.y.x * transform[0][0] + a.y.y * transform[1][0] + a.y.z * transform[2][0],
           a.z.x * transform[0][0] + a.z.y * transform[1][0] + a.z.z * transform[2][0]);
    Set(y, a.x.x * transform[0][1] + a.x.y * transform[1][1] + a.x.z * transform[2][1],
           a.y.x * transform[0][1] + a.y.y * transform[1][1] + a.y.z * transform[2][1],
           a.z.x * transform[0][1] + a.z.y * transform[1][1] + a.z.z * transform[2][1]);
    Set(z, a.x.x * transform[0][2] + a.x.y * transform[1][2] + a.x.z * transform[2][2],
           a.y.x * transform[0][2] + a.y.y * transform[1][2] + a.y.z * transform[2][2],
           a.z.x * transform[0][2] + a.z.y * transform[1][2] + a.z.z * transform[2][2]);
}

void RPGolUtlMtx::ToQuaternion(Quaternion* out) const {
    MTX34 matrix(x.x, y.x, z.x, 0.0f,
                 x.y, y.y, z.y, 0.0f,
                 x.z, y.z, z.z, 0.0f);
    C_QUATMtx(out, matrix);
}

void RPGolUtlMtx::FromQuaternion(const Quaternion* quat) {
    Mtx matrix;
    PSMTXQuat(matrix, quat);
    Set(x, matrix[0][0], matrix[1][0], matrix[2][0]);
    Set(y, matrix[0][1], matrix[1][1], matrix[2][1]);
    Set(z, matrix[0][2], matrix[1][2], matrix[2][2]);
}
