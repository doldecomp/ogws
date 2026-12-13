#include <Pack/RPSports/RPTnsScene/RPTnsFrameCtrl.h>

void RPTnsFrameCtrl::reset() {
    mFrame = 0.0f;
    mEndFrame = 0.0f;
    mRate = 1.0f;
    mMode = EPlayMode_Once;
}

void RPTnsFrameCtrl::set(f32 frame, f32 endFrame, f32 rate, s32 mode) {
    mFrame = frame;
    mEndFrame = endFrame;
    mRate = rate;
    mMode = mode;
}

void RPTnsFrameCtrl::update() {
    mFrame += mRate;

    switch (mMode) {
    case EPlayMode_Once:
        if (mFrame > mEndFrame) {
            mFrame = mEndFrame;
        }
        break;
    case EPlayMode_Loop:
        if (mFrame > mEndFrame) {
            mFrame -= mEndFrame;
        }
        break;
    }
}

bool RPTnsFrameCtrl::isEnd() {
    bool ret = false;
    if (mMode == EPlayMode_Once && mFrame == mEndFrame) {
        ret = true;
    }
    return ret;
}
