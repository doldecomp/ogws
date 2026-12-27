#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPGolScene/RPGolBall.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolLayoutManager.h>
#include <Pack/RPSports/RPGolScene/RPGolMain.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSequenceManager.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayer.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

struct GolfDemoContext;
extern GolfDemoContext* lbl_804BF868;
extern "C" {
bool fn_80297088(RPGolBall*);
void fn_802977C8(RPGolBall*);
void fn_80290F98(GolfDemoContext*, int, int);
void fn_802937C8(GolfDemoContext*);
f32 fn_801EFA00(RPSportsLytSkillGraph*, int);
void fn_801EF944(RPSportsLytSkillGraph*, int, f32);
}

static inline RPGolSequenceStroke* GetSequence() {
    return lbl_804BF920->GetStroke();
}

int RPGolSequenceStroke::GetLie(RPGolBall* ball) {
    if (fn_80297088(ball))
        return 0;
    if (ball->mLieOverride == 2)
        return 5;
    if (ball->mLieOverride == 3)
        return 5;
    if (ball->mLieOverride == 1)
        return 6;
    switch (ball->mState) {
    default: return 2;
    case 2: return 3;
    case 3: return 4;
    case 9: return 1;
    case 4: return 5;
    case 16: return 5;
    }
}

void RPGolSequenceStroke::Phase0::Update() {
    BeginFrame();
    if (CheckStep() && NextStep()) {
        RPGolLayoutArg* arg = lbl_804BF948->GetArg();
        int par = RPGolConfig::GetPar();
        arg->SetHole(RPGolConfig::GetHoleNumber(), par);
        int speed, direction;
        lbl_804BF8C4->GetWind(&direction, &speed);
        fn_80290F98(lbl_804BF868, direction, speed);
        lbl_804BF8C4->ChooseCourse();
        fn_802937C8(lbl_804BF868);
    }
    if (CheckStep() && NextStep())
        lbl_804BF850->StartHole(0);
    RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase1);
}

void RPGolSequenceStroke::Phase2::Update() {
    BeginFrame();
    if (CheckStep() && NextStep()) {
        RPGolLayoutArg* arg = lbl_804BF948->GetArg();
        arg->SetPlayer(lbl_804BF8D0->CurrentIndex());
        arg->SetShotNumber(lbl_804BF8D0->settings->strokes);
        lbl_804BF948->SetVisible(0, true);
    }
    bool finished = lbl_804BF948->IsFinished(0);
    if (WaitWhile(!finished, false))
        return;
    if (lbl_804BF8D0->playerCount != 1) {
        if (CheckStep() && NextStep())
            StartWipe();
        if (WaitFrames(1, false))
            return;
        if (CheckStep() && NextStep())
            RPGolCameraManager::SelectShot();
        if (WaitWhile(!IsWipeDone(), false))
            return;
    }
    RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase3);
}

// Provisional offsets follow RPSndAudioMgr::mIsDisableFanfare and
// mHandleSystemSe.
static inline void PlaySound(unsigned int id) {
    RPSndAudioMgr* audio = RPSndAudioMgr::GetInstance();
    u8* data = reinterpret_cast<u8*>(audio);
    if (data[0x970]) {
        const char* name = audio->getSoundArchive().GetSoundLabelString(id);
        if (name[7] == 'B' && name[8] == 'G' && name[9] == 'M')
            return;
    }
    audio->startSound(reinterpret_cast<nw4r::snd::SoundHandle*>(data + 0x928),
                      id);
}

extern "C" void fn_8029E644(ClubSettings*);

static inline void ShowGiveUp(RPGolLayoutManager* layout) {
    layout->SetVisible(8, true);
    int limit = RPGolConfig::GetPar() * 3;
    layout->GetArg()->SetGiveUpScore(limit - RPGolConfig::GetPar());
}

void RPGolSequenceStroke::Phase6::Update() {
    BeginFrame();
    if (CheckStep() && NextStep()) {
        ShowGiveUp(lbl_804BF948);
        PlaySound(0x3D);
        fn_8029E644(lbl_804BF8D0->settings);
    }
    bool finished = lbl_804BF948->IsFinished(8);
    if (WaitWhile(!finished, false))
        return;
    if (lbl_804BF8D0->AllFinished())
        RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase8);
    else
        RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase7);
}
void RPGolSequenceStroke::Phase7::Update() {
    BeginFrame();
    if (CheckStep() && NextStep())
        StartWipe();
    if (WaitFrames(1, false))
        return;
    if (CheckStep() && NextStep()) {
        RPGolBall* ball = lbl_804BF890->mpCurrentBall;
        if (ball->mMoving)
            fn_802977C8(ball);
        lbl_804BF850->StartHole(0);
        if (lbl_804BF8D0->playerCount != 1)
            RPGolCameraManager::SelectShotAlternate();
    }
    if (WaitWhile(!IsWipeDone(), false))
        return;
    RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase2);
}

void RPGolSequenceStroke::Phase8::Update() {
    BeginFrame();
    if (CheckStep() && NextStep() && !lbl_804BF8C4->NextHole())
        RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase9);
    if (WaitWhile(RPGolSequenceManager::GetFrame() < 258, false))
        return;
    if (CheckStep() && NextStep())
        RPSndObjMgr::stopAllActorSound(80);
    if (!WaitFrames(40, false))
        RPSysSceneCreator::GetInstance()->changeSceneAfterFade(-1, true);
}

void RPGolSequenceStroke::Phase10::Update() {
    BeginFrame();
    if (WaitFrames(0, false))
        return;
    if (CheckStep() && NextStep()) {
        GetSequence()->UpdateSkill();
        int i;
        u16 holes;
        int count = lbl_804BF8D0->playerCount;
        holes = RPGolConfig::GetHoleCount();
        for (i = 0; i < count; ++i)
            RPSportsPlayerMgr::GetInstance()->GetPlayer(i)->AddStandardPlayCount(holes);
        GetSequence()->RecordAces();
        RPSportsBaseScene::GetInstance()->StartResult();
    }
}

void RPGolSequenceStroke::RecordAces() {
    int count = lbl_804BF8D0->playerCount;
    RPGolConfig::GetHoleCount();
    for (int i = 0; i < count; ++i) {
        RPSportsPlayer* player = RPSportsPlayerMgr::GetInstance()->GetPlayer(i);
        for (int h = 0; h < RPGolConfig::GetHoleCount(); ++h) {
            if (RPGolConfig::GetScore(h, i) == 1) {
                u32 aces = player->GetGolAceCount();
                if (aces < 255)
                    player->SetGolAceCount(aces + 1);
                player->SetFlag(RPGolConfig::GetAbsoluteHole(h) + 1, true);
            }
        }
    }
}

void RPGolSequenceStroke::UpdateSkill() {
    RPSportsLytSkillGraph* graph = RPSportsBaseScene::GetInstance()->GetSkillGraph();
    int count = lbl_804BF8D0->playerCount;
    for (int player = 0; player < count; ++player) {
        f32 skill = fn_801EFA00(graph, player);
        for (int hole = 0; hole < RPGolConfig::GetHoleCount(); ++hole) {
            f32 score = RPGolConfig::GetRelativeScore(hole, player);
            score -= RPGolConfig::GetAbsoluteHole(hole) / 8.0f;
            f32 bonus = nw4r::math::FExp(-score / 2.0f * nw4r::math::FLog(2.0f));
            bonus *= 30.0f;
            skill = 0.97f * skill + bonus;
        }
        fn_801EF944(graph, player, skill);
    }
}
