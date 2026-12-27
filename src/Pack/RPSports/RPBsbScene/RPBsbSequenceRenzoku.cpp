#include <Pack/RPSports/RPBsbScene/RPBsbSequenceRenzoku.h>
#include <Pack/RPSports/RPBsbScene/RPBsbBatting2D.h>
#include <Pack/RPSports/RPBsbScene/RPBsbPitcher.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRemote.h>
#include <Pack/RPSports/RPBsbScene/RPBsbSoundActor.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsScore.h>

struct RPBsbTrainingBallData {
    u8 unk0[0xAC];
    bool hit;
    bool inPlay;
};

class RPBsbTrainingBall {
public:
    RPBsbTrainingBall();
    virtual ~RPBsbTrainingBall();
    virtual void Create();
    virtual void Load();
    virtual void Reset();
    virtual void Update();
    virtual void Draw();

    u8 unk4[4];
    RPBsbTrainingBallData* data;
    bool unkC;
    bool active;
    u8 unkE[0x18 - 0xE];
    nw4r::math::VEC3 scale;
    u8 unk24[0x78 - 0x24];
    f32 lifetime;
    u8 unk7C[0x94 - 0x7C];
};

class RPBsbTrainingBatter : public RPBsbAvatar {
public:
    RPBsbTrainingBatter();
    virtual ~RPBsbTrainingBatter();
    void InitPlayer(int player) {
        mPlayerType = 0;
        SetTeam(player, RPSportsPlayerMgr::GetInstance()->GetChannel(player));
        mUnk114 = 0;
        Configure();
    }
    void SetStart(const nw4r::math::VEC3& pos) {
        mStartPosition.x = pos.x;
        mStartPosition.y = pos.y;
        mStartPosition.z = pos.z;
    }
    void SetHand(u8 left) { mLeftHanded = left; }

    u8 unk155[0x280 - 0x155];
    bool hit;
    u8 unk281[0x28C - 0x281];
    f32 rangeX;
    f32 rangeY;
    f32 rangeZ;
    f32 frame;
    f32 rate;
    u8 unk2A0[8];
    void* bat;
    u8 unk2AC[0x4F0 - 0x2AC];
};

struct RPBsbPitchView {
    RPBsbPitchView();
    u8 unk0[0xEC];
    void* camera;
    RPBsbSequenceBase* owner;
    u8 unkF4[0x18C - 0xF4];
};

struct RPBsbTrainingPitch {
    RPBsbTrainingPitch();
    u8 unk0[4];
    RPBsbSequenceArgs* args;
    u8 unk8[0x14 - 8];
    RPBsbTrainingBall* ball;
    u8 unk18[0x88 - 0x18];
};

class RPBsbTrainingInput {
public:
    explicit RPBsbTrainingInput(RPBsbRemote*);
    u8 unk0[4];
    RPBsbSequenceArgs* args;
    u8 unk8[0x50 - 8];
};

