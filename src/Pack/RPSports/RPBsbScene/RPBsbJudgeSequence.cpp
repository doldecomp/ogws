#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbJudgeSequence.h>
#include <Pack/RPSports/RPBsbScene/RPBsbFielderManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGameText2D.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTrainingBall.h>
#include <Pack/RPSports/RPBsbScene/RPBsbVsScore2D.h>

class RPBsbSpeed2D;

struct JudgeCamera {
    u8 unk0[0x204];
    int mode;
};

struct JudgeView {
    u8 unk0[0x188];
    u32 flags;
};

struct JudgeBatter {
    u8 unk0[0xF4];
    bool flagF4;
    u8 unkF5[0x124 - 0xF5];
    bool flag124;
};

struct JudgeRunnerState {
    u8 unk0[0x10];
    bool advancing;
};

struct JudgeTeam {
    virtual ~JudgeTeam();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    u8 unk4[0x10];
    RPBsbTrainingBall* ball;
    u32 unk18;
    int speed;
    u8 unk20[0x1C];
    bool ready;
    bool flag3D;
};

struct JudgeField {
    u8 unk0[0x58];
    f32 rate;
};

struct JudgePitcher {
    u8 unk0[0x485];
    bool ready;
};

struct JudgeArgs {
    JudgeField* field;
    u8 unk4[0x1C];
    struct Player {
        u8 unk0[2];
        bool enabled;
        u8 unk3[5];
    } players[2];
};

// Partial view of the versus sequence during play resolution.
struct RPBsbJudgeContext {
    u8 unk0[0xEC];
    void* replay;
    u8 unkF0[0x10];
    JudgeArgs* args;
    RPBsbGameText2D* text;
    JudgeCamera* camera;
    JudgeCamera* secondCamera;
    u8 unk110[8];
    JudgeView* view;
    JudgePitcher* pitcher;
    JudgeBatter* batter;
    u32 unk124;
    RPBsbTrainingBall* ball;
    JudgeTeam* teams[2];
    u8 unk134[0x224 - 0x134];
    int side;
    u8 unk228[0x27C - 0x228];
    RPBsbSpeed2D* speed;
    RPBsbVsScore2D* score;
    u8 unk284[0x2B0 - 0x284];
    RPBsbFielderManager* fielders;
    JudgeRunnerState* runners;
    u32 unk2B8;
    void* gate;
};

class RPBsbJudgeTask : public RPUtlObjBase {
public:
    RPBsbJudgeTask(int index)
        : mState(0), mIndex(index), mTimer(0.0f), mpContext(NULL),
          mpFielders(NULL), mpField(NULL), mUnknown30(0) {}
    virtual ~RPBsbJudgeTask();
    virtual int Update();

    int mState;
    int mIndex;
    f32 mTimer;
    u32 mUnknown20;
    RPBsbJudgeContext* mpContext;
    RPBsbFielderManager* mpFielders;
    JudgeField* mpField;
    u32 mUnknown30;
};

extern "C" {
void fn_801C48F4(RPBsbStateMachine*, void*);
int fn_801C4900(RPBsbStateMachine*, void*);
void fn_801C4914(RPBsbStateMachine*);
void fn_801BFD20(RPUtlObjBase*);
int fn_8024E9C8(void*);
void fn_8024E9DC(void*, int);
void fn_80253DBC(RPBsbTrainingBall*, int);
int fn_80271EE8(RPBsbJudgeContext*);
void fn_80270F58(RPBsbJudgeContext*, int);
void fn_8026884C(JudgeView*);
void fn_80278AF4(JudgeCamera*, int);
void fn_8024F460(RPBsbJudgeContext*);
extern f32 lbl_804BE590;
extern f32 lbl_804BE570;
}

RPBsbJudgeTask::~RPBsbJudgeTask() {}

void RPBsbJudgeSequence::UpdateDone(State*) {}
void RPBsbJudgeSequence::BeginDone(State*) {}

void RPBsbJudgeSequence::UpdateFinish(State*) {
    RPBsbTrainingBall* ball = mpContext->ball;
    if (fn_8024E9C8(mpContext->gate)) {
        fn_801C48F4(this, &mCleanup);
        fn_80253DBC(ball, 0);
    }
}

