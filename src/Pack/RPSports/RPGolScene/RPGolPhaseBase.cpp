#include <Pack/RPSports/RPSportsCommon/RPSportsWipeText3D.h>
#include <Pack/RPSports/RPGolScene/RPGolPhaseBase.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolMain.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsScore.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathSV.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>

#include <egg/core/eggController.h>
#include <climits>

extern "C" void fn_801FBEB4(RPSportsLytPlayerIntro*);
extern "C" bool fn_801FBE84(RPSportsLytPlayerIntro*);
extern "C" void fn_801F8890(RPSportsLytGameStart*, int);
extern "C" int fn_801F8748(RPSportsLytGameStart*);
extern "C" void fn_801F8750(RPSportsLytGameStart*);
extern "C" void fn_801EE838(RPSportsBaseScene*);

RPGolPhaseBase::~RPGolPhaseBase() {}

void RPGolPhaseBase::ResetPhase() {
    mCurrent = 0;
    mEntering = true;
}

void RPGolPhaseBase::BeginFrame() {
    mStep = 0;
}

bool RPGolPhaseBase::IsCurrent() const {
    return mStep == mCurrent;
}

bool RPGolPhaseBase::CheckStep() {
    return mStep++ == mCurrent;
}

bool RPGolPhaseBase::NextStep() {
    mEntering = true;
    ++mCurrent;
    return true;
}

inline bool RPGolPhaseBase::Wait(int frames, bool active, bool skip) {
    if (!CheckStep()) {
        return false;
    }
    if (mEntering) {
        mEntering = false;
        mRemaining = frames;
    }
    if (--mRemaining < 0 || !active) {
        NextStep();
        return false;
    }
    if (skip) {
        mRemaining = -1;
    }
    return true;
}

bool RPGolPhaseBase::WaitFrames(int frames, bool skip) {
    return Wait(frames, true, skip);
}

bool RPGolPhaseBase::WaitWhile(bool active, bool skip) {
    return Wait(INT_MAX, active, skip);
}

void RPGolPhaseBase::StartWipe() {
    RPSportsWipeText3D* wipe = RPSportsBaseScene::GetInstance()->GetWipeText();
    GXColor white = {255, 255, 255, 255};
    wipe->StartCapture(2, 0, white);
}

bool RPGolPhaseBase::IsWipeDone() const {
    return RPSportsBaseScene::GetInstance()->GetWipeText()->IsCaptureDone();
}

void RPGolPhaseBase::StartPlayerIntro() {
    fn_801FBEB4(RPSportsBaseScene::GetInstance()->GetPlayerIntro());
}

bool RPGolPhaseBase::IsPlayerIntroDone() const {
    return fn_801FBE84(RPSportsBaseScene::GetInstance()->GetPlayerIntro());
}

void RPGolPhaseBase::ShowStart(int mode) {
    fn_801F8890(RPSportsBaseScene::GetInstance()->GetGameStart(), mode);
}

bool RPGolPhaseBase::IsStartDone() const {
    return fn_801F8748(RPSportsBaseScene::GetInstance()->GetGameStart()) == 0;
}

void RPGolPhaseBase::ShowFinish() {
    fn_801F8750(RPSportsBaseScene::GetInstance()->GetGameStart());
}

bool RPGolPhaseBase::IsFinishDone() const {
    return fn_801F8748(RPSportsBaseScene::GetInstance()->GetGameStart()) == 0;
}

bool RPGolPhaseBase::IsATriggered() const {
    return lbl_804BF8D0->settings->GetController()->downTrigger(WPAD_BUTTON_A);
}

void RPGolPhaseBase::FinishTraining(int score, int first, int second) {
    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    lbl_804BF850->mUnk10 = true;
    lbl_804BF850->mUnk11 = true;
    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathSV()->Off();
    if (mem->GetMode() != 1) {
        RPSportsScore result;
        result.SetScore(0, first);
        result.SetScore(1, second);
        RPSportsPlayerMgr::GetInstance()->UpdateTrainingScore(result, -1);
        fn_801EE838(RPSportsBaseScene::GetInstance());
    } else {
        mem->SetCurrentScore(score);
        mem->NextScene();
    }
}
