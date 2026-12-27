#include <Pack/RPSports/RPBsbScene/RPBsbSequenceUchiwake.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGameText2D.h>
#include <Pack/RPSports/RPBsbScene/RPBsbPitcher.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRemote.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsScore.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTrainingBall.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTraining.h>

#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit2D.h>
#include <Pack/RPSports/RPBsbScene/RPBsbResult2D.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPUtility/RPUtlLayoutSimpleBase.h>

class RPBsbLytResult : public RPUtlLayoutSimpleBase {
public:
    RPBsbLytResult();
    virtual void LoadResource(EGG::Archive*);
    u8 unk8[0x24 - 8];
};

// Provisional base interface supplied by the utility object.
class RPUtlModelSimpleBase {
public:
    RPUtlModelSimpleBase();
    virtual ~RPUtlModelSimpleBase();
    RPGrpModel* model;
};

extern "C" void fn_801BEB18(nw4r::math::MTX34*);

class RPBsbTargetModel : public RPUtlModelSimpleBase {
public:
    RPBsbTargetModel() : visible(false) { fn_801BEB18(&matrix); }
    virtual ~RPBsbTargetModel();
    virtual void Load(const char*, const char*, const char*);
    virtual void LoadTexture(const char*, const char*, const char*);
    virtual void LoadShape(const char*, const char*, const char*);
    virtual void Reset();
    virtual void Update();
    virtual void Draw();
    void SetPriority(u8 priority) {
        RPGrpModel* obj = model;
        obj->SetPriorityOpa(priority);
        obj->SetPriorityXlu(priority);
    }
    nw4r::math::MTX34 matrix;
    bool visible;
};

extern "C" {
void fn_8025307C(RPBsbTrainingBall*);
bool fn_802571A0(RPBsbField*, const nw4r::math::VEC3*);
void fn_8026C4DC(RPBsbTrainingPitch*);
void fn_801BEB00(nw4r::math::MTX34*, f32, f32, f32);
extern void* lbl_804BF698;
EGG::Archive* fn_801C15C4(void*, int);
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


static int sPitches = 10;
static f32 sTargetDelay = 120.0f;
static f32 sPitchDelay = 100.0f;
static f32 sFlightDuration = 120.0f;
static f32 sWait = 120.0f;
static f32 sResultDelay = 60.0f;
static f32 sResultDuration = 120.0f;
static f32 sMissTime;
RPBsbSequenceUchiwake::State::~State() {}

void RPBsbSequenceUchiwake::State::Enter() {
    (mpOwner->*mEnter)(this);
}

void RPBsbSequenceUchiwake::State::Update() {
    (mpOwner->*mUpdate)(this);
}

RPBsbSequenceUchiwake::RPBsbSequenceUchiwake()
    : mpHud(NULL), mpResult(NULL), mpLayout(NULL), mpResultLayout(NULL),
      mPitches(0), mTarget(-1), mHit(0), mScore(0), mError(0), mUnk278(0.0f) {
    for (int i = 0; i < 5; ++i) {
        mpModels[i] = NULL;
    }
    mSetup.Set(this, &RPBsbSequenceUchiwake::BeginSetup, &RPBsbSequenceUchiwake::UpdateSetup);
    mPitch.Set(this, &RPBsbSequenceUchiwake::BeginPitch, &RPBsbSequenceUchiwake::UpdatePitch);
    mBatting.Set(this, &RPBsbSequenceUchiwake::BeginBatting, &RPBsbSequenceUchiwake::UpdateBatting);
    mFlight.Set(this, &RPBsbSequenceUchiwake::BeginFlight, &RPBsbSequenceUchiwake::UpdateFlight);
    mOutcome.Set(this, &RPBsbSequenceUchiwake::BeginOutcome, &RPBsbSequenceUchiwake::UpdateOutcome);
    mWait.Set(this, &RPBsbSequenceUchiwake::BeginWait, &RPBsbSequenceUchiwake::UpdateWait);
}

RPBsbSequenceUchiwake::~RPBsbSequenceUchiwake() {}

void RPBsbSequenceUchiwake::Create(RPBsbSequenceArgs* args) {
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
    }
    fn_80271B7C(this);
    mpBall = new RPBsbTrainingBall();
    mpBall->Create();
    RPBsbTrainingBall* ball = mpBall;
    ball->scale.x = 1.0f;
    ball->scale.y = 1.0f;
    ball->scale.z = 1.0f;

    mpLayout = new RPBsbLytAreaHit();
    mpLayout->VF_0xC();
    mpHud = new RPBsbAreaHit2D();
    mpHud->VF_0xC();
    mpHud->SetLayout(mpLayout);
    mpResultLayout = new RPBsbLytResult();
    mpResult = new RPBsbResult2D();
    mpResult->VF_0xC();
    mpResult->SetLayout(mpResultLayout);
    for (int i = 0; i < 5; ++i) {
        mpModels[i] = new RPBsbTargetModel();
    }
}
static const char* sFile0 = "model/G3D/bbl_Arrow_A.brres";
static const char* sFile1 = "model/G3D/bbl_Arrow_B.brres";
static const char* sFile2 = "model/G3D/bbl_RangeBoard_A.brres";
static const char* sFile3 = "model/G3D/bbl_RangeBoard_B.brres";
static const char* sFile4 = "model/G3D/bbl_RangeBoard_C.brres";
static const char* sModel0 = "bbl_Arrow_A";
static const char* sModel1 = "bbl_Arrow_B";
static const char* sModel2 = "bbl_RangeBoard_A";
static const char* sModel3 = "bbl_RangeBoard_B";
static const char* sModel4 = "bbl_RangeBoard_C";
void RPBsbSequenceUchiwake::Load() {
    fn_802729E4(this);
    mpResult->VF_0x10();
    mpHud->VF_0x10();
    mpBall->Load();
    for (int i = 0; i < BatterCount; ++i) {
        mpBatters[i].Load();
    }
    mpPitcher->Load();
    mpResultLayout->LoadResource(fn_801C15C4(lbl_804BF698, 1));
    mpLayout->VF_0x10();
    mpModels[0]->Load(sFile0, sModel0, "矢印");
    mpModels[1]->LoadTexture(sFile1, sModel1, "棒");
    mpModels[2]->LoadShape(sFile2, sModel2, "エリアＡ");
    mpModels[3]->LoadShape(sFile3, sModel3, "エリアＢ");
    mpModels[4]->LoadShape(sFile4, sModel4, "エリアＣ");
}

