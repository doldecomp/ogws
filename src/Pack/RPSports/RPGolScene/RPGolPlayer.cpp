#include <Pack/RPSports/RPGolScene/RPGolSoundActor.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayer.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayer.h>
#include <Pack/RPSports/RPGolScene/RPGolAvatar.h>
#include <Pack/RPSports/RPGolScene/RPGolClubManager.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPAudio/archive/rp_Gol_sound.h>
#include <egg/core/eggController.h>

extern "C" {
void fn_802B1A34(RPGolShotData*);
void fn_802B2644(RPGolShotData*);
f32 fn_802B2A40(RPGolShotData*, int);
void fn_802B4988(RPGolShotData*);
void fn_802B1648(RPGolAvatar*);
void fn_802B0950(RPGolAvatar*, f32, f32, f32);
void fn_802B0F94(RPGolAvatar*, RPGolModel*, bool);
void fn_802B23C8(RPGolShotData*);
void fn_802B1F78(RPGolShotData*);
void fn_802B2350(RPGolShotData*);
void fn_802B7E8C(RPGolSoundActor*, int);
}

RPGolPlayer::~RPGolPlayer() {}

EGG::CoreController* RPGolPlayer::GetController() const {
    return EGG::CoreControllerMgr::instance()->getNthController(controller);
}

void RPGolPlayer::ResetAvatar() {
    fn_802B1648(avatar);
}

void RPGolPlayer::EndShot() {
    fn_802B4988(shot);
}

void RPGolPlayer::QueueReaction(int index) {
    if (reactions[index] >= 1)
        return;
    if (reactions[4] || reactions[5])
        return;
    reactions[index] = 1;
}

void RPGolPlayer::DelayReaction(int index) {
    if (reactions[index] >= 2)
        return;
    if (reactions[4] || reactions[5])
        return;
    reactions[index] = 2;
}

void RPGolPlayer::PlayReactionNow(int index) {
    if (reactions[index] >= 3)
        return;
    if (reactions[4] || reactions[5])
        return;
    PlayReaction(index);
    reactions[index] = 3;
}

void RPGolPlayer::PlayReaction(int index) {
    if (index != 4 && index != 5) {
        if (reactions[4] || reactions[5])
            return;
    } else if (index != 4 && reactions[5]) {
        return;
    }
    if (reactions[6] && index != 3 && index != 0 && index != 5)
        return;
    switch (index) {
    case 0: fn_802B7E8C(sound, SE_TR_Kansei_Hakushu); break;
    case 1: fn_802B7E8C(sound, SE_TR_Kansei_Kanshin); break;
    case 2: fn_802B7E8C(sound, SE_TR_Kansei_Shukufuku); break;
    case 3: fn_802B7E8C(sound, SE_TR_Kansei_ShukufukuBig); break;
    case 4: fn_802B7E8C(sound, SE_TR_Kansei_Zannen); break;
    case 5: fn_802B7E8C(sound, SE_TR_Kansei_Rakutan); break;
    case 6: fn_802B7E8C(sound, SE_TR_Kansei_Kitai); break;
    case 7: fn_802B7E8C(sound, SE_TR_Kansei_HoleInOne); break;
    }
}

void RPGolPlayer::PlayQueuedReactions() {
    for (int i = 0; i < 8; ++i) {
        if (reactions[i] == 1)
            PlayReaction(i);
    }
}

void RPGolPlayer::PlayDelayedReactions() {
    for (int i = 0; i < 8; ++i) {
        if (reactions[i] == 2)
            PlayReaction(i);
    }
}

void RPGolPlayer::UpdateModels() {
    fn_802B0F94(avatar, RPGolClubManager::GetModel(false), useModelA);
    if (!RPGolPlayerManager::HideGuide()) {
        fn_802B23C8(shot);
        fn_802B1F78(shot);
    } else {
        fn_802B2350(shot);
    }
}

void RPGolPlayer::UpdateSwingPose() {
    RPGolAvatar* model = avatar;
    int frames = 120;
    if (lbl_804BF900->index == 3)
        frames = 60;
    model->SetFrame(swingFrame * frames);
    f32 weight = 1.0f - tilt / 30.0f;
    if (weight > 1.0f)
        fn_802B0950(avatar, weight - 1.0f, 2.0f - weight, 0.0f);
    else
        fn_802B0950(avatar, 0.0f, weight, 1.0f - weight);
}

f32 RPGolPlayer::StartShot() {
    return fn_802B2A40(shot, 1);
}

bool RPGolPlayer::CanAim() const {
    return shot->state == 0 || shot->state == 4;
}

void RPGolPlayer::UpdateSwing() {
    fn_802B2644(shot);
}

f32 RPGolPlayer::GetDistance() const {
    return nw4r::math::FSqrt(PSVECSquareDistance(&position, lbl_804BF868->GetCup()));
}

f32 RPGolPlayer::GetHorizontalDistance() const {
    const Vec* cup = lbl_804BF868->GetCup();
    nw4r::math::VEC2 delta(position.x - cup->x, position.z - cup->z);
    return nw4r::math::VEC2Len(&delta);
}

bool RPGolPlayer::ReachedStrokeLimit() const {
    return limit >= RPGolConfig::GetPar() * 3;
}

void RPGolPlayer::Finish() {
    finished = true;
}

void RPGolPlayer::GiveUp() {
    finished = true;
    strokes = RPGolConfig::GetPar() * 3;
}

void RPGolPlayer::CancelSwing() {
    fn_802B1A34(shot);
}

void RPGolPlayer::ResetInput(bool enabled) {
    unk35 = enabled;
    unk34 = false;
}

RPGolPlayer::RPGolPlayer() {
    shot = new RPGolShotData();
    sound = new RPGolSoundActor();
    unkC8 = false;
}

void RPGolPlayer::LoadAvatar(int player) {
    RPSportsPlayer* profile = RPSportsPlayerMgr::GetInstance()->GetPlayer(player);
    RPSysKokeshiGenInfo info;
    info.SetGenType(RPSysKokeshiManager::cGenType_Player);
    info.SetPlayerNo(player);
    info.SetBodyType(2);
    info.SetHandType(1);
    info.SetWidth(128);
    info.SetHeight(128);
    info.SetResolution(RFLResolution_128M);
    info.SetOverSampling(true);
    info.SetIconBGType(RFLIconBG_Favorite);
    info.SetEdge(false);
    info.SetIconView(RPSysKokeshiManager::cIconView_Front);
    info.SetExpressionFlag(0x21);
    avatar = new RPGolAvatar(&info);
    icon = (new RPSysKokeshiIcon(&info))->GetResTIMG();
    reinterpret_cast<u8&>(useModelA) = profile->GetHandPrimary();
    controller = RPSportsPlayerMgr::GetInstance()->GetChannel(player);
    sound->SetRemote(controller);
}

bool RPGolPlayer::SetReady(bool ready) {
    if (ready) {
        if (0.0f == mUnk74)
            avatar->PlayRemotePairB();
        f32 frame = mUnk74;
        frame += 0.167f;
        mUnk74 = frame > 1.0f ? 1.0f : frame;
    } else {
        if (1.0f == mUnk74)
            avatar->PlayRemotePairA();
        f32 frame = mUnk74 - 0.167f;
        mUnk74 = frame < 0.0f ? 0.0f : frame;
    }
    return true;
}
