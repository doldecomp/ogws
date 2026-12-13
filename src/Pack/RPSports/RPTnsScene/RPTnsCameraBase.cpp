#include <Pack/RPSports/RPTnsScene/RPTnsCameraBase.h>

#include <cmath>

extern nw4r::math::VEC3 lbl_804A4770;
extern nw4r::math::VEC3 lbl_804A4794;
extern RPTnsActorBase::Mtx33 lbl_804A47AC;
extern f32 lbl_804C1A24;
extern "C" BOOL fn_801BE1A8(nw4r::math::VEC3*, const nw4r::math::VEC3*);

RPTnsCameraBase::RPTnsCameraBase() {
    mPos = lbl_804A4770;
    mRot = lbl_804A47AC;
    mpTarget = &lbl_804A4770;
    unk4 = 0;
    mFov = 30.0f;
    unk3C = 10.0f;
    unk44 = lbl_804A4770;
    unk50 = lbl_804A4770;
    unk5C = 0.0f;
}

void RPTnsCameraBase::OnReset() {}

void RPTnsCameraBase::Reset() {
    OnReset();
}

void RPTnsCameraBase::OnCalculate() {}

void RPTnsCameraBase::Calculate() {
    OnCalculate();
}

void RPTnsCameraBase::GetYawPitch(f32* pPitch, f32* pYaw) {
    f32 x = mRot.v[2].v.x;
    f32 z = mRot.v[2].v.z;
    f32 len = nw4r::math::FSqrt(x * x + z * z);

    if (len == 0.0f) {
        *pYaw = 0.0f;
        *pPitch = 0.0f;
        return;
    }

    z /= len;
    if (z > 1.0f) {
        z = 1.0f;
    } else if (z < -1.0f) {
        z = -1.0f;
    }

    f32 yaw = 57.295780181884766f * static_cast<f32>(std::acos(z));
    *pYaw = yaw;
    if (x <= 0.0f) {
        *pYaw = -yaw;
    }

    f32 sinVal = mRot.v[2].v.y;
    if (sinVal > 1.0f) {
        sinVal = 1.0f;
    } else if (sinVal < -1.0f) {
        sinVal = -1.0f;
    }

    *pPitch = -(57.295780181884766f * static_cast<f32>(std::asin(sinVal)));
}

namespace {
inline f32 RadToDeg(f32 rad) {
    return rad * lbl_804C1A24;
}
} // namespace

void RPTnsCameraBase::CalcDirAngles(const nw4r::math::VEC3* pDir,
                                    const RPTnsActorBase::Mtx33* pBasis,
                                    f32* pPitch, f32* pYaw) {
    f32 dotY = pDir->x * pBasis->v[1].v.x + pDir->y * pBasis->v[1].v.y +
               pDir->z * pBasis->v[1].v.z;
    if (dotY > 1.0f) {
        dotY = 1.0f;
    } else if (dotY < -1.0f) {
        dotY = -1.0f;
    }

    nw4r::math::VEC3 proj;
    proj.x = pDir->x - pBasis->v[1].v.x * dotY;
    proj.y = pDir->y - pBasis->v[1].v.y * dotY;
    proj.z = pDir->z - pBasis->v[1].v.z * dotY;

    if (!fn_801BE1A8(&proj, &proj)) {
        proj = lbl_804A4794;
    }

    f32 dotZ = proj.x * pBasis->v[2].v.x + proj.y * pBasis->v[2].v.y +
               proj.z * pBasis->v[2].v.z;
    f32 dotX = proj.x * pBasis->v[0].v.x + proj.y * pBasis->v[0].v.y +
               proj.z * pBasis->v[0].v.z;

    if (dotX > 1.0f) {
        dotX = 1.0f;
    } else if (dotX < -1.0f) {
        dotX = -1.0f;
    }

    f32 yaw = RadToDeg(std::asin(dotX));
    if (dotZ < 0.0f) {
        if (yaw >= 0.0f) {
            yaw = 180.0f - yaw;
        } else {
            yaw = -180.0f - yaw;
        }
    }

    *pPitch = -RadToDeg(std::asin(dotY));
    *pYaw = yaw;
}
