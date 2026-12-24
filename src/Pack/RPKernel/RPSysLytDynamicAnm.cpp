#include <Pack/RPKernel.h>

#include <egg/math.h>

#include <nw4r/lyt.h>
#include <nw4r/math.h>
#include <nw4r/ut.h>

namespace {

/**
 * @brief Gets the distance a pane moves when animating out
 *
 * @param direction Animation direction
 * @param[out] delta Distance from the initial position
 */
void getDelta(RPSysLytDynamicAnm::EDirection direction, EGG::Vector3f& delta) {
    delta.set(0.0f, 0.0f, 0.0f);

    f32 width = static_cast<f32>(RPGrpScreen::GetSizeXMax());
    f32 height = static_cast<f32>(RPGrpScreen::GetSizeYMax());

    switch (direction) {
    case RPSysLytDynamicAnm::cDirection_Up: {
        delta.set(0.0f, height, 0.0f);
        break;
    }

    case RPSysLytDynamicAnm::cDirection_Down: {
        delta.set(0.0f, -height, 0.0f);
        break;
    }

    case RPSysLytDynamicAnm::cDirection_Left: {
        delta.set(-width, 0.0f, 0.0f);
        break;
    }

    case RPSysLytDynamicAnm::cDirection_Right: {
        delta.set(width, 0.0f, 0.0f);
        break;
    }

    default: {
        break;
    }
    }
}

} // namespace

// TODO(kiwi) What is this???
const u32* RPSysLytDynamicAnm::lbl_804BF588 = NULL;
const u32 RPSysLytDynamicAnm::lbl_804C1750[] = {FOURCC('F', 'E', 'E', 'L'),
                                                FOURCC(' ', 'M', 'I', 'E')};

/**
 * @brief Constructor
 *
 * @param pPane Pane to animate
 * @param direction Animation direction
 * @param frameNum Number of frames in the animation
 */
RPSysLytDynamicAnm::RPSysLytDynamicAnm(nw4r::lyt::Pane* pParent,
                                       EDirection direction, s16 frameNum) {
    mpPane = pParent;
    mBaseAlpha = mpPane->GetAlpha();

    const nw4r::math::VEC3& trans = mpPane->GetTranslate();
    mInPosition.x = trans.x;
    mInPosition.y = trans.y;
    mInPosition.z = trans.z;

    mOutPosition.x = mInPosition.x;
    mOutPosition.y = mInPosition.y;
    mOutPosition.z = mInPosition.z;

    mFrameNum = frameNum;
    mNextFrame = 0;
    mDirection = direction;

    EGG::Vector3f delta;
    getDelta(direction, delta);
    mOutPosition = mInPosition + delta;

    reset();

    lbl_804BF588 = lbl_804C1750;
}

/**
 * @brief Resets this animation's state
 */
void RPSysLytDynamicAnm::reset() {
    mState = cState_FinishOut;
    mNextState = cState_None;
    mFrame = 0;
    mNextFrame = 0;

    mpPane->SetAlpha(0);
    mpPane->SetTranslate(mOutPosition);
}

/**
 * @brief Flips the horizontal direction of this animation
 *
 * @param reverse Whether to reverse the direction
 */
void RPSysLytDynamicAnm::reverseDynAnmHDirection(bool reverse) {
    EDirection reverseDir = mDirection;

    if (reverse) {
        switch (reverseDir) {
        case cDirection_Left: {
            reverseDir = cDirection_Right;
            break;
        }

        case cDirection_Right: {
            reverseDir = cDirection_Left;
            break;
        }

        // This function only flips horizontally
        default: {
            break;
        }
        }
    }

    EGG::Vector3f delta;
    getDelta(reverseDir, delta);
    mOutPosition = mInPosition + delta;
}

/**
 * @brief Starts playing this animation inwards
 *
 * @param frame Starting frame (-1 to play from the ending frame)
 */
void RPSysLytDynamicAnm::startAnmIn(s16 frame) {
    mNextState = cState_StartIn;

    if (frame >= 0) {
        mNextFrame = frame;
    } else {
        mNextFrame = mFrameNum;
    }
}

/**
 * @brief Starts playing this animation outwards
 *
 * @param frame Starting frame (-1 to play from the ending frame)
 */
void RPSysLytDynamicAnm::startAnmOut(s16 frame) {
    mNextState = cState_StartOut;

    if (frame >= 0) {
        mNextFrame = frame;
    } else {
        mNextFrame = mFrameNum;
    }
}

/**
 * @brief Updates this animation's state
 */
void RPSysLytDynamicAnm::calc() {
    s16 next = mNextState;

    if (next != cState_None) {
        mState = next;
        mNextState = cState_None;

        switch (next) {
        case cState_StartIn:
        case cState_StartOut: {
            mFrame = mNextFrame;
            break;
        }

        default: {
            mFrame = 0;
            break;
        }
        }

        mNextFrame = 0;
    }

    switch (mState) {
    case cState_StartIn: {
        mFrame++;

        if (mFrame < mFrameNum) {
            f32 easeRate, rate;

            rate = static_cast<f32>(mFrame) / static_cast<f32>(mFrameNum);

            if (rate <= 0.0f) {
                easeRate = 0.0f;
            } else if (rate >= 1.0f) {
                easeRate = 1.0f;
            } else {
                f32 rad = NW4R_MATH_PI * (rate - 0.5f);
                easeRate = nw4r::math::SinRad(rad) * 0.5f + 0.5f;
            }

            EGG::Vector3f translate =
                mOutPosition * (1.0f - easeRate) + mInPosition * easeRate;

            mpPane->SetTranslate(translate);
            mpPane->SetAlpha(mBaseAlpha * rate);

        } else {
            mNextState = cState_FinishIn;
            mpPane->SetTranslate(mInPosition);
            mpPane->SetAlpha(mBaseAlpha);
        }
        break;
    }

    case cState_StartOut: {
        mFrame++;

        if (mFrame < mFrameNum) {
            f32 rate, easeRate;

            rate = static_cast<f32>(mFrame) / static_cast<f32>(mFrameNum);

            if (rate <= 0.0f) {
                easeRate = 0.0f;
            } else if (rate >= 1.0f) {
                easeRate = 1.0f;
            } else {
                f32 rad = NW4R_MATH_PI * (rate - 0.5f);
                easeRate = nw4r::math::SinRad(rad) * 0.5f + 0.5f;
            }

            EGG::Vector3f translate =
                mOutPosition * easeRate + mInPosition * (1.0f - easeRate);

            mpPane->SetTranslate(translate);
            mpPane->SetAlpha(mBaseAlpha * (1.0f - rate));

        } else {
            mNextState = cState_FinishOut;
            mpPane->SetTranslate(mOutPosition);
            mpPane->SetAlpha(0);
        }
        break;
    }

    case cState_FinishOut:
    case cState_FinishIn:
    default: {
        break;
    }
    }
}