void RPBsbJudgeSequence::BeginFinish(State*) {
    mStage = 0;
    mTimer = 0.0f;
    fn_8024E9DC(mpContext->gate, 1);
}

void RPBsbJudgeSequence::UpdateCleanup(State*) {
    RPBsbGameText2D* text;
    JudgeCamera* camera;
    JudgeCamera* second;
    RPBsbFielderManager* fielders;
    RPBsbJudgeContext* ctx;
    JudgeField* field;

    ctx = mpContext;
    text = ctx->text;
    camera = ctx->camera;
    second = ctx->secondCamera;
    field = ctx->args->field;
    fielders = ctx->fielders;
    mTimer -= mStep;
    if (mTimer < 0.0f) {
        mTimer = 0.0f;
        if (!text->IsShowing()) {
            if (camera->mode == 6) {
                fielders->BeginFielding();
            }
            fn_80278AF4(camera, 3);
            fn_80278AF4(second, 3);
            fn_80271EE8(ctx);
            field->rate = 0.4f;
            fn_801C48F4(this, &mFielding);
        }
    }
}

void RPBsbJudgeSequence::BeginCleanup(State*) {
    RPBsbJudgeContext* ctx = mpContext;
    if (!fn_80271EE8(ctx) && ctx->side == 0) {
        mTimer = lbl_804BE590;
    }
    for (int i = 0; i < 5; ++i) {
        fn_801BFD20(mpTasks[i]);
    }
}

void RPBsbJudgeSequence::UpdateOutcome(State*) {
    JudgeField* field;
    u32 flags;
    RPBsbFielderManager* fielders;
    JudgeRunnerState* runners;
    RPBsbVsScore2D* score;
    RPBsbJudgeContext* ctx;

    ctx = mpContext;
    fielders = ctx->fielders;
    runners = ctx->runners;
    field = ctx->args->field;
    score = ctx->score;
    flags = ctx->view->flags;
    mDelay -= mStep;
    switch (mStage) {
    case 0:
        if (mDelay < 0.0f) {
            fielders->StopOthers(-1);
            fn_801C48F4(this, &mCleanup);
        }
        break;
    case 1:
        if (!runners->advancing) {
            if ((flags & 0x40000) || (flags & 0x80000)) {
                fn_8024F460(ctx);
                score->Hide();
                fn_801C48F4(this, &mDone);
            } else {
                ctx->batter->flagF4 = true;
                reinterpret_cast<RPBsbField*>(field)->SetBatterShadow(
                    reinterpret_cast<RPBsbTrainingBatter*>(ctx->batter));
                fn_801C48F4(this, &mCleanup);
            }
        }
        break;
    }
}

void RPBsbJudgeSequence::BeginOutcome(State*) {
    mStage = 0;
}

void RPBsbJudgeSequence::BeginScore(State*) {
    RPBsbJudgeContext* ctx = mpContext;
    fn_80271EE8(ctx);
    mTimer = lbl_804BE570;
    mStage = 0;
    fn_80270F58(ctx, 0x37);
}

void RPBsbJudgeSequence::BeginWait(State*) {
    mTimer = 60.0f;
}

extern "C" {
void fn_8025E2A8(JudgeBatter*, int);
nw4r::math::VEC3 fn_80254AD0(RPBsbTrainingBallData*);
void fn_80271994(RPBsbJudgeContext*, RPBsbSpeed2D*, RPBsbTrainingBall*, int);
int fn_80271C58(RPBsbJudgeContext*);
void fn_80270A64(void*);
void fn_80270A70(void*, JudgeBatter*, RPBsbTrainingBall*, JudgeTeam*);
void fn_8024ED94(RPBsbJudgeContext*);
void fn_8024ED8C(RPBsbJudgeContext*);
void fn_802718EC(RPBsbJudgeContext*, RPBsbTrainingBall*);
void fn_80260314(JudgePitcher*);
extern f32 lbl_804BE588;
extern f32 lbl_804BE584;
extern f32 lbl_804BE594;
}

