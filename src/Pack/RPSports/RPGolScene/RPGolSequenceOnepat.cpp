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
struct GolfDemoContext {
    u8 pad[0x6C];
    bool unk6C;
    u8 pad6D[0x88 - 0x6D];
    bool unk88;
};
extern GolfDemoContext* lbl_804BF868;
extern "C" {
bool fn_80297088(RPGolBall*);
bool fn_80297124(RPGolBall*);
void fn_80290F98(GolfDemoContext*, int, int);
void fn_802B51B0(RPGolCameraMap*);
void fn_8029E62C(ClubSettings*, int);
const Vec* fn_80292294(GolfDemoContext*);
bool fn_801F4FA8(RPSportsWipeText3D*, int);
void fn_801F5014(RPSportsWipeText3D*, int, int, int, f32, f32);
void fn_802977C8(RPGolBall*);
void fn_802937C8(GolfDemoContext*);
void fn_802A0674(ClubSettings*, bool, bool);
void fn_8029F0A0(ClubSettings*, bool, bool);
}
static inline RPGolSequenceOnepat* GetSequence() {
    return lbl_804BF920->GetOnepat();
}
static inline void StartPoint(RPGolSequenceOnepat* sequence, bool retry) {
    RPGolBall* ball = lbl_804BF890->mpCurrentBall;
    if (ball->mMoving)
        fn_802977C8(ball);
    lbl_804BF8C4->FindPoint(sequence->mCourses[sequence->mPoint],
                            sequence->mPoints[sequence->mPoint]);
    fn_802937C8(lbl_804BF868);
    fn_802A0674(lbl_804BF8D0->settings, retry, true);
    lbl_804BF850->StartHole(0);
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
struct OnepatAudio {
    u8 pad[0x924];
    nw4r::snd::SoundHandle stream;
    u8 pad928[0x940 - 0x928];
    u32 tick;
    u32 elapsed;
    u8 pad948[0x970 - 0x948];
    bool disabled;
};
static inline void StartMusic() {
    RPSndAudioMgr* mgr = RPSndAudioMgr::GetInstance();
    OnepatAudio* audio = reinterpret_cast<OnepatAudio*>(mgr);
    if (audio->stream.IsAttachedSound() && audio->stream.GetId() == 0x6D)
        return;
    if (audio->disabled)
        return;
    reinterpret_cast<nw4r::snd::SoundHandle*>(reinterpret_cast<u8*>(mgr) +
                                              0x924)
        ->Stop(0);
    audio->tick = OSGetTick();
    audio->elapsed = 0;
    mgr->startSound(&audio->stream, 0x6DU);
}

static inline void SelectPoints(RPGolSequenceOnepat* sequence) {
    RPGolConfig* config = lbl_804BF8C4;
    for (int i = 0; i < 10; i++)
        config->SelectPoint(i + 1, &sequence->mCourses[i],
                            &sequence->mPoints[i]);
}
void RPGolSequenceOnepat::Phase0::Update() {
    BeginFrame();
    if (CheckStep() && NextStep()) {
        RPGolSequenceOnepat* sequence = GetSequence();
        SelectPoints(sequence);
        sequence = GetSequence();
        sequence->mDistance = 0.0f;
        sequence->mPoint = 0;
        sequence->mUnkE8 = 0;
        sequence->mLives = 5;
        StartPoint(GetSequence(), false);
    }
    switch (lbl_804BF8C4->mode) {
    case 3:
        RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase1);
        break;
    case 6:
        RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase2);
        break;
    }
}
void RPGolSequenceOnepat::Phase1::Update() {
    BeginFrame();
    if (CheckStep() && NextStep())
        RPGolCameraManager::SelectShotAlternate();
    if (CheckStep() && NextStep())
        StartPlayerIntro();
    if (WaitWhile(!IsPlayerIntroDone(), false))
        return;
    if (CheckStep() && NextStep())
        StartWipe();
    if (WaitFrames(1, false))
        return;
    if (CheckStep() && NextStep())
        RPGolCameraManager::SelectShot();
    if (WaitWhile(!IsWipeDone(), false))
        return;
    RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase3);
}
void RPGolSequenceOnepat::Phase2::Update() {
    BeginFrame();
    RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase3);
}
void RPGolSequenceOnepat::Phase3::Update() {
    BeginFrame();
    if (WaitFrames(10, false))
        return;
    if (CheckStep() && NextStep())
        ShowStart(0x6D);
    if (WaitWhile(!IsStartDone(), false))
        return;
    RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase6);
}
void RPGolSequenceOnepat::Phase4::Update() {
    BeginFrame();
    if (CheckStep() && NextStep())
        StartWipe();
    if (WaitFrames(1, false))
        return;
    if (CheckStep() && NextStep()) {
        fn_8029F0A0(lbl_804BF8D0->settings, false, false);
        lbl_804BF948->SetVisible(2, false);
        StartPoint(GetSequence(), false);
        StartMusic();
    }
    if (WaitWhile(!IsWipeDone(), false))
        return;
    if (CheckStep() && NextStep()) {
        RPGolLayoutManager* layout = lbl_804BF948;
        layout->GetArg()->SetStartPoint(GetSequence()->mPoint + 1);
        layout->SetVisible(7, true);
        PlaySound(0x57);
    }
    bool finished = lbl_804BF948->IsFinished(7);
    if (WaitWhile(!finished, false))
        return;
    RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase6);
}