extern "C" {
void fn_80272A5C(RPBsbSequenceBase*, RPBsbSequenceArgs*);
nw4r::math::VEC3 fn_8025749C(RPBsbField*);
void fn_80268894(RPBsbPitchView*, const nw4r::math::VEC3*);
void fn_80271B7C(RPBsbSequenceBase*);
void fn_801C48F4(RPBsbStateMachine*, void*);
int fn_801C4900(RPBsbStateMachine*, void*);
void fn_801BFD48(RPUtlObjBase*, u32, int);
void fn_801F8750(RPSportsLytGameStart*);
void fn_80270F58(RPBsbSequenceBase*, int);
void fn_80270FE0(RPBsbSequenceBase*, int);
void fn_80271010(RPBsbSequenceBase*, int);
void fn_80271170(RPBsbSequenceBase*, int);
void fn_80271294(RPBsbSequenceBase*, RPBsbTrainingBall*, f32);
void fn_802713E0(RPBsbSequenceBase*, RPBsbTrainingBall*, f32);
void fn_80271564(RPBsbSequenceBase*, f32);
void fn_8027169C(RPBsbSequenceBase*, RPBsbTrainingBatter*);
void fn_802717CC(RPBsbSequenceBase*, RPBsbPitcher*);
void fn_802718C8(RPBsbSequenceBase*, f32);
void fn_802718EC(RPBsbSequenceBase*, RPBsbTrainingBall*);
void fn_80271A50(RPBsbSequenceBase*, s32);
void fn_80271ADC(RPBsbSequenceBase*);
void fn_80272884(RPBsbSequenceBase*);
void fn_802728FC(RPBsbSequenceBase*);
void fn_80272908(RPBsbSequenceBase*);
void fn_802729E4(RPBsbSequenceBase*);
void fn_80252E7C(RPBsbTrainingBall*, RPBsbTrainingBall*);
void fn_8025307C(RPBsbTrainingBall*);
void fn_80253470(RPBsbTrainingBall*);
void fn_80253DBC(RPBsbTrainingBall*, int);
nw4r::math::VEC3 fn_80254AD0(RPBsbTrainingBallData*);
bool fn_80256EDC(RPBsbField*, RPBsbTrainingBall*, f32);
bool fn_802571A0(RPBsbField*, const nw4r::math::VEC3*);
void fn_802574C0(RPBsbField*, RPBsbPitcher*);
void fn_80257568(RPBsbField*, RPBsbTrainingBatter*);
void fn_8025E4CC(RPBsbTrainingBatter*, f32, int, f32);
void fn_8025F390(void*, int);
void fn_80268750(RPBsbPitchView*);
void fn_80268754(RPBsbPitchView*);
void fn_8026884C(RPBsbPitchView*);
void fn_8026C63C(RPBsbTrainingPitch*, f32);
}

static int sPitchCount = 30;
static f32 sTimeout = 100.0f;
static f32 sResultDelay = 60.0f;
static f32 sResultDuration = 120.0f;
static f32 sFastWait = 30.0f;
static f32 sSlowWait = 120.0f;
static f32 sRecovery = 30.0f;
static f32 sRate = 1.5f;
static f32 sRangeX = 20.0f;
static f32 sRangeY = 20.0f;
static f32 sRangeZ = 10.0f;
static f32 sHitRange = 120.0f;
static f32 sMaxHits = sPitchCount;

RPBsbSequenceRenzoku::State::~State() {}

void RPBsbSequenceRenzoku::State::Enter() {
    (mpOwner->*mEnter)(this);
}

void RPBsbSequenceRenzoku::State::Update() {
    (mpOwner->*mUpdate)(this);
}

RPBsbSequenceRenzoku::RPBsbSequenceRenzoku()
    : mUnk1C4(0), mpHud(NULL), mPitches(0), mHits(0), mBallIndex(-1),
      mComboTotal(0.0f) {
    mSetup.Set(this, &RPBsbSequenceRenzoku::BeginSetup, &RPBsbSequenceRenzoku::UpdateSetup);
    mPitch.Set(this, &RPBsbSequenceRenzoku::BeginPitch, &RPBsbSequenceRenzoku::UpdatePitch);
    mBatting.Set(this, &RPBsbSequenceRenzoku::BeginBatting, &RPBsbSequenceRenzoku::UpdateBatting);
    mWait.Set(this, &RPBsbSequenceRenzoku::BeginWait, &RPBsbSequenceRenzoku::UpdateWait);
}

RPBsbSequenceRenzoku::~RPBsbSequenceRenzoku() {}