void RPBsbSequenceUchiwake::Reset() {
    fn_80272908(this);
    mpBall->Reset();
    s32 player = RPSportsPlayerMgr::GetInstance()->GetCurrentPlayer();
    fn_80271A50(this, player);
    mpRemote->SetChannel(RPSportsPlayerMgr::GetInstance()->GetChannel(player));
    mpPitcher->Reset();
    mpHud->Reset();
    mpResult->Reset();
    mpLayout->Reset();
    mpResultLayout->Reset();
    mTarget = -1;
    mHit = 0;
    mMiss = false;
    mTracking = false;
    mpModels[0]->visible = false;
    mpModels[1]->visible = false;
    fn_801BEB18(&mTransform);
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
    mpModels[4]->SetPriority(6);
    mpModels[3]->SetPriority(7);
    mpModels[2]->SetPriority(8);
    mpModels[1]->SetPriority(9);
    mpModels[0]->SetPriority(10);
    for (int i = 0; i < 5; ++i) {
        mpModels[i]->Reset();
    }
}

int RPBsbSequenceUchiwake::Update(f32 step) {
    mStep = step;
    Tick();
    for (int i = 0; i < 5; ++i) {
        mpModels[i]->Update();
    }
    fn_802718C8(this, step);
    return fn_801C4900(this, mDoneState);
}

void RPBsbSequenceUchiwake::UpdateScene() {
    fn_802728FC(this);
    mpPitcher->Draw();
    mpBatter->Draw();
    fn_80268750(mpView);
    mpBall->Draw();
    for (int i = 0; i < 5; ++i) {
        mpModels[i]->Draw();
    }
}

void RPBsbSequenceUchiwake::Stop() {
    fn_80272884(this);
    mpHud->Stop();
    mpResult->Stop();
    mpLayout->Stop();
}

