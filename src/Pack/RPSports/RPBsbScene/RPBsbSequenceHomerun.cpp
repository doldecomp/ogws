#include <Pack/RPSports/RPBsbScene/RPBsbSequenceHomerun.h>
#include <Pack/RPSports/RPBsbScene/RPBsbFeet2D.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGameText2D.h>
#include <Pack/RPSports/RPBsbScene/RPBsbHomerun2D.h>
#include <Pack/RPSports/RPBsbScene/RPBsbLytHomerun.h>
#include <Pack/RPSports/RPBsbScene/RPBsbSpeed2D.h>
#include <Pack/RPSports/RPBsbScene/RPBsbPitcher.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRemote.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsScore.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTrainingBall.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTraining.h>

struct RPBsbSequenceCamera {
    u8 unk0[0x20D];
    bool celebrate;
    u8 unk20E[0x270 - 0x20E];
    RPBsbTrainingBall* ball;
};

extern "C" {
nw4r::math::VEC3 fn_801BF1CC(const nw4r::math::VEC3*, const nw4r::math::VEC3*);
nw4r::math::VEC3 fn_802685A4(RPBsbPitchView*);
void fn_8026C834(RPBsbTrainingPitch*, u8, int);
void fn_80270A70(void*, RPBsbTrainingBatter*, RPBsbTrainingBall*, RPBsbTrainingPitch*);
bool fn_80270F40(RPBsbSequenceBase*, const nw4r::math::VEC3*);
void fn_802710CC(RPBsbSequenceBase*, int);
f32 fn_80271900(RPBsbSequenceBase*);
void fn_8027192C(RPBsbSequenceBase*, RPBsbFeet2D*, RPBsbTrainingBall*);
void fn_80271994(RPBsbSequenceBase*, RPBsbSpeed2D*, RPBsbTrainingBall*, int);
bool fn_80271C58(RPBsbSequenceBase*);
void fn_80278AF4(RPBsbSequenceCamera*, int);
void fn_80272A5C(RPBsbSequenceBase*, RPBsbSequenceArgs*);
EGG::Vector3f fn_8025749C(RPBsbField*);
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
void fn_80253470(RPBsbTrainingBall*);
void fn_80253DBC(RPBsbTrainingBall*, int);
nw4r::math::VEC3 fn_80254AD0(RPBsbTrainingBallData*);
void fn_802574C0(RPBsbField*, RPBsbPitcher*);
void fn_80257568(RPBsbField*, RPBsbTrainingBatter*);
void fn_8025F390(void*, int);
void fn_80268750(RPBsbPitchView*);
void fn_8026884C(RPBsbPitchView*);
}

static int sShortGame = 3;
static int sFullGame = 10;
static f32 sResultDelay = 60.0f;
static f32 sResultDuration = 120.0f;
static f32 sWait = 30.0f;
static f32 sMaxDistance = 180.0f;

RPBsbSequenceHomerun::State::~State() {}

void RPBsbSequenceHomerun::State::Enter() {
    (mpOwner->*mEnter)(this);
}

void RPBsbSequenceHomerun::State::Update() {
    (mpOwner->*mUpdate)(this);
}

RPBsbSequenceHomerun::RPBsbSequenceHomerun()
    : mpFeet(NULL), mpSpeed(NULL), mpHud(NULL), mpCommon(NULL), mpLayout(NULL),
      mUnk218(0), mMode(0), mPitches(0), mHomeruns(0), mScore(0.0f), mUnk234(0.0f) {
    mSetup.Set(this, &RPBsbSequenceHomerun::BeginSetup, &RPBsbSequenceHomerun::UpdateSetup);
    mPitch.Set(this, &RPBsbSequenceHomerun::BeginPitch, &RPBsbSequenceHomerun::UpdatePitch);
    mBatting.Set(this, &RPBsbSequenceHomerun::BeginBatting, &RPBsbSequenceHomerun::UpdateBatting);
    mFlight.Set(this, &RPBsbSequenceHomerun::BeginFlight, &RPBsbSequenceHomerun::UpdateFlight);
    mOutcome.Set(this, &RPBsbSequenceHomerun::BeginOutcome, &RPBsbSequenceHomerun::UpdateOutcome);
    mWait.Set(this, &RPBsbSequenceHomerun::BeginWait, &RPBsbSequenceHomerun::UpdateWait);
}