void RPBsbJudgeSequence::BeginRunner(State*) {
    RPBsbGameText2D* text;
    JudgeBatter* batter;
    u32 flags;
    RPBsbJudgeContext* ctx;

    ctx = mpContext;
    text = ctx->text;
    batter = ctx->batter;
    flags = ctx->view->flags;
    if (flags & 8) {
        text->Show(0x10, false);
        fn_8025E2A8(batter, 0);
        mStage = 0;
        mTimer = 90.0f;
    } else {
        if ((flags & 0x2000) || (flags & 0x4000)) {
            mTimer = lbl_804BE588;
        } else {
            mTimer = lbl_804BE584;
        }
        mStage = 1;
    }
}

void RPBsbJudgeSequence::UpdateContact(State*) {
    JudgeTeam* other;
    RPBsbTrainingBall* ball;
    RPBsbTrainingBallData* data;
    u32 flags;
    RPBsbJudgeContext* ctx;

    ctx = mpContext;
    other = ctx->teams[ctx->side ^ 1];
    ball = ctx->ball;
    data = ball->data;
    fn_80254AD0(data);
    ctx->fielders->FindPosition(2);
    flags = ctx->view->flags;
    if (data->hit) {
        fn_801C48F4(this, &mPlay);
    } else if (flags & 0x10000) {
        fn_801C48F4(this, &mWait);
    }
    fn_80271994(ctx, ctx->speed, ball, other->speed);
}

void RPBsbJudgeSequence::BeginContact(State*) {
    RPBsbJudgeContext* ctx = mpContext;
    mTimer = 0.0f;
    if (fn_80271C58(ctx)) {
        if (ctx->args->players[ctx->side].enabled) {
            fn_80270A64(ctx->replay);
        } else {
            fn_80270A70(ctx->replay, ctx->batter, ctx->ball, ctx->teams[ctx->side ^ 1]);
        }
    }
}

void RPBsbJudgeSequence::UpdateTeams(State*) {
    RPBsbJudgeContext* ctx = mpContext;
    RPBsbTrainingBall* ball = ctx->ball;
    JudgeTeam* other = ctx->teams[ctx->side ^ 1];
    JudgeTeam* current = ctx->teams[ctx->side];
    mTimer += mStep;
    switch (mStage) {
    case 0:
        other->ball = ball;
        current->ball = ball;
        if (mTimer > lbl_804BE594 && ctx->args->players[ctx->side].enabled) {
            fn_8024ED94(ctx);
        }
        if (other->ready) {
            fn_802718EC(ctx, ball);
            ++mStage;
        }
        break;
    case 1:
        if (ctx->pitcher->ready) {
            fn_8024ED8C(ctx);
            if (other->flag3D) {
                fn_80260314(ctx->pitcher);
            }
            fn_801C48F4(this, &mContact);
        }
        break;
    }
}

void RPBsbJudgeSequence::BeginTeams(State*) {
    RPBsbJudgeContext* ctx = mpContext;
    JudgeTeam* other = ctx->teams[ctx->side ^ 1];
    JudgeTeam* current = ctx->teams[ctx->side];
    other->VF_0x20();
    current->VF_0x20();
    mStage = 0;
    mTimer = 0.0f;
}

void RPBsbJudgeSequence::UpdateFielding(State*) {
    RPBsbFielderManager* fielders;
    RPBsbJudgeContext* ctx;

    ctx = mpContext;
    fielders = ctx->fielders;
    mTimer -= mStep;
    if (fielders->AllReady() && mTimer < 0.0f) {
        ctx->batter->flag124 = false;
        fielders->ResetTransforms();
        fn_801C48F4(this, &mTeams);
    }
}

void RPBsbJudgeSequence::BeginFielding(State*) {
    RPBsbFielderManager* fielders;
    RPBsbJudgeContext* ctx;

    ctx = mpContext;
    fielders = ctx->fielders;
    ctx->ball->Reset();
    fielders->Reset();
    fn_8026884C(ctx->view);
    mTimer = 0.0f;
    if (!fn_80271EE8(ctx) && ctx->side == 0) {
        mTimer = lbl_804BE590;
    }
}