static inline bool IsMoving() {
    RPGolBall* ball = lbl_804BF890->mpCurrentBall;
    const int* state = reinterpret_cast<const int*>(ball->mUnk92 + 6);
    if (state[0] != 0 && state[1] / 4 > 60)
        return false;
    return ball->mMoving;
}
void RPGolSequenceOnepat::Phase6::Update() {
    BeginFrame();
    if (CheckStep() && NextStep()) {
        RPGolSequenceOnepat* sequence = GetSequence();
        RPGolSequenceManager::ResetHint(sequence->mPoint == 0 &&
                                        sequence->mLives == 5);
        fn_80290F98(lbl_804BF868, 0, 0);
        GetSequence()->ShowLives();
        lbl_804BF868->unk6C = true;
        lbl_804BF868->unk88 = true;
        fn_802B51B0(RPGolCameraManager::GetMap());
        lbl_804BF8D0->settings->pad[0x36] = true;
        lbl_804BF8D0->guideVisible = true;
        RPGolPlayerManager* players = lbl_804BF8D0;
        fn_8029E62C(players->settings, 0);
        players->shotEnabled = true;
    }
    if (IsCurrent()) {
        lbl_804BF8D0->UpdateLayout();
        RPGolSequenceManager::UpdateHint();
    }
    if (WaitWhile(!lbl_804BF890->mpCurrentBall->mMoving ||
                      RPGolSequenceManager::IsHintClosing(),
                  false))
        return;
    if (CheckStep() && NextStep()) {
        RPGolSequenceManager::ResetHint(false);
        OnepatAudio* audio =
            reinterpret_cast<OnepatAudio*>(RPSndAudioMgr::GetInstance());
        if (audio->stream.IsAttachedSound())
            audio->stream.Stop(5);
    }
    if (WaitWhile(IsMoving(), false))
        return;
    RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase7);
}
static inline void RecordShot(RPGolSequenceOnepat* sequence) {
    if (fn_80297124(lbl_804BF890->mpCurrentBall))
        sequence->mDistance = 0.0f;
    else {
        const Vec* const position = lbl_804BF890->mpCurrentBall->GetPosition();
        const Vec* cup = fn_80292294(lbl_804BF868);
        nw4r::math::VEC2 delta(position->x - cup->x, position->z - cup->z);
        sequence->mDistance =
            nw4r::math::FSqrt(delta.x * delta.x + delta.y * delta.y);
    }
    if (0.0f == sequence->mDistance)
        sequence->mPoint++;
    else
        sequence->mLives--;
}
static inline void SelectNext(RPGolSequenceOnepat* sequence) {
    if (sequence->mPoint >= 10)
        RPGolSequenceManager::SetNextPhase(&sequence->mPhase9);
    else if (sequence->mLives == 0)
        RPGolSequenceManager::SetNextPhase(&sequence->mPhase8);
    else if (0.0f == sequence->mDistance)
        RPGolSequenceManager::SetNextPhase(&sequence->mPhase4);
    else
        RPGolSequenceManager::SetNextPhase(&sequence->mPhase5);
}
void RPGolSequenceOnepat::Phase7::Update() {
    BeginFrame();
    if (CheckStep() && NextStep()) {
        RecordShot(GetSequence());
        GetSequence()->ShowResult();
    }
    IsCurrent();
    if (WaitFrames(120, IsATriggered()))
        return;
    if (CheckStep() && NextStep())
        lbl_804BF948->SetVisible(9, false);
    if (WaitWhile(!lbl_804BF948->IsFinished(9) ||
                      !fn_801F4FA8(
                          RPSportsBaseScene::GetInstance()->GetWipeText(), 10),
                  false))
        return;
    if (CheckStep() && NextStep()) {
        RPGolSequenceOnepat* sequence = GetSequence();
        SelectNext(sequence);
    }
}
void RPGolSequenceOnepat::Phase9::Update() {
    BeginFrame();
    if (CheckStep() && NextStep())
        fn_8029F0A0(lbl_804BF8D0->settings, false, false);
    if (CheckStep() && NextStep()) {
        lbl_804BF948->SetVisible(2, false);
        lbl_804BF948->SetVisible(12, true);
        PlaySound(0x8C);
    }
    if (WaitFrames(120, false))
        return;
    if (CheckStep() && NextStep())
        lbl_804BF948->SetVisible(12, false);
    bool finished = lbl_804BF948->IsFinished(12);
    if (WaitWhile(!finished, false))
        return;
    RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase10);
}
void RPGolSequenceOnepat::Phase8::Update() {
    BeginFrame();
    if (CheckStep() && NextStep())
        fn_8029F0A0(lbl_804BF8D0->settings, false, false);
    if (CheckStep() && NextStep())
        lbl_804BF948->SetVisible(2, false);
    RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase10);
}