void RPBsbSequenceRenzoku::Create(RPBsbSequenceArgs* args) {
    RPSportsPlayerMgr* mgr = RPSportsPlayerMgr::GetInstance();
    fn_80272A5C(this, args);
    nw4r::math::VEC3 start = fn_8025749C(args->field);
    mpView = new RPBsbPitchView();
    fn_80268894(mpView, &start);
    mpView->owner = this;
    RPBsbTrainingInput* input = new RPBsbTrainingInput(mpRemote);
    mpInput = input;
    input->args = args;
    mpPitch = new RPBsbTrainingPitch();
    mpPitch->args = args;
    mpBatters = new RPBsbTrainingBatter[BatterCount];
    for (int i = 0; i < BatterCount; ++i) {
        RPBsbTrainingBatter* batter = &mpBatters[i];
        batter->InitPlayer(i);
        batter->SetInput(reinterpret_cast<RPBsbPitchInput*>(mpInput));
        batter->SetStart(start);
        batter->SetHand(mgr->GetPlayer(i)->GetHandSecondary());
    }
    fn_80271B7C(this);
    mpBalls = new RPBsbTrainingBall[BallCount];
    for (int i = 0; i < BallCount; ++i) {
        RPBsbTrainingBall* ball = &mpBalls[i];
        ball->Create();
        ball->scale.x = 1.0f;
        ball->scale.y = 1.0f;
        ball->scale.z = 1.0f;
    }
    mpBall = mpBalls;
    mpHud = new RPBsbBatting2D();
    mpHud->VF_0xC();
}

void RPBsbSequenceRenzoku::Load() {
    fn_802729E4(this);
    mpHud->VF_0x10();
    RPBsbTrainingBall* ball = mpBalls;
    for (int i = 0; i < BallCount; ++i, ++ball) {
        ball->Load();
    }
    for (int i = 0; i < BatterCount; ++i) {
        mpBatters[i].Load();
    }
    mpPitcher->Load();
}

void RPBsbSequenceRenzoku::Reset() {
    fn_80272908(this);
    RPBsbTrainingBall* ball = mpBalls;
    for (int i = 0; i < BallCount; ++i, ++ball) {
        ball->Reset();
    }
    s32 player = RPSportsPlayerMgr::GetInstance()->GetCurrentPlayer();
    fn_80271A50(this, player);
    mpRemote->SetChannel(RPSportsPlayerMgr::GetInstance()->GetChannel(player));
    mpPitcher->Reset();
    mpHud->Reset();
}

int RPBsbSequenceRenzoku::Update(f32 step) {
    mStep = step;
    Tick();
    fn_802718C8(this, step);
    return fn_801C4900(this, mDoneState);
}

void RPBsbSequenceRenzoku::UpdateScene() {
    fn_802728FC(this);
    mpPitcher->Draw();
    mpBatter->Draw();
    fn_80268750(mpView);
    RPBsbTrainingBall* ball = mpBalls;
    for (int i = 0; i < BallCount; ++i, ++ball) {
        ball->Draw();
    }
}

void RPBsbSequenceRenzoku::DrawOpaque() {
    mpPitcher->VF_8025889C();
}

void RPBsbSequenceRenzoku::DrawShadow() {
    RPBsbTrainingBall* ball = mpBalls;
    for (int i = 0; i < BallCount; ++i, ++ball) {
        fn_8025307C(ball);
    }
}

void RPBsbSequenceRenzoku::Stop() {
    fn_80272884(this);
    mpHud->Stop();
}

static inline f32 ClampScore(f32 value, f32 max) {
    if (value > max) {
        value = max;
    } else if (value < 0.0f) {
        value = 0.0f;
    }
    return value;
}

// A perfect streak contributes 250 points in addition to 750 for all hits.
int RPBsbSequenceRenzoku::GetScore() {
    f32 combo = mComboTotal;
    f32 maxHits = sMaxHits;
    f32 total = (1.0f + maxHits) * maxHits * 0.5f;
    f32 hits = mHits;
    if (combo > total) {
        combo = total;
    } else if (combo < 0.0f) {
        combo = 0.0f;
    }
    if (hits > maxHits) {
        hits = maxHits;
    } else if (hits < 0.0f) {
        hits = 0.0f;
    }
    return 250.0f * (combo / total) + 750.0f * (hits / maxHits);
}

