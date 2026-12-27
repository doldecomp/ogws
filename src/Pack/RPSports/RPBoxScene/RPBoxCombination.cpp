#include <Pack/RPSports/RPBoxScene/RPBoxCombination.h>

extern f32 lbl_804BDC30;

RPBoxCombination::RPBoxCombination() {}

void RPBoxCombination::Init() {
    mChain = 0;
    mTimeLeft = 0.0f;
    mDuration = 0;
    mRemainingRatio = 0.0f;
    mTotal = 0;
    mSide = 2;
}

void RPBoxCombination::Reset() {
    Init();
}

void RPBoxCombination::Update() {
    const f32 delta = lbl_804BDC30;
    mTimeLeft -= delta;
    if (mTimeLeft < 0.0f) {
        mTimeLeft = 0.0f;
    }
    if (mTimeLeft > 0.0f) {
        mRemainingRatio = mTimeLeft / mDuration;
    } else {
        mRemainingRatio = 0.0f;
        mChain = 0;
    }
}

void RPBoxCombination::ResetForSide(int side) {
    if (side == mSide) {
        Reset();
    }
}

void RPBoxCombination::Add(int side) {
    mSide = side;
    ++mTotal;
    ++mChain;
    if (mChain > 6) {
        mChain = 6;
    }
    const u16 durations[] = {40, 20, 8, 8, 4, 2};
    mDuration = durations[mChain - 1];
    mTimeLeft = mDuration;
}