void RPGolSequenceOnepat::Phase5::Update() {
    BeginFrame();
    if (CheckStep() && NextStep())
        StartWipe();
    if (WaitFrames(1, false))
        return;
    if (CheckStep() && NextStep()) {
        fn_8029F0A0(lbl_804BF8D0->settings, true, false);
        lbl_804BF948->SetVisible(2, false);
        StartPoint(GetSequence(), true);
        StartMusic();
    }
    if (WaitWhile(!IsWipeDone(), false))
        return;
    RPGolSequenceManager::SetNextPhase(&GetSequence()->mPhase6);
}
static inline int GetScore(RPGolSequenceOnepat* sequence) {
    int bonus = 50 - 4 * lbl_804BF8D0->practiceCount;

    int score =
        sequence->mPoint * 90 + sequence->mLives * 10 + (bonus < 0 ? 0 : bonus);
    if (score < 0)
        score = 0;
    else if (score > 1000)
        score = 1000;
    return score;
}
void RPGolSequenceOnepat::Phase10::Update() {
    BeginFrame();
    if (WaitFrames(60, false))
        return;
    if (CheckStep() && NextStep())
        ShowFinish();
    if (WaitWhile(!IsFinishDone(), false))
        return;
    if (CheckStep() && NextStep()) {
        RPGolSequenceOnepat* sequence = GetSequence();
        int score = GetScore(sequence);
        int points = sequence->mPoint;
        bool platinum = RPSportsPlayerMgr::GetInstance()
                            ->GetPlayer(lbl_804BF8D0->CurrentIndex())
                            ->GetTrainingMedal() == 4;
        bool perfect = sequence->mPoint == 10;
        if (perfect)
            perfect = sequence->mLives == 5;
        if (perfect)
            perfect = !platinum;
        FinishTraining(score, points, perfect);
    }
}
void RPGolSequenceOnepat::ShowLives() {
    lbl_804BF948->SetVisible(2, true);
    RPGolLayoutArg* arg = lbl_804BF948->GetArg();
    arg->mMode = 2;
    arg->mUnk38 = false;
    for (int i = 0; i < 5; i++) {
        int index = 4 - i;
        if (mLives + i > 5)
            arg->mUnk41[index] = 0;
        else if (mLives + i == 5)
            arg->mUnk41[index] = 5;
        else
            arg->mUnk41[index] = 1;
    }
}
void RPGolSequenceOnepat::ShowResult() {
    if (0.0f == mDistance) {
        fn_801F5014(RPSportsBaseScene::GetInstance()->GetWipeText(), 0, 10, 0,
                    0.0f, 0.0f);
        PlaySound(0x54);
        PlaySound(0x80);
    } else {
        RPGolLayoutArg* arg = lbl_804BF948->GetArg();
        PlaySound(0x3E);
        if (mLives > 0) {
            arg->mTryAgain = true;
            PlaySound(0x87);
        } else
            arg->mTryAgain = false;
        bool near = fn_80297088(lbl_804BF890->mpCurrentBall);
        arg->SetDistance(mDistance);
        arg->mUseShortDistance = near;
        int lie = 7;
        arg->mUnk80 = false;
        if (near)
            lie = 0;
        arg->mLie = lie;
        lbl_804BF948->SetVisible(9, true);
    }
}