void RPBsbSequenceRenzoku::Finish() {
    RPSportsPlayerMgr* mgr = RPSportsPlayerMgr::GetInstance();
    RPSportsScore score;
    score.SetScore(0, mHits);
    mgr->UpdateTrainingScore(score, -1);
}

void RPBsbSequenceRenzoku::Begin() {
    fn_801C48F4(this, &mSetup);
}

void RPBsbSequenceRenzoku::BeginSetup(State*) {}

void RPBsbSequenceRenzoku::UpdateSetup(State*) {
    SetupTraining();
    fn_801C48F4(this, mStartState);
}

void RPBsbSequenceRenzoku::BeginPlay(void*) {
    mpHud->SetRemaining(sPitchCount);
    mpHud->SetHits(0);
    mpHud->Show();
}

void RPBsbSequenceRenzoku::UpdatePlay(void*) {
    fn_80271564(this, mStep);
    mpPitcher->Update(mStep);
    fn_801C48F4(this, &mPitch);
}

void RPBsbSequenceRenzoku::BeginPitch(State*) {
    RPBsbTrainingBall* ball = mpBalls;
    for (int i = 0; i < BallCount; ++ball, ++i) {
        if (!ball->active) {
            mBallIndex = i;
            mpBall = ball;
            break;
        }
    }
    ball = mpBall;
    ball->Reset();
    RPBsbTrainingPitch* pitch = mpPitch;
    pitch->ball = ball;
    fn_8026C63C(pitch, mHits / sMaxHits);
    fn_8026884C(mpView);
    fn_802718EC(this, ball);
}

void RPBsbSequenceRenzoku::UpdatePitch(State*) {
    UpdateActors(mStep);
    if (mpPitcher->HasReleased()) {
        fn_801C48F4(this, &mBatting);
    }
}

void RPBsbSequenceRenzoku::BeginBatting(State*) {
    ++mPitches;
    mTimer = 0.0f;
    mpHud->AnimateRemaining(sPitchCount - mPitches);
}

void RPBsbSequenceRenzoku::BeginWait(State*) {
    f32 progress = ClampScore(mHits / sMaxHits, 1.0f);
    mTimer = progress * (sFastWait - sSlowWait) + sSlowWait;
}

void RPBsbSequenceRenzoku::UpdateWait(State*) {
    UpdateActors(mStep);
    mTimer -= mStep;
    if (mTimer < 0.0f) {
        mTimer = 0.0f;
        if (sPitchCount - mPitches == 0) {
            if (mCombo > 0) {
                mpHud->HideHits();
            }
            mCombo = 0;
            fn_801C48F4(this, mResultState);
        } else {
            fn_801C48F4(this, &mPitch);
        }
    }
}

void RPBsbSequenceRenzoku::BeginResult(void*) {
    mStage = 0;
    mTimer = 0.0f;
    mpHud->Hide();
}

void RPBsbSequenceRenzoku::UpdateResult(void*) {
    UpdateActors(mStep);
    mTimer += mStep;
    switch (mStage) {
    case 0:
        if (mTimer > sResultDelay) {
            fn_801F8750(RPSportsBaseScene::GetInstance()->GetGameStart());
            fn_80270FE0(this, 5);
            mpArgs->field->mActive = false;
            mTimer = 0.0f;
            ++mStage;
        }
        break;
    case 1:
        if (mTimer > sResultDuration) {
            fn_80271010(this, 1);
            fn_801C48F4(this, mDoneState);
        }
        break;
    }
}

void RPBsbSequenceRenzoku::SetupTraining() {
    fn_80271ADC(this);
    mpHud->Reset();
    fn_801BFD48(mpHud, 0x3FFE, 0);
    fn_802717CC(this, mpPitcher);
    fn_8027169C(this, mpBatter);
    RPBsbTrainingBall* ball = mpBalls;
    for (int i = 0; i < BallCount; ++i, ++ball) {
        fn_80253DBC(ball, 0);
    }
    fn_8025F390(mpBatter->bat, 1);
    mpBatter->frame = 0.0f;
    mpBatter->rate = sRate;
    mpBatter->rangeX = sRangeX;
    mpBatter->rangeY = sRangeY;
    mpBatter->rangeZ = sRangeZ;
    mpPitcher->SetRecoveryTime(sRecovery);
    RPBsbField* field = mpArgs->field;
    fn_80257568(field, mpBatter);
    fn_802574C0(field, mpPitcher);
    mPitches = 0;
    mBallIndex = -1;
    mHits = 0;
    mCombo = 0;
    mBestCombo = 0;
    mComboTotal = 0.0f;
}

