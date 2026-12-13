#include <Pack/RPSports/RPTnsScene/RPTnsObjectBase.h>

extern nw4r::math::VEC3 lbl_804A4770;
extern RPTnsObjectBase::Mtx33 lbl_804A47AC;

RPTnsObjectBase::RPTnsObjectBase() {
    unk4 = 0;
    mPos = lbl_804A4770;
    mRot = lbl_804A47AC;
    mScale = lbl_804A4770;
    unk8 = 0;
}
