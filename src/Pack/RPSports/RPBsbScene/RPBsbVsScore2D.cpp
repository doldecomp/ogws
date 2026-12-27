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
void fn_8027C844(RPBsbLytVsGame*, int);
void fn_8027C8E8(RPBsbLytVsGame*, int);
void fn_8027C7A0(RPBsbLytVsGame*, int);
void fn_8027CA88(RPBsbLytVsGame*, int);
void fn_8027CB74(RPBsbLytVsGame*, int);
int fn_8027CB6C(RPBsbLytVsGame*, int);
void fn_8027C9F8(RPBsbLytVsGame*, int, int);
void fn_8027CB9C(RPBsbLytVsGame*);
void fn_8027CBA8(RPBsbLytVsGame*);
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
        fn_8027CBA8(mpLayout);
        mVisible = 1;
    }
}

void RPBsbVsScore2D::Hide() {
    if (mVisible == 1) {
        fn_8027CB9C(mpLayout);
        mVisible = 0;
    }
}

int RPBsbVsScore2D::Update() {
    switch (mScoreState) {
    case 0:
        break;
    case 1:
        fn_8027CB74(mpLayout, mTeam);
        ++mScoreState;
        break;
    case 2:
        if (fn_8027CB6C(mpLayout, mTeam)) {
            fn_8027C9F8(mpLayout, mTeam, mScore);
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
    fn_8027CA88(mpLayout, mpData->status);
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
                fn_8027C844(layout, count);
                break;
            case 1:
                fn_8027C8E8(layout, count);
                break;
            case 2:
                fn_8027C7A0(layout, count);
                break;
            }
            state = 0;
        }
        break;
    }
    return 0;
}
