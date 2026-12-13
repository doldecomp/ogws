#include <Pack/RPSports/RPTnsScene/RPTnsActorBase.h>

extern nw4r::math::VEC3 lbl_804A4770;
extern RPTnsActorBase::Mtx33 lbl_804A47AC;

RPTnsActorBase::RPTnsActorBase() {}

void RPTnsActorBase::OnReset() {}

void RPTnsActorBase::Reset() {
    unk4 = 0;
    mPos = lbl_804A4770;
    mVel = lbl_804A4770;
    mRot = lbl_804A47AC;
    unk44 = 0.0f;
    unk48 = 1.0f;
    OnReset();
}