RPBsbSequenceHomerun::~RPBsbSequenceHomerun() {}

void RPBsbSequenceHomerun::Create(RPBsbSequenceArgs* args) {
    RPSportsPlayerMgr* mgr = RPSportsPlayerMgr::GetInstance();
    fn_80272A5C(this, args);
    EGG::Vector3f start = fn_8025749C(args->field);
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
        batter->flag286 = true;
        batter->flag284 = false;
    }
    fn_80271B7C(this);
    mpBall = new RPBsbTrainingBall();
    mpBall->Create();
    RPBsbTrainingBall* ball = mpBall;
    ball->scale.x = 1.0f;
    ball->scale.y = 1.0f;
    ball->scale.z = 1.0f;
    mpCommon = new RPBsbLytCommon();
    mpCommon->VF_0xC();
    mpFeet = new RPBsbFeet2D(reinterpret_cast<RPBsbBall*>(mpBall), start, fn_80271900(this));
    mpFeet->VF_0xC();
    mpFeet->SetLayout(mpCommon);
    mpSpeed = new RPBsbSpeed2D();
    mpSpeed->VF_0xC();
    mpSpeed->SetLayout(mpCommon);
    mpLayout = new RPBsbLytHomerun();
    mpLayout->VF_0xC();
    mpHud = new RPBsbHomerun2D();
    mpHud->VF_0xC();
    mpHud->SetLayout(mpLayout);
}

void RPBsbSequenceHomerun::Load() {
    fn_802729E4(this);
    mpBall->Load();
    for (int i = 0; i < BatterCount; ++i) {
        mpBatters[i].Load();
    }
    mpPitcher->Load();
    mpHud->VF_0x10();
    mpSpeed->VF_0x10();
    mpCommon->VF_0x10();
    mpLayout->VF_0x10();
}

void RPBsbSequenceHomerun::Reset() {
    fn_80272908(this);
    mpBall->Reset();
    s32 player = RPSportsPlayerMgr::GetInstance()->GetCurrentPlayer();
    fn_80271A50(this, player);
    mpRemote->SetChannel(RPSportsPlayerMgr::GetInstance()->GetChannel(player));
    mpPitcher->Reset();
    mpHud->Reset();
    mpSpeed->Reset();
    mpFeet->Reset();
    mpCommon->Reset();
    mpLayout->Reset();
}

int RPBsbSequenceHomerun::Update(f32 step) {
    mStep = step;
    Tick();
    fn_802718C8(this, step);
    return fn_801C4900(this, mDoneState);
}

void RPBsbSequenceHomerun::UpdateScene() {
    fn_802728FC(this);
    mpPitcher->Draw();
    mpBatter->Draw();
    fn_80268750(mpView);
    mpBall->Draw();
}

void RPBsbSequenceHomerun::Stop() {
    fn_80272884(this);
    mpHud->Stop();
    mpSpeed->Stop();
    mpFeet->Stop();
    mpCommon->Stop();
    mpLayout->Stop();
}

int RPBsbSequenceHomerun::GetScore() {
    return mScore;
}

void RPBsbSequenceHomerun::Finish() {
    RPSportsPlayerMgr* mgr = RPSportsPlayerMgr::GetInstance();
    RPSportsScore score;
    score.SetScore(0, mHomeruns);
    score.SetScore(1, mDistance);
    mgr->UpdateTrainingScore(score, -1);
}

void RPBsbSequenceHomerun::Begin() {
    fn_801C48F4(this, &mSetup);
}

void RPBsbSequenceHomerun::BeginSetup(State*) {}

