#include <Pack/RPSports/RPTnsScene/RPTnsRuleBase.h>

#include <Pack/RPAudio.h>
#include <Pack/RPSports/RPTnsScene/RPTnsMain.h>

extern "C" void fn_801C7E80(void*, s32, s32, s32);
extern "C" void fn_80220D34(void*);
extern "C" void fn_8022CD70(void*);
extern "C" void fn_80241FD4(void*, const nw4r::math::VEC3*, s32, s32);

RPTnsRuleBase::~RPTnsRuleBase() {}

RPTnsRuleBase::RPTnsRuleBase() {}

void RPTnsRuleBase::OnReset() {}

void RPTnsRuleBase::Reset() {
    unk4 = 0;
    mServerSlot = 0;
    unkC = 0;
    unk10 = 0;
    unk14 = 0;

    mSeatOrder[0] = 0;
    mSeatOrder[1] = 1;
    mSeatOrder[2] = 2;
    mSeatOrder[3] = 3;

    OnReset();

    UpdateSeatMap();
}

void RPTnsRuleBase::OnStart() {}

void RPTnsRuleBase::Start() {
    OnStart();
}

void RPTnsRuleBase::OnCalculate() {}

void RPTnsRuleBase::Calculate() {
    OnCalculate();
    fn_80220D34(RPTnsMain::instance()->GetPlayerMgr());
    fn_8022CD70(RPTnsMain::instance()->GetCourtMgr());
}

bool RPTnsRuleBase::IsServer(s32 player) {
    return mPlayerToSeat[mServerSlot] == player;
}

s32 RPTnsRuleBase::GetServer() {
    return mPlayerToSeat[mServerSlot];
}

void RPTnsRuleBase::UpdateSeatMap() {
    s32 i = 3;
    do {
        mPlayerToSeat[mSeatOrder[i]] = i;
    } while (--i >= 0);
}

void RPTnsRuleBase::OnPointEnd() {}

void RPTnsRuleBase::PointEnd() {
    OnPointEnd();
}

void RPTnsRuleBase::OnEvent(s32 /* arg */, s32 /* type */) {}

void RPTnsRuleBase::NotifyEvent(s32 arg, s32 type) {
    switch (type) {
    case 7:
        fn_801C7E80(RPTnsMain::instance()->GetEffectMgr(), 0, 0, 0);
        break;
    case 8:
        fn_801C7E80(RPTnsMain::instance()->GetEffectMgr(), 0, 0, 0);
        break;
    }

    OnEvent(arg, type);
}

void RPTnsRuleBase::PlaySystemSe(u32 soundId) {
    RP_GET_INSTANCE(RPSndAudioMgr)->startSystemSe(soundId);
}

s32 RPTnsRuleBase::GetPartner(s32 player) {
    return mPlayerToSeat[mSeatOrder[player] ^ 1];
}

void RPTnsRuleBase::ShowCallout(const BallEvent* pEvent, s32 type, s32 player) {
    EGG::Vector3f pos(pEvent->pos);
    pos.y -= *reinterpret_cast<f32*>(
        reinterpret_cast<u8*>(RPTnsMain::instance()->GetCourtMgr()) + 0xC);
    fn_80241FD4(
        *reinterpret_cast<void**>(
            reinterpret_cast<u8*>(RPTnsMain::instance()->GetUiMgr()) + 0xC),
        &pos, type, player);
}
