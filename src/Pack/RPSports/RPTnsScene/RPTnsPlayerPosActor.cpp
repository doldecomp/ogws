#include <Pack/RPSports/RPTnsScene/RPTnsPlayerPosActor.h>

#include <nw4r/math.h>

extern RPTnsActorBase::Mtx33 lbl_804A47AC;
extern "C" BOOL fn_8021CAD4(void*);
extern "C" BOOL fn_8021CAF8(void*);
extern "C" void fn_801BDDE0(RPTnsActorBase::Mtx33*,
                            const RPTnsActorBase::Mtx33*,
                            const nw4r::math::MTX34*);

namespace {
const nw4r::math::VEC3 sInitPos[4] = {
    nw4r::math::VEC3(-25.0f, 0.0f, 125.0f),
    nw4r::math::VEC3(25.0f, 0.0f, 125.0f),
    nw4r::math::VEC3(25.0f, 0.0f, 25.0f),
    nw4r::math::VEC3(-25.0f, 0.0f, 25.0f),
};

const f32 sInitYaw[4] = {-18.0f, 18.0f, 0.0f, 0.0f};
} // namespace

RPTnsPlayerPosActor::RPTnsPlayerPosActor() {}

void RPTnsPlayerPosActor::OnReset() {}

void RPTnsPlayerPosActor::VF_0x1C() {}

void RPTnsPlayerPosActor::VF_0x18() {
    s32 idx = 0;
    if (fn_8021CAD4(reinterpret_cast<void*>(unk4))) {
        idx |= 2;
    }
    if (fn_8021CAF8(reinterpret_cast<void*>(unk4))) {
        idx |= 1;
    }

    mPos = sInitPos[idx];

    f32 yaw = 180.0f + sInitYaw[idx];
    nw4r::math::MTX34 rotMtx;
    nw4r::math::MTX34RotXYZFIdx(&rotMtx, 0.0f, NW4R_MATH_DEG_TO_FIDX(yaw), 0.0f);
    fn_801BDDE0(&mRot, &lbl_804A47AC, &rotMtx);
}
