#include <Pack/RPSports/RPTnsScene/RPTnsCameraReplay.h>

extern nw4r::math::VEC3 lbl_804A4788;

namespace {
const nw4r::math::VEC3 sInitPos(8.0f, 380.0f, 0.0f);
}

RPTnsCameraReplay::RPTnsCameraReplay() {}

void RPTnsCameraReplay::OnReset() {
    mPos = sInitPos;
    mRot.v[2].v = lbl_804A4788;
    mRot.v[1].v.x = -1.0f;
    mRot.v[1].v.z = 0.0f;
    mRot.v[1].v.y = 0.0f;
    mRot.v[0].v.z = -1.0f;
    mRot.v[0].v.y = 0.0f;
    mRot.v[0].v.x = 0.0f;
    mFov = 30.0f;
}

void RPTnsCameraReplay::VF_0x14() {}

void RPTnsCameraReplay::VF_0x10() {}

void RPTnsCameraReplay::OnCalculate() {}
