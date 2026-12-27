#include <Pack/RPSports/RPBsbScene/RPBsbRunnerManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTraining.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTrainingBall.h>

extern "C" {
extern int lbl_804BE1EC;
void fn_801C48F4(RPBsbStateMachine*, void*);
void fn_801C4914(RPBsbStateMachine*);
nw4r::math::VEC3 fn_80254AD0(RPBsbTrainingBallData*);
}

GameScore::~GameScore() {}

int GameScore::GetRuns(int team, int n) const {
    return runs[team][n];
}

int GameScore::Total(int team) const {
    int sum = 0;
    for (int n = 1; n <= lbl_804BE1EC; ++n)
        sum += runs[team][n];
    return sum;
}

int GameScore::GetInnings() const {
    return lbl_804BE1EC;
}

RPBsbPitchView::State::~State() {}
void RPBsbPitchView::State::Enter() { (mpOwner->*mEnter)(this); }
void RPBsbPitchView::State::Update() { (mpOwner->*mUpdate)(this); }

struct JudgeContext {
    void* pitcher;
    void* batter;
    RPBsbTrainingBall* ball;
    void* fielders;
    RPBsbRunnerManager* runners;
    void* unk14;
    int index;
    int unk1C;
    int unk20;
    JudgeContext() : pitcher(NULL), batter(NULL), ball(NULL), fielders(NULL),
                     runners(NULL), unk14(NULL), index(-1), unk20(0) {
    }
};

RPBsbPitchView::RPBsbPitchView()
    : camera(NULL), owner(NULL), unk170(false), unk171(false), unk172(false),
      unk174(0), score(NULL), ball(NULL), flags(0) {
    score = new GameScore;
    ball = new RPBsbTrainingBall;
    camera = new JudgeContext;
    idle.Set(this, &RPBsbPitchView::EnterIdle, &RPBsbPitchView::UpdateIdle);
    wait.Set(this, &RPBsbPitchView::EnterWait, &RPBsbPitchView::UpdateWait);
    pitch.Set(this, &RPBsbPitchView::EnterPitch, &RPBsbPitchView::UpdatePitch);
    play.Set(this, &RPBsbPitchView::EnterPlay, &RPBsbPitchView::UpdatePlay);
    result.Set(this, &RPBsbPitchView::EnterResult, &RPBsbPitchView::UpdateResult);
    finish.Set(this, &RPBsbPitchView::EnterFinish, &RPBsbPitchView::UpdateFinish);
}

RPBsbPitchView::~RPBsbPitchView() {}

void RPBsbPitchView::Begin() {
    fn_801C48F4(this, &idle);
}

void RPBsbPitchView::EnterIdle(State*) {}
void RPBsbPitchView::UpdateIdle(State*) {}
void RPBsbPitchView::EnterWait(State*) {}
void RPBsbPitchView::EnterPitch(State*) {}
void RPBsbPitchView::EnterPlay(State*) {}
void RPBsbPitchView::EnterResult(State*) {}
void RPBsbPitchView::EnterFinish(State*) {}

int RPBsbPitchView::GetPoints(int team) const {
    return points[team];
}

void RPBsbPitchView::AddPoints(int team, int count) {
    points[team] += count;
}

nw4r::math::VEC3 RPBsbPitchView::GetBallPosition() const {
    return fn_80254AD0(ball->data);
}

void RPBsbPitchView::SwitchSides() {
    GameScore* game = score;
    if (game->side == 1)
        ++game->inning;
    game->side ^= 1;
    game->balls = 0;
    game->strikes = 0;
    game->outs = 0;
}

void RPBsbPitchView::ResetCount() {
    GameScore* game = score;
    game->balls = 0;
    game->strikes = 0;
}

void RPBsbPitchView::ResetGame() {
    GameScore* game = score;
    unk16C = 0;
    unk170 = false;
    unk171 = false;
    unk172 = false;
    unk174 = 0;
    position.x = position.y = position.z = 0.0f;
    flags = 0;
    points[0] = 0;
    points[1] = 0;
    game->balls = 0;
    game->strikes = 0;
    game->outs = 0;
    game->ClearRuns();
    game->inning = 1;
    game->side = 0;
    fn_801C4914(this);
}

void RPBsbPitchView::StartPitch() {
    fn_801C48F4(this, &wait);
    flags = 0;
    unk170 = false;
    unk171 = false;
    unk172 = false;
    unk174 = 0;
}

void RPBsbPitchView::EndPitch() {}

void RPBsbPitchView::UpdatePitchView() {
    JudgeContext* ctx = static_cast<JudgeContext*>(camera);
    RPBsbTrainingBallData* data = ctx->ball->data;
    Tick();
    if (ctx->runners && ctx->runners->HasFlaggedRunner())
        owner->VF_0x54();
    nw4r::math::VEC3 pos = fn_80254AD0(data);
    position.x = pos.x;
    position.y = pos.y;
    position.z = pos.z;
}