void RPBsbSequenceRenzoku::UpdateActors(f32 step) {
    UpdateBalls(step);
    mpPitcher->Update(step);
    UpdateCamera(mpView->camera);
    fn_80268754(mpView);
}

// Advance the active pitch separately, then test each unordered ball pair once.
void RPBsbSequenceRenzoku::UpdateBalls(f32 step) {
    RPBsbTrainingBall* ball = mpBalls;
    for (int i = 0; i < BallCount; ++i, ++ball) {
        RPBsbTrainingBallData* data = ball->data;
        if (mBallIndex == i) {
            if (!data->inPlay) {
                fn_802713E0(this, ball, step);
            } else {
                fn_80271294(this, ball, step);
                fn_8025E4CC(mpBatter, step, 0, 0.0f);
            }
        } else {
            fn_80271294(this, ball, step);
        }
        for (int j = i + 1; j < BallCount; ++j) {
            fn_80252E7C(ball, &mpBalls[j]);
        }
    }
}

static inline int ClampIndex(int index, int last) {
    if (index < 0) {
        index = 0;
    } else if (index > last) {
        index = last;
    }
    return index;
}

void RPBsbSequenceRenzoku::PlayCombo(int combo) {
    static const int cues[] = {28, 29, 30, 31, 32, 33, 34, 35, 36, 37};
    if (combo < 0) {
        fn_80270F58(this, 38);
        mpSound->PlaySequence(0);
    } else {
        fn_80270F58(this, cues[ClampIndex(combo - 1, 9)]);
        if (combo == 15 || combo == 20 || (combo >= 25 && combo <= 30)) {
            fn_80270F58(this, 47);
        }
        mpSound->PlaySequence(combo);
    }
}

void RPBsbSequenceRenzoku::UpdateBatting(State*) {
    static const int milestones[] = {99, 100, 101, 102, 103, 104};
    RPBsbTrainingBall* ball = mpBall;
    RPBsbTrainingBallData* data = ball->data;
    nw4r::math::VEC3 position = fn_80254AD0(data);
    RPBsbField* field = mpArgs->field;
    bool missed = false;
    UpdateActors(mStep);
    mTimer += mStep;
    if (data->hit) {
        ball->lifetime = 480.0f;
        if (mpBatter->hit && fn_80256EDC(field, ball, sHitRange)) {
            mpHud->AnimateHits(++mHits);
            if (mCombo == 0) {
                mpHud->ShowHits();
            }
            if (++mCombo > 1) {
                mpHud->SetCombo(mCombo);
            }
            PlayCombo(mCombo);
            if (mCombo > 0 && mCombo % 5 == 0) {
                fn_80271170(this, milestones[ClampIndex(mCombo / 5 - 1, 5)]);
            }
            mComboTotal += mCombo;
            if (mCombo > mBestCombo) {
                mBestCombo = mCombo;
            }
        } else {
            PlayCombo(-1);
            missed = true;
        }
        fn_801C48F4(this, &mWait);
    } else if (fn_802571A0(field, &position)) {
        fn_80253DBC(ball, 0);
        fn_80253470(ball);
        PlayCombo(-1);
        missed = true;
        fn_801C48F4(this, &mWait);
    } else if (mTimer > sTimeout) {
        missed = true;
        fn_801C48F4(this, &mWait);
    }
    if (missed) {
        if (mCombo > 0) {
            mpHud->HideHits();
        }
        mCombo = 0;
    }
}