void RPBsbSequenceUchiwake::DrawOpaque() { mpPitcher->VF_8025889C(); }
void RPBsbSequenceUchiwake::DrawTranslucent() {}
void RPBsbSequenceUchiwake::DrawShadow() { fn_8025307C(mpBall); }
void RPBsbSequenceUchiwake::DrawExtra() {}

int RPBsbSequenceUchiwake::GetScore() {
    return static_cast<u16>(mScore * 10);
}

void RPBsbSequenceUchiwake::Finish() {
    RPSportsPlayerMgr* mgr = RPSportsPlayerMgr::GetInstance();
    RPSportsScore score;
    score.SetScore(0, mScore);
    mgr->UpdateTrainingScore(score, -1);
}

void RPBsbSequenceUchiwake::Begin() {
    fn_801C48F4(this, &mSetup);
}

void RPBsbSequenceUchiwake::BeginSetup(State*) {}

void RPBsbSequenceUchiwake::SetupTraining() {
    fn_80271ADC(this);
    mpLayout->Reset();
    fn_801BFD48(mpLayout, 0x3FFE, 0);
    fn_802717CC(this, mpPitcher);
    fn_8027169C(this, mpBatter);
    fn_80253DBC(mpBall, 0);
    fn_8025F390(mpBatter->bat, 1);
    RPBsbField* field = mpArgs->field;
    fn_80257568(field, mpBatter);
    fn_802574C0(field, mpPitcher);
    mPitches = 0;
    mScore = 0;
    mError = 0;
    mUnk278 = 0.0f;
    mPosition.x = mPosition.y = mPosition.z = 0.0f;
}

void RPBsbSequenceUchiwake::UpdateSetup(State*) {
    SetupTraining();
    fn_801C48F4(this, mStartState);
}

void RPBsbSequenceUchiwake::BeginPlay(void*) {
    mpHud->Show();
    mpBall->Reset();
}

void RPBsbSequenceUchiwake::UpdatePlay(void*) {
    fn_80271564(this, mStep);
    mpPitcher->Update(mStep);
    fn_801C48F4(this, &mPitch);
}

void RPBsbSequenceUchiwake::BeginPitch(State*) {
    mStage = 0;
    mTimer = 0.0f;
    mTracking = false;
    mpModels[0]->visible = false;
    mpModels[1]->visible = false;
}

void RPBsbSequenceUchiwake::UpdatePitch(State*) {
    int hand = RPSportsPlayerMgr::GetInstance()->GetPlayer(-1)->GetHandSecondary();
    f32 step = mStep;
    fn_80271564(this, step);
    mpPitcher->Update(step);
    mTimer += step;
    switch (mStage) {
    case 0: {
        int target;
        if (mPitches < 4) {
            target = 1;
        } else if (mPitches < 7) {
            target = 0;
            if (hand != 0) {
                target = 2;
            }
        } else {
            target = 2;
            if (hand != 0) {
                target = 0;
            }
        }
        if (mTarget == target) {
            fn_801C48F4(this, &mBatting);
        } else {
            mTarget = target;
            SetTarget(target);
            fn_80278AF4(mpCamera, 7);
            fn_80270F58(this, 0x27);
            mTimer = 0.0f;
            ++mStage;
        }
        break;
    }
    case 1:
        if (mTimer > sTargetDelay) {
            fn_80278AF4(mpCamera, 8);
            mTimer = 0.0f;
            ++mStage;
        }
        break;
    case 2:
        if (mTimer > sPitchDelay) {
            fn_801C48F4(this, &mBatting);
        }
        break;
    }
}

void RPBsbSequenceUchiwake::BeginBatting(State*) {
    RPBsbTrainingBall* ball = mpBall;
    ball->Reset();
    RPBsbTrainingPitch* pitch = mpPitch;
    pitch->ball = ball;
    fn_8026C4DC(pitch);
    fn_8026884C(mpView);
    fn_802718EC(this, ball);
}

void RPBsbSequenceUchiwake::UpdateBatting(State*) {
    UpdateActors(mStep);
    if (mpPitcher->HasReleased()) {
        fn_801C48F4(this, &mFlight);
    }
}