void RPBsbSequenceHomerun::UpdateSetup(State*) {
    fn_80271ADC(this);
    mpCommon->Reset();
    fn_801BFD48(mpCommon, 0x3FFE, 0);
    mpLayout->Reset();
    fn_801BFD48(mpLayout, 0x3FFE, 0);
    fn_802717CC(this, mpPitcher);
    fn_8027169C(this, mpBatter);
    fn_8025F390(mpBatter->bat, 1);
    RPBsbField* field = mpArgs->field;
    fn_80257568(field, mpBatter);
    fn_802574C0(field, mpPitcher);
    mPitches = 0;
    mHomeruns = 0;
    mScore = 0.0f;
    mUnk234 = 0.0f;
    mLongest = 0;
    mDistance = 0;
    mMode = 1;
    fn_801C48F4(this, mStartState);
}

void RPBsbSequenceHomerun::BeginPlay(void*) {
    mPitches = 0;
    mHomeruns = 0;
    mScore = 0.0f;
    mUnk234 = 0.0f;
    mLongest = 0;
    mDistance = 0;
    int limit;
    if (mMode == 0) {
        limit = sShortGame;
    } else {
        limit = sFullGame;
    }
    mpHud->Show(limit);
    mpBatter->enabled = true;
    mpBall->Reset();
}

void RPBsbSequenceHomerun::UpdatePlay(void*) {
    fn_80271564(this, mStep);
    mpPitcher->Update(mStep);
    fn_801C48F4(this, &mPitch);
}

void RPBsbSequenceHomerun::BeginPitch(State*) {
    RPBsbTrainingPitch* pitch;
    RPBsbTrainingBall* ball = mpBall;
    pitch = mpPitch;
    ball->Reset();
    pitch->ball = ball;
    if (mMode == 0) {
        fn_8026C834(pitch, mpBatter->GetHand(), 0);
    } else {
        int level = 0;
        if (mHomeruns >= 1 && mHomeruns <= 5) {
            level = 1;
        } else if (mHomeruns > 5) {
            level = mHomeruns - 4;
        }
        if (level > 5) {
            level = 5;
        }
        fn_8026C834(pitch, mpBatter->GetHand(), level);
    }
    fn_8026884C(mpView);
    fn_802718EC(this, ball);
}

void RPBsbSequenceHomerun::UpdatePitch(State*) {
    UpdateActors(mStep);
    if (mpPitcher->HasReleased()) {
        fn_801C48F4(this, &mBatting);
    }
}

void RPBsbSequenceHomerun::BeginBatting(State*) {
    ++mPitches;
    mpHud->VF_80274A58(mMode == 0 ? sShortGame - mPitches : sFullGame - mPitches);
    if (fn_80271C58(this)) {
        fn_80270A70(mpReplay, mpBatter, mpBall, mpPitch);
    }
}

void RPBsbSequenceHomerun::UpdateBatting(State*) {
    RPBsbTrainingBallData* data;
    u32 flags;
    RPBsbTrainingBall* ball = mpBall;
    data = ball->data;
    fn_80254AD0(data);
    flags = mpView->flags;
    UpdateActors(mStep);
    if (data->hit) {
        fn_801C48F4(this, &mFlight);
    } else if (flags & 0x10000) {
        fn_80253DBC(ball, 0);
        fn_80253470(ball);
        fn_80270F58(this, 134);
        fn_80270F58(this, 65);
        mTimer = 80.0f;
        fn_801C48F4(this, &mOutcome);
    }
    fn_80271994(this, mpSpeed, ball, 0);
}

void RPBsbSequenceHomerun::BeginFlight(State*) {
    RPBsbField* field = mpArgs->field;
    RPBsbTrainingBall* ball = mpBall;
    mTimer = 0.0f;
    field->mRate = 0.75f;
    mpCamera->ball = ball;
    fn_80278AF4(mpCamera, 5);
}

void RPBsbSequenceHomerun::UpdateFlight(State*) {
    u32 flags;
    RPBsbTrainingBall* ball = mpBall;
    nw4r::math::VEC3 pos = fn_80254AD0(ball->data);
    flags = mpView->flags;
    UpdateActors(mStep);
    mTimer += mStep;
    if (flags & 0x3C04) {
        fn_801C48F4(this, &mOutcome);
    } else if (fn_80270F40(this, &pos) || mTimer > 900.0f) {
        mTimer = 0.0f;
        fn_801C48F4(this, &mOutcome);
    }
    fn_8027192C(this, mpFeet, ball);
}

