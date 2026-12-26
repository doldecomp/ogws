#include <Pack/RPKernel.h>

/**
 * @brief Initializes this animation's state
 *
 * @param frameNum Number of frames to animate
 */
void RPSysFrameCtrl::init(s16 frameNum) {
    mPlayMode = cPlayMode_OneTime;
    mFlags = 0;
    mState = cState_Stopped;

    mStartFrame = 0;
    mEndFrame = frameNum;
    mLoopFrame = 0;
    mUpdateRate = 1.0f;
    mFrame = 0.0f;
}

/**
 * @brief Updates this animation's state
 */
void RPSysFrameCtrl::update() {
    mFlags = 0;

    if (mState == cState_Playing) {
        mFrame += mUpdateRate;
    }

    switch (mPlayMode) {
    case cPlayMode_OneTime: {
        if (mFrame < mStartFrame) {
            mFrame = mStartFrame;

            mFlags |= cFlag_Finished;
            mState = cState_Stopped;
        } else if (mFrame >= mEndFrame) {
            mFrame = mEndFrame;

            mFlags |= cFlag_Finished;
            mState = cState_Stopped;
        }
        break;
    }

    case cPlayMode_Loop: {
        s16 remain = mEndFrame - mStartFrame + 1;

        while (mFrame < mStartFrame) {
            s16 frame = 0;
            if (mLoopFrame > 0) {
                frame = remain - mLoopFrame - 1;
            }

            mFlags |= cFlag_Looped;
            mFrame += remain - frame;
        }

        while (mFrame > mEndFrame) {
            mFlags |= cFlag_Looped;
            mFrame -= remain - mLoopFrame;
        }
        break;
    }

    case cPlayMode_Rewind: {
        if (mFrame < mStartFrame) {
            mFrame = mStartFrame;

            mFlags |= cFlag_Finished;
            mState = cState_Stopped;
        } else if (mFrame >= mEndFrame) {
            mFrame = mStartFrame;

            mFlags |= cFlag_Finished;
            mState = cState_Stopped;
        }
        break;
    }
    }
}