void RPBsbSequenceUchiwake::BeginFlight(State*) {
    ++mPitches;
    mpHud->HideBall(sPitches - mPitches);
    mMiss = false;
}

void RPBsbSequenceUchiwake::UpdateFlight(State*) {
    RPBsbTrainingBallData* data;
    RPBsbTrainingBall* ball = mpBall;
    data = ball->data;
    nw4r::math::VEC3 pos = fn_80254AD0(data);
    RPBsbField* field = mpArgs->field;
    UpdateActors(mStep);
    if (data->hit) {
        if (mpBatter->hit) {
            mMiss = false;
        } else {
            mMiss = true;
        }
        fn_801C48F4(this, &mOutcome);
    } else if (fn_802571A0(field, &pos)) {
        fn_80253DBC(ball, 0);
        fn_80253470(ball);
        mTimer = sMissTime;
        fn_801C48F4(this, &mWait);
    }
}

void RPBsbSequenceUchiwake::BeginOutcome(State*) {
    mStage = 0;
    mTimer = 0.0f;
    if (!mMiss) {
        mTracking = true;
        mpModels[0]->visible = true;
        mpModels[1]->visible = true;
    }
}

void RPBsbSequenceUchiwake::UpdateOutcome(State*) {
    RPBsbTrainingBallData* data = mpBall->data;
    RPBsbTrainingBall::Collision* collision = mpBall->collision;
    UpdateActors(mStep);
    mTimer += mStep;
    switch (mStage) {
    case 0: {
        nw4r::math::VEC3 pos = fn_80254AD0(data);
        mPosition.x = pos.x;
        mPosition.y = pos.y;
        mPosition.z = pos.z;
        if (data->contact) {
            switch (collision->type) {
            case 1:
            case 2:
            case 3:
            case 6:
            case 7:
                break;
            case 4:
                ++mStage;
                break;
            case 5:
            default:
                ++mStage;
                break;
            }
        }
        break;
    }
    case 1:
        break;
    }
    if (mTimer > sFlightDuration) {
        fn_801C48F4(this, &mWait);
    }
    UpdateMarker(fn_80254AD0(data), mPosition);
}

void RPBsbSequenceUchiwake::BeginWait(State*) {
    if (mMiss) {
        mHit = 0;
    } else {
        ScoreHit(mPosition, mTarget);
    }
    mpHud->PlayHit(sPitches - mPitches, static_cast<RPBsbLytAreaHit::HitScore>(mHit));
    switch (mHit) {
    case 3:
        fn_80270F58(this, 0x2C);
        fn_80270F58(this, 0x3D);
        fn_80271170(this, 0x62);
        break;
    case 2:
        fn_80270F58(this, 0x2D);
        fn_80270F58(this, 0x3C);
        fn_80271170(this, 0x61);
        break;
    case 1:
        fn_80270F58(this, 0x2E);
        fn_80270F58(this, 0x3B);
        fn_80271170(this, 0x60);
        break;
    case 0:
        fn_80270F58(this, 0x2B);
        fn_80270F58(this, 0x3E);
        break;
    }
    mStage = 0;
}

void RPBsbSequenceUchiwake::UpdateWait(State*) {
    RPBsbTrainingBallData* data = mpBall->data;
    UpdateActors(mStep);
    mTimer += mStep;
    switch (mStage) {
    case 0:
        if (!mpText->IsShowing()) {
            mTimer = 0.0f;
            ++mStage;
        }
        break;
    case 1:
        if (mTimer > sWait) {
            if (sPitches - mPitches == 0) {
                fn_801C48F4(this, mResultState);
            } else {
                fn_801C48F4(this, &mPitch);
            }
        }
        break;
    }
    UpdateMarker(fn_80254AD0(data), mPosition);
}

void RPBsbSequenceUchiwake::BeginResult(void*) {
    mStage = 0;
    mTimer = 0.0f;
    mpHud->BeginFade();
    mTracking = false;
    mpModels[0]->visible = false;
    mpModels[1]->visible = false;
}

