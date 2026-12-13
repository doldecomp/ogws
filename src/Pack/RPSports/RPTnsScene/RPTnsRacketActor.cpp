#include <Pack/RPSports/RPTnsScene/RPTnsRacketActor.h>

#include <cstring>

extern RPTnsActorBase::Mtx33 lbl_804A47AC;
extern "C" void fn_8021BE50(void*, s32, s32);

namespace {
const nw4r::math::VEC3 sInitPos(-5.0f, 0.0f, 100.0f);
}

RPTnsRacketActor::RPTnsRacketActor() {
    mpReplayBuf = new u8[0x140];
}

void RPTnsRacketActor::OnReset() {
    mPos = sInitPos;
    mRot = lbl_804A47AC;
    mRot.v[0].v.x = -1.0f;
    mRot.v[2].v.z = -1.0f;
}

void RPTnsRacketActor::VF_0x1C() {
    OnReset();

    u8* pOwner = reinterpret_cast<u8*>(unk4);
    u8* pSub = *reinterpret_cast<u8**>(pOwner + 0x38);
    if (*reinterpret_cast<s32*>(pSub + 0x14) != 0) {
        mPos.x = -mPos.x;
    }
}

void RPTnsRacketActor::VF_0x2C() {
    std::memcpy(mpReplayBuf, this, 0x50);
}

void RPTnsRacketActor::VF_0x30() {
    std::memcpy(this, mpReplayBuf, 0x50);
}

void RPTnsRacketActor::VF_0x28(s32 arg) {
    fn_8021BE50(reinterpret_cast<void*>(unk4), arg, 1);
}
