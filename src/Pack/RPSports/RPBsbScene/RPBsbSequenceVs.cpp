#include <Pack/RPSports/RPBsbScene/RPBsbDrawManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsbFielderManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsbPitcher.h>
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceVs.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTraining.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsWipeText3D.h>

struct GameScore {
    u8 unk0[0x60];
    int inning;
};
struct VsCameraArgs {
    RPBsbPitcher* pitcher;
    RPBsbTrainingBatter* batter;
    RPBsbTrainingBall* ball;
    RPBsbFielderManager* fielders;
    RPBsbRunnerManager* runners;
    RPUtlObjBase* score;
    int side, team;
    int mode;
};
class RPBsbNotice : public RPUtlObjBase {
public:
    virtual ~RPBsbNotice();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x1C();
    virtual void Stop();
    void Show();
    void Hide();

private:
    RPUtlObjBase* mpLayout;
    int mState;
};
extern "C" {
void fn_8027162C(RPBsbSequenceBase*, f32);
int fn_801C4900(RPBsbStateMachine*, void*);
void fn_80272884(RPBsbSequenceBase*);
void fn_80271ADC(RPBsbSequenceBase*);
void fn_801BFD48(RPUtlObjBase*, u32, int);
void fn_801C48F4(RPBsbStateMachine*, void*);
void fn_80271580(RPBsbSequenceBase*, f32);
void fn_801C4914(RPBsbStateMachine*);
void fn_80267584(RPBsbPitchView*);
int fn_802656A4(GameScore*, int, int);
int fn_80271EE8(RPBsbSequenceBase*);
void fn_80278C80(RPBsbSequenceCamera*, int, int);
void fn_80278C6C(RPBsbSequenceCamera*, int, int);
void fn_80278AF4(RPBsbSequenceCamera*, int);
void fn_80253DBC(RPBsbTrainingBall*, int);
bool fn_80271D74(RPBsbSequenceBase*);
void fn_8025307C(RPBsbTrainingBall*);
}
static f32 sCaptureDelay = 30.0f;
void RPBsbSequenceVs::Finish() {}
int RPBsbSequenceVs::GetScore() {
    return 0;
}
void RPBsbSequenceVs::State::Update() {
    (mpOwner->*mUpdate)(this);
}
void RPBsbSequenceVs::State::Enter() {
    (mpOwner->*mEnter)(this);
}
RPBsbSequenceVs::State::~State() {}
RPBsbSequenceVs::~RPBsbSequenceVs() {}
int RPBsbSequenceVs::Update(f32 step) {
    mStep = step;
    fn_8027162C(this, step);
    Tick();
    UpdateClock(step);
    return fn_801C4900(this, &done);
}
void RPBsbSequenceVs::Stop() {
    fn_80272884(this);
    hud[1]->Stop();
    hud[2]->Stop();
    hud[0]->Stop();
    hud[5]->Stop();
    hud[3]->Stop();
    hud[4]->Stop();
    hud[6]->Stop();
    gate->Stop();
}
void RPBsbSequenceVs::Begin() {
    fn_80271ADC(this);
    side = 0;
    hud[3]->Reset();
    fn_801BFD48(hud[3], 0x3ffe, 0);
    fn_801BFD48(hud[1], 0x4000, 0);
    fn_801BFD48(hud[2], 0x4000, 0);
    fn_801BFD48(hud[4], 0x3ffe, 0);
    fn_801BFD48(gate, 0x4000, 0);
    hud[1]->Reset();
    hud[2]->Reset();
    hud[4]->Reset();
    lbl_804BF840->EnableViews(false, false);
    fn_801C48F4(this, &setup);
}
void RPBsbSequenceVs::VF_0x6C() {
    mStage = 0;
    mTimer = 0.0f;
}
void RPBsbSequenceVs::VF_0x70() {
    f32 step = mStep;
    RPSportsWipeText3D* wipe = RPSportsBaseScene::GetInstance()->GetWipeText();
    fn_80271580(this, step);
    mTimer += step;
    switch (mStage) {
    case 0:
        if (mTimer > sCaptureDelay) {
            GXColor white = {255, 255, 255, 255};
            wipe->StartCapture(5, 1, white);
            fn_801C48F4(this, &pitch);
        }
        break;
    }
}
void RPBsbSequenceVs::BeginJudge(State*) {
    mTimer = 0.0f;
    fn_801C4914(judgeSequence);
}
void RPBsbSequenceVs::BeginResultScreen(State*) {
    mStage = 0;
    mTimer = 0.0f;
    fn_80267584(mpView);
}
void RPBsbSequenceVs::UpdateEnd(State*) {}
void RPBsbSequenceVs::VF_0x84() {}
void RPBsbSequenceVs::VF_0x88() {}
void RPBsbSequenceVs::UpdateScore() {
    GameScore* score = mpView->score;
    int inning = score->inning;
    int digit = fn_802656A4(score, team, inning);
    mpArgs->field->SetDigit(true, team, inning, digit);
}
void RPBsbSequenceVs::ReturnToBase() {
    fielderMgr->ReturnToBase();
}
void RPBsbSequenceVs::SetCameras() {
    if (fn_80271EE8(this)) {
        fn_80278C80(mpCamera, 1, 1);
        fn_80278C6C(*reinterpret_cast<RPBsbSequenceCamera**>(unk10C), 2, 1);
        fn_80278AF4(*reinterpret_cast<RPBsbSequenceCamera**>(unk10C), 3);
    } else {
        if ((reinterpret_cast<u8*>(mpArgs) + 8 * side)[0x22])
            fn_80278C6C(mpCamera, 3, 1);
        else
            fn_80278C80(mpCamera, 0, 1);
        fn_80278C6C(*reinterpret_cast<RPBsbSequenceCamera**>(unk10C), 2, 1);
    }
}
void RPBsbSequenceVs::ShowPitcher() {
    RPBsbFielder* f = fielderMgr->FindPosition(1);
    RPBsbField* field = mpArgs->field;
    mpPitcher->mEnabled = true;
    field->SetPitcherShadow(mpPitcher);
    f->mEnabled = false;
}
void RPBsbSequenceVs::RestorePitcher() {
    RPBsbFielder* f = fielderMgr->FindPosition(1);
    RPBsbField* field = mpArgs->field;
    mpPitcher->mEnabled = true;
    field->SetPitcherShadow(mpPitcher);
    f->mEnabled = false;
}
void RPBsbSequenceVs::SetRunnerCamera() {
    fn_80278AF4(mpCamera, 11);
}
void RPBsbSequenceVs::BeginFielding() {
    fn_80253DBC(mpBall, 1);
    fielderMgr->BeginFielding();
    if (!(mpView->flags & 0x20000))
        gate->StartWait(0);
}
void RPBsbSequenceVs::SetPitcherVisibility(int show, int substitute) {
    RPBsbFielder* f = fielderMgr->FindPosition(1);
    RPBsbField* field = mpArgs->field;
    if (show) {
        mpPitcher->mEnabled = true;
        field->SetPitcherShadow(mpPitcher);
    } else {
        mpPitcher->mEnabled = false;
        field->ResetShadow(1);
    }
    if (substitute)
        f->mEnabled = true;
    else
        f->mEnabled = false;
}
void RPBsbSequenceVs::UpdateCamera(void* data) {
    VsCameraArgs* args = static_cast<VsCameraArgs*>(data);
    args->pitcher = mpPitcher;
    args->batter = mpBatter;
    args->ball = mpBall;
    args->fielders = fielderMgr;
    args->runners = runnerMgr;
    args->score = hud[1];
    args->side = side;
    args->team = team;
    args->mode = 0;
}
void RPBsbSequenceVs::ShowNotice() {
    if (fn_80271D74(this))
        (*reinterpret_cast<RPBsbNotice**>(unk138 + 4))->Show();
}
void RPBsbSequenceVs::HideNotice() {
    (*reinterpret_cast<RPBsbNotice**>(unk138 + 4))->Hide();
}
void RPBsbSequenceVs::DrawBefore() {
    RPBsbFielder* teamA = fielders[0];
    for (int i = 0; i < 9; ++i)
        teamA[i].UpdateVisibility();
    RPBsbFielder* teamB = fielders[1];
    for (int i = 0; i < 9; ++i)
        teamB[i].UpdateVisibility();
}
void RPBsbSequenceVs::DrawShadow() {
    fn_8025307C(mpBall);
    for (int i = 0; i < 9; ++i) {
        RPBsbFielder* f = fielderMgr->GetFielder(i);
        if (f)
            f->VF_0x48();
    }
}
void RPBsbSequenceVs::VF_0x40() {}
void RPBsbSequenceVs::DrawExtra() {}
RPBsbVsGate::~RPBsbVsGate() {}
void RPBsbVsGate::Reset() {
    state = 0;
    timer = 0.0f;
}
void RPBsbVsGate::StartWait(int mode) {
    state = 10;
    alternate = mode;
    timer = 0.0f;
}
bool RPBsbVsGate::IsDone() const {
    return state == 30;
}
bool RPBsbVsGate::IsWaiting() const {
    if (state == 0 || state == 30)
        return false;
    return true;
}