void RPBsbSequenceHomerun::BeginOutcome(State*) {
    u32 flags;
    RPBsbTrainingBallData* data = mpBall->data;
    RPBsbField* field = mpArgs->field;
    nw4r::math::VEC3 pos = fn_80254AD0(data);
    flags = mpView->flags;
    if (flags & 0x404) {
        mTimer = data->landed ? 80.0f : 160.0f;
        mpFeet->BeginFade();
    } else if (flags & 0x1800) {
        if (flags & 0x1000) {
            mpHud->VF_80274A24(1, mMode == 0 ? sShortGame - mPitches : sFullGame - mPitches);
            mpText->Show(12, false);
            fn_802710CC(this, 1);
            fn_80271170(this, 51);
        } else if (flags & 0x800) {
            mpHud->VF_80274A24(0, mMode == 0 ? sShortGame - mPitches : sFullGame - mPitches);
            mpText->Show(11, false);
            fn_802710CC(this, 0);
            fn_80271170(this, 51);
        }
        field->mRate = 1.0f;
        mpCamera->celebrate = true;
        ++mHomeruns;
        RecordDistance(fn_802685A4(mpView), true);
        mTimer = 80.0f;
    } else if (flags & 0x2000) {
        RecordDistance(pos, false);
        mTimer = 120.0f;
    }
    if (!(flags & 0x800) && !(flags & 0x1000) && !(flags & 0x10000)) {
        fn_80270F58(this, 134);
        fn_80270F58(this, 65);
    }
}

void RPBsbSequenceHomerun::UpdateOutcome(State*) {
    UpdateActors(mStep);
    mTimer -= mStep;
    if (mTimer < 0.0f) {
        mTimer = 0.0f;
        if (!mpText->IsShowing()) {
            fn_801C48F4(this, &mWait);
        }
    }
}

void RPBsbSequenceHomerun::BeginWait(State*) {
    RPBsbField* field = mpArgs->field;
    mTimer = sWait;
    fn_80278AF4(mpCamera, 3);
    mpFeet->BeginFade();
    field->mRate = 0.4f;
}

void RPBsbSequenceHomerun::UpdateWait(State*) {
    UpdateActors(mStep);
    mTimer -= mStep;
    if (mTimer < 0.0f) {
        mTimer = 0.0f;
        int limit;
        int pitches = mPitches;
        limit = sFullGame;
        if (mMode == 0) {
            limit = sShortGame;
        }
        if (pitches >= limit) {
            fn_801C48F4(this, mResultState);
        } else {
            fn_801C48F4(this, &mPitch);
        }
    }
}

void RPBsbSequenceHomerun::BeginResult(void*) {
    mStage = 0;
    mTimer = 0.0f;
    mpHud->BeginFade();
}

void RPBsbSequenceHomerun::UpdateResult(void*) {
    f32 step = mStep;
    UpdateActors(step);
    mTimer += step;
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

void RPBsbSequenceHomerun::RecordDistance(const nw4r::math::VEC3& position,
                                           bool homerun) {
    EGG::Vector3f start = fn_8025749C(mpArgs->field);
    nw4r::math::VEC3 delta = fn_801BF1CC(&position, &start);
    delta.y = 0.0f;
    f32 distance = PSVECMag(delta);
    int meters = distance * fn_80271900(this);
    if (meters > mLongest) {
        mLongest = meters;
    }
    int converted = RPSportsScore::ConvertMeters(meters);
    if (homerun) {
        mDistance += converted;
    }
    mpFeet->SetDistance(converted);
    f32 maxDistance = sMaxDistance;
    f32 ratio = distance * fn_80271900(this) / maxDistance;
    if (ratio > 1.0f) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    f32 points = 100.0f * (ratio * ratio);
    mScore += points;
    f32 score = mScore;
    if (score > 1000.0f) {
        score = 1000.0f;
    } else if (score < 0.0f) {
        score = 0.0f;
    }
    mScore = score;
}
