#include <Pack/RPSports/RPSportsCommon/RPSportsScore.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>

RPSportsScore::RPSportsScore()
    : mSport(5), mEvent(3), mFormat(3), mUnk1C(0), mUnk20(0) {
    mScores[0] = 0;
    mScores[1] = 0;
    mScores[2] = 0;
}

RPSportsScore::RPSportsScore(int first)
    : mSport(5), mEvent(3), mFormat(3), mUnk1C(0), mUnk20(0) {
    mScores[1] = 0;
    mScores[2] = 0;
    mScores[0] = first;
}

RPSportsScore::RPSportsScore(int first, int second)
    : mSport(5), mEvent(3), mFormat(3), mUnk1C(0), mUnk20(0) {
    mScores[2] = 0;
    mScores[0] = first;
    mScores[1] = second;
}

RPSportsScore::~RPSportsScore() {}

int RPSportsScore::GetScore(int index) const {
    return mScores[index];
}

void RPSportsScore::SetScore(int index, int value) {
    mScores[index] = value;
}

f32 RPSportsScore::ConvertMeters(f32 meters) {
    RPSysProjectLocal* local = RP_GET_INSTANCE(RPSysProjectLocal);
    if (local != NULL && local->getRegion() == RPSysProjectLocal::ERegion_NTSC_U) {
        return 3.28084f * meters;
    }
    return meters;
}