void RPBsbSequenceUchiwake::UpdateResult(void*) {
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

extern "C" {
int fn_801C1838(RPUtlModelSimpleBase*, const char*, const char*, int, int, int);
void fn_801C1794(RPUtlModelSimpleBase*, const nw4r::math::VEC3*, const nw4r::math::MTX34*);
void fn_801C1784(RPUtlModelSimpleBase*);
void fn_801C178C(RPUtlModelSimpleBase*);
void fn_801C177C(RPUtlModelSimpleBase*);
}

RPBsbTargetModel::~RPBsbTargetModel() {}

void RPBsbTargetModel::Load(const char* file, const char* name, const char*) {
    fn_801C1838(this, file, name, 0, 0, 0);
}

void RPBsbTargetModel::LoadShape(const char* file, const char* name, const char*) {
    int handle = fn_801C1838(this, file, name, 0, 1, 0x7000);
    RPGrpModelAnm* anm = model->GetModelAnm();
    anm->CreateBuffer(RPGrpModelAnm::Anm_Shp, 1);
    anm->RegistFromResFile(RPGrpModelAnm::Anm_Shp, 0, handle, name, 0);
    anm->Start(RPGrpModelAnm::Anm_Shp, 0, 0.0f);
    anm->SetUpdateRate(RPGrpModelAnm::Anm_Shp, 0, 0.0f);
}

void RPBsbTargetModel::LoadTexture(const char* file, const char* name, const char*) {
    int handle = fn_801C1838(this, file, name, 0, 0, 0);
    RPGrpModelAnm* anm = model->GetModelAnm();
    anm->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 1);
    anm->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt, 0, handle, name, 0);
    anm->Start(RPGrpModelAnm::Anm_TexSrt, 0, 0.0f);
    anm->SetUpdateRate(RPGrpModelAnm::Anm_TexSrt, 0, 1.0f);
}

void RPBsbTargetModel::Reset() {
    visible = false;
    fn_801BEB18(&matrix);
}

void RPBsbTargetModel::Update() {
    static const EGG::Vector3f scale(1.0f, 1.0f, 1.0f);
    fn_801C1794(this, &scale, &matrix);
    fn_801C1784(this);
}

void RPBsbTargetModel::Draw() {
    fn_801C178C(this);
    if (visible) {
        fn_801C177C(this);
    }
}

using nw4r::math::VEC3;
using nw4r::math::MTX34;

extern "C" {
VEC3 fn_801BF1CC(const VEC3*, const VEC3*);
VEC3 fn_801BF3E8(const VEC3*, const VEC3*);
VEC3 fn_801BF32C(const VEC3*, f32);
}

static f32 sInnerWidth = 10.0f;
static f32 sMiddleWidth = 40.0f;
static f32 sOuterWidth = 80.0f;
static f32 sInnerAngle = 10.0f;
static f32 sMiddleAngle = 36.0f;
static f32 sOuterAngle = 78.0f;
static f32 sTargetAngle = 30.0f;

static inline void SetMatrix(RPBsbTargetModel* target, const MTX34& m) {
    target->matrix._00 = m._00;
    target->matrix._01 = m._01;
    target->matrix._02 = m._02;
    target->matrix._03 = m._03;
    target->matrix._10 = m._10;
    target->matrix._11 = m._11;
    target->matrix._12 = m._12;
    target->matrix._13 = m._13;
    target->matrix._20 = m._20;
    target->matrix._21 = m._21;
    target->matrix._22 = m._22;
    target->matrix._23 = m._23;
}

static inline void SetWidth(RPBsbTargetModel* target, f32 width) {
    if (width > 90.0f) {
        width = 90.0f;
    } else if (width < 0.0f) {
        width = 0.0f;
    }
    target->model->GetModelAnm()->SetFrame(RPGrpModelAnm::Anm_Shp, 0,
                                         100.0f * (width / 90.0f));
}

