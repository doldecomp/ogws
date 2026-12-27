#include <Pack/RPSports/RPBsbScene/RPBsbLytVsGame.h>
#include <Pack/RPSports/RPBsbScene/RPBsbVsScore2D.h>

// Fields read from the game state by the versus scoreboard.
struct RPBsbVsScoreData {
    int unk0;
    int balls;
    int strikes;
    int outs;
    u8 unk10[0x50];
    int status;
};

extern "C" {
void fn_801BFD20(RPUtlObjBase*);
}

namespace {
f32 sLampDelay = 60.0f;
}

RPBsbVsScore2D::RPBsbVsScore2D(RPBsbVsScoreData* data)
    : mVisible(0), mScoreState(0), mTeam(0), mScore(0), mFrame(0.0f),
      mpData(data), mpLayout(NULL) {
    for (int i = 0; i < 3; ++i) {
        mpLamps[i] = NULL;
    }
}

RPBsbVsScore2D::~RPBsbVsScore2D() {}

void RPBsbVsScore2D::VF_0xC() {
    for (int i = 0; i < 3; ++i) {
        mpLamps[i] = new Lamp();
        mpLamps[i]->delay = sLampDelay;
        mpLamps[i]->type = i;
    }
}

void RPBsbVsScore2D::VF_0x10() {}

void RPBsbVsScore2D::Reset() {
    mVisible = 0;
    mScoreState = 0;
    mTeam = 0;
    mScore = 0;
    mFrame = 0.0f;
    for (int i = 0; i < 3; ++i) {
        mpLamps[i]->Reset();
        mpLamps[i]->Start(0x4000, 0);
    }
}

void RPBsbVsScore2D::SetLayout(RPBsbLytVsGame* layout) {
    mpLayout = layout;
    for (int i = 0; i < 3; ++i) {
        mpLamps[i]->layout = layout;
    }
}

void RPBsbVsScore2D::Show() {
    if (mVisible == 0) {
        mpLayout->Show();
        mVisible = 1;
    }
}

void RPBsbVsScore2D::Hide() {
    if (mVisible == 1) {
        mpLayout->Hide();
        mVisible = 0;
    }
}

int RPBsbVsScore2D::Update() {
    switch (mScoreState) {
    case 0:
        break;
    case 1:
        mpLayout->PlayScore(mTeam);
        ++mScoreState;
        break;
    case 2:
        if (mpLayout->IsScoreReady(mTeam)) {
            mpLayout->SetScore(mTeam, mScore);
            mScoreState = 0;
        }
        break;
    }
    mpLamps[0]->SetCount(mpData->strikes);
    mpLamps[1]->SetCount(mpData->balls);
    mpLamps[2]->SetCount(mpData->outs);
    for (int i = 0; i < 3; ++i) {
        mpLamps[i]->delay = sLampDelay;
    }
    return 0;
}

void RPBsbVsScore2D::ChangeScore(int team, int score) {
    mTeam = team;
    mScoreState = 1;
    mScore = score;
}

void RPBsbVsScore2D::UpdateStatusText() {
    mpLayout->SetInning(mpData->status);
}

int RPBsbVsScore2D::VF_0x1C() {
    return 0;
}

void RPBsbVsScore2D::Stop() {
    fn_801BFD20(this);
}

RPBsbVsScore2D::Lamp::~Lamp() {}

void RPBsbVsScore2D::Lamp::Reset() {
    state = 0;
    count = 0;
    frame = 0.0f;
}

int RPBsbVsScore2D::Lamp::Update() {
    switch (state) {
    case 0:
        frame = 0.0f;
        break;
    case 1:
        frame += 1.0f;
        if (frame > delay) {
            switch (type) {
            case 0:
                layout->SetStrikes(count);
                break;
            case 1:
                layout->SetBalls(count);
                break;
            case 2:
                layout->SetOuts(count);
                break;
            }
            state = 0;
        }
        break;
    }
    return 0;
}
