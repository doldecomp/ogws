#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

RPSportsStaticMem* RPSportsStaticMem::spInstance = NULL;

void RPSportsStaticMem::CreateInstance() {
    spInstance = new RPSportsStaticMem;
}

inline RPSportsStaticMem::RPSportsStaticMem() {
    Reset();
}

void RPSportsStaticMem::SetValue(u32 value, int index, int player) {
    mValues[index][player] = value;
}

u32 RPSportsStaticMem::GetValue(int index, int player) const {
    return mValues[index][player];
}

void RPSportsStaticMem::SetCurrentScore(u16 score) {
    mScores[mRound - 1] = score;
}

void RPSportsStaticMem::NextScene() {
    if (mRound < 3) {
        RP_GET_INSTANCE(RPSysSceneCreator)->changeSceneAfterFade(
            RPSysSceneCreator::cSceneID_RPSportsPhysicalExplainScene);
    } else {
        RP_GET_INSTANCE(RPSysSceneCreator)->changeSceneAfterFade(
            RPSysSceneCreator::cSceneID_RPSportsPhysicalResultScene);
    }
}

void RPSportsStaticMem::SetEvents(s32* sports, s32* events) {
    for (int i = 0; i < 3; ++i) {
        mSports[i] = sports[i];
        mEvents[i] = events[i];
    }
}

u8 RPSportsStaticMem::GetEventIndex(int sport, int event) const {
    return sport * 3 + event;
}

void RPSportsStaticMem::SetScore(u16 score, int index) {
    mScores[index] = score;
}

u16 RPSportsStaticMem::GetScore(int index) const {
    return mScores[index];
}

void RPSportsStaticMem::GetEvent(s32* sport, s32* event, int index) {
    *sport = mSports[index];
    *event = mEvents[index];
}

void RPSportsStaticMem::SetComplete() {
    mComplete = true;
}

void RPSportsStaticMem::Reset() {
    mCurrentSport = 0;
    mUnk8 = 2;
    mCurrentEvent = 0;
    mUnk10 = 0;
    for (int i = 0; i < 9; ++i) {
        for (int j = 0; j < 4; ++j) {
            mValues[i][j] = 0;
        }
    }
    mUnkAC = 0;
    mRound = 0;
    for (int i = 0; i < 3; ++i) {
        mScores[i] = 0;
        mSports[i] = i;
        mEvents[i] = 0;
    }
    mComplete = false;
}

RPSportsStaticMem::~RPSportsStaticMem() {}