void RPBsbSequenceUchiwake::SetTarget(int target) {
    f32 angles[3] = {0.0f, 0.0f, 0.0f};
    angles[0] = -sTargetAngle;
    angles[2] = sTargetAngle;
    f32 angle = 0.017453292f * angles[target];
    MTX34 matrix;
    fn_801BEB18(&matrix);
    fn_801BEB00(&matrix, 0.0f, -angle, 0.0f);
    mpModels[2]->visible = true;
    SetMatrix(mpModels[2], matrix);
    mpModels[3]->visible = true;
    SetMatrix(mpModels[3], matrix);
    mpModels[4]->visible = true;
    SetMatrix(mpModels[4], matrix);
    SetWidth(mpModels[2], sInnerWidth);
    SetWidth(mpModels[3], sMiddleWidth);
    SetWidth(mpModels[4], sOuterWidth);
}

static inline f32 TargetAngle(int target) {
    f32 angles[3] = {0.0f, 45.0f, 0.0f};
    angles[0] = 45.0f - sTargetAngle;
    angles[2] = 45.0f + sTargetAngle;
    return angles[target];
}

void RPBsbSequenceUchiwake::ScoreHit(const VEC3& position, int target) {
    RPBsbTrainingBallData* data = mpBall->data;
    f32 angle = TargetAngle(target);
    EGG::Vector3f start = fn_8025749C(mpArgs->field);
    VEC3 delta = fn_801BF1CC(&position, &start);
    delta.y = 0.0f;
    bool zero = delta.LenSq() <= 1.1920929e-7f;
    if (zero) {
        delta.x = 1.0f;
        delta.y = 0.0f;
        delta.z = 1.0f;
    }
    PSVECNormalize(delta, delta);
    f32 dx = delta.x;
    f32 dz = delta.z;
    f32 direction = 1.40625f * nw4r::math::Atan2FIdx(dz, dx);
    f32 points = 0.0f;
    f32 error = __fabsf(direction - angle);
    if (data->inPlay) {
        if (error < 0.5f * sInnerAngle) {
            mHit = 3;
            points = 10.0f;
        } else if (error < 0.5f * sMiddleAngle) {
            mHit = 2;
            points = 6.0f;
        } else if (error < 0.5f * sOuterAngle) {
            mHit = 1;
            points = 3.0f;
        } else {
            mHit = 0;
            points = 1.0f;
        }
    } else {
        mHit = 0;
    }
    mScore += static_cast<int>(points);
    mError += static_cast<int>(error);
}

void RPBsbSequenceUchiwake::UpdateMarker(const VEC3& ball, const VEC3& position) {
    const f32 height = 0.1f;
    MTX34 tip;
    MTX34 shaft;
    EGG::Vector3f start = fn_8025749C(mpArgs->field);
    start.y = height;
    VEC3 current(ball.x, 0.0f, ball.z);
    VEC3 landing(position.x, 0.0f, position.z);
    VEC3 selected = fn_801BF3E8(&current, &landing);
    VEC3 delta = fn_801BF1CC(&selected, &start);
    delta.y = 0.0f;
    f32 length = PSVECMag(delta);
    bool zero = delta.LenSq() <= 1.1920929e-7f;
    if (zero) {
        delta.x = 0.0f;
        delta.y = 0.0f;
        delta.z = 1.0f;
    } else {
        PSVECNormalize(delta, delta);
    }
    VEC3 up(0.0f, 1.0f, 0.0f);
    VEC3 side;
    PSVECCrossProduct(up, delta, side);
    f32 scale = length / 1000.0f;
    shaft._00 = side.x;
    shaft._10 = side.y;
    shaft._20 = side.z;
    shaft._01 = up.x;
    shaft._11 = up.y;
    shaft._21 = up.z;
    VEC3 scaled = fn_801BF32C(&delta, scale);
    shaft._02 = scaled.x;
    shaft._12 = scaled.y;
    shaft._22 = scaled.z;
    shaft._03 = start.x;
    shaft._13 = start.y;
    shaft._23 = start.z;
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = scale;
    SetMatrix(mpModels[1], shaft);
    tip._00 = shaft._00;
    tip._01 = shaft._01;
    tip._10 = shaft._10;
    tip._11 = shaft._11;
    tip._20 = shaft._20;
    tip._21 = shaft._21;
    tip._02 = delta.x;
    tip._12 = delta.y;
    tip._22 = delta.z;
    current.y = height;
    tip._03 = current.x;
    tip._13 = current.y;
    tip._23 = current.z;
    SetMatrix(mpModels[0], tip);
}
