#ifndef RP_GOL_UTL_MTX_H
#define RP_GOL_UTL_MTX_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

struct RPGolUtlMtx {
    RPGolUtlMtx() {}
    explicit RPGolUtlMtx(const nw4r::math::VEC3& scale);
    ~RPGolUtlMtx() {}

    void BuildAxes();
    void Orthonormalize();
    void MultiplyTranspose(const RPGolUtlMtx& a, const RPGolUtlMtx& b);
    void SetHeading(const nw4r::math::VEC2& direction);
    void SetDirection(const nw4r::math::VEC3& direction);
    void SetPitch(const nw4r::math::VEC2& direction, f32 angle);
    void SetRotationX(f32 angle);
    void SetRotationY(f32 angle);
    void SetForwardUp(const nw4r::math::VEC3& forward, const nw4r::math::VEC3& up);
    void SetUpForward(const nw4r::math::VEC3& up, const nw4r::math::VEC3& forward);
    void MakeView(const nw4r::math::VEC3& eye, Mtx out) const;
    void ApplyRotation(const Mtx transform);
    void ToQuaternion(Quaternion* out) const;
    void FromQuaternion(const Quaternion* quat);

    nw4r::math::VEC3 x;
    nw4r::math::VEC3 y;
    nw4r::math::VEC3 z;
    static const RPGolUtlMtx Identity;
};

#endif