void RPBsbJudgeSequence::UpdateStart(State*) {
    if (fn_8024E9C8(mpContext->gate)) {
        fn_801C48F4(this, &mFielding);
    }
}

void RPBsbJudgeSequence::BeginStart(State*) {
    fn_8024E9DC(mpContext->gate, 0);
}

void RPBsbJudgeSequence::Begin() {
    fn_801C48F4(this, &mStart);
}

int RPBsbJudgeSequence::IsDone() {
    return fn_801C4900(this, &mDone);
}

void RPBsbJudgeSequence::Reset() {
    fn_801C4914(this);
}

void RPBsbJudgeSequence::Create(RPBsbJudgeContext* ctx) {
    mpContext = ctx;
    JudgeField* field = ctx->args->field;
    mpTasks[0] = new RPBsbJudgeTask(0);
    mpTasks[0]->mpField = field;
    mpTasks[0]->mpContext = ctx;
    mpTasks[1] = new RPBsbJudgeTask(1);
    mpTasks[1]->mpField = field;
    mpTasks[1]->mpContext = ctx;
    mpTasks[2] = new RPBsbJudgeTask(2);
    mpTasks[2]->mpField = field;
    mpTasks[2]->mpContext = ctx;
    mpTasks[3] = new RPBsbJudgeTask(3);
    mpTasks[3]->mpFielders = ctx->fielders;
    mpTasks[3]->mpContext = ctx;
    mpTasks[4] = new RPBsbJudgeTask(4);
    mpTasks[4]->mpFielders = ctx->fielders;
    mpTasks[4]->mpContext = ctx;
}

RPBsbJudgeSequence::~RPBsbJudgeSequence() {}

RPBsbJudgeSequence::RPBsbJudgeSequence()
    : mpContext(NULL), mStage(0), mTimer(0.0f), mDelay(0.0f), mStep(1.0f) {
    for (int i = 0; i < 5; ++i) {
        mpTasks[i] = NULL;
    }
    mStart.Set(this, &RPBsbJudgeSequence::BeginStart, &RPBsbJudgeSequence::UpdateStart);
    mFielding.Set(this, &RPBsbJudgeSequence::BeginFielding, &RPBsbJudgeSequence::UpdateFielding);
    mTeams.Set(this, &RPBsbJudgeSequence::BeginTeams, &RPBsbJudgeSequence::UpdateTeams);
    mContact.Set(this, &RPBsbJudgeSequence::BeginContact, &RPBsbJudgeSequence::UpdateContact);
    mPlay.Set(this, &RPBsbJudgeSequence::BeginPlay, &RPBsbJudgeSequence::UpdatePlay);
    mWait.Set(this, &RPBsbJudgeSequence::BeginWait, &RPBsbJudgeSequence::UpdateWait);
    mFlight.Set(this, &RPBsbJudgeSequence::BeginFlight, &RPBsbJudgeSequence::UpdateFlight);
    mRunner.Set(this, &RPBsbJudgeSequence::BeginRunner, &RPBsbJudgeSequence::UpdateRunner);
    mScore.Set(this, &RPBsbJudgeSequence::BeginScore, &RPBsbJudgeSequence::UpdateScore);
    mOutcome.Set(this, &RPBsbJudgeSequence::BeginOutcome, &RPBsbJudgeSequence::UpdateOutcome);
    mCleanup.Set(this, &RPBsbJudgeSequence::BeginCleanup, &RPBsbJudgeSequence::UpdateCleanup);
    mDone.Set(this, &RPBsbJudgeSequence::BeginDone, &RPBsbJudgeSequence::UpdateDone);
    mFinish.Set(this, &RPBsbJudgeSequence::BeginFinish, &RPBsbJudgeSequence::UpdateFinish);
}

RPBsbJudgeSequence::State::~State() {}

void RPBsbJudgeSequence::State::Enter() {
    (mpOwner->*mEnter)(this);
}

void RPBsbJudgeSequence::State::Update() {
    (mpOwner->*mUpdate)(this);
}
