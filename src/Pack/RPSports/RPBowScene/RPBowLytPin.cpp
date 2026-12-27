#include <Pack/RPSports/RPBowScene/RPBowLytPin.h>
#include <Pack/RPSports/RPBowScene/RPBowSceneContext.h>

static f32 sPosition[2][4] = {
    {220.0f, 162.0f, -220.0f, 162.0f},
    {320.0f, 161.0f, -320.0f, 161.0f},
};

/**
 * @brief Destructor
 */
RPBowLytPin::~RPBowLytPin() {}

/**
 * @brief Initializes the normal pin layout
 *
 * @param pAcc Layout resource accessor
 */
void RPBowLytPin::init(RPSysLytResAccessor* pAcc, RPSysMessage*) {
    mpLayout = RPSysLayout::create(NULL, pAcc, "pin_00.brlyt");
    mpRootPane = mpLayout->findPane("RootPane");

    char buf[64];

    for (int i = 0; i < 10; i++) {
        sprintf(buf, "N_pin%02d_00", i + 1);
        mpPinPanes[i] = mpLayout->findPane(buf);
    }

    mAnimationState = 0;
}

/**
 * @brief Resets the layout and animation state
 */
void RPBowLytPin::reset() {
    mpLayout->reset();
    mAnimationState = 0;
}

/**
 * @brief Updates the pin layout logic and animations for the current frame
 *
 * @param pContext Bowling scene context
 */
void RPBowLytPin::calc(SceneContext* pContext) {
    int typeIdx = pContext->mUnkC1C;

    if (pContext->mUnkC44 != 0) {
        typeIdx = 0;
    }

    bool revAnm = typeIdx == 0 || pContext->mUnk34 != 0;

    int playerIdx = -pContext->mUnkC34;
    mpLayout->reverseDynAnmHDirection(revAnm);

    if (mAnimationState == 0 || mAnimationState == 3) {
        if (mIsVisible) {
            mpLayout->startDynAnmIn((short)playerIdx);
            mAnimationState = 1;
        }
    }

    if (mAnimationState == 1 || mAnimationState == 2) {
        if (!mIsVisible) {
            mpLayout->startDynAnmOut((short)playerIdx);
            mAnimationState = 3;
        }
    }

    if (mAnimationState == 1) {
        if (mpLayout->isFinishedDynAnmIn()) {
            mAnimationState = 2;
        }
    }

    if (mAnimationState == 3) {
        if (mpLayout->isFinishedDynAnmOut()) {
            mAnimationState = 0;
        }
    }

    u32* pPinBits = pContext->pinStatus.pinBits;
    for (int i = 0; i < 10; i++) {
        if (pPinBits[i / 30] & (1 << (i % 30))) {
            mpPinPanes[i]->SetVisible(true);
        } else {
            mpPinPanes[i]->SetVisible(false);
        }
    }

    int tvIdx = (EGG::Screen::GetTVMode() != EGG::Screen::TV_MODE_STD);
    const f32* pFloats = sPosition[tvIdx];

    nw4r::math::VEC2 pos;
    pos.x = pFloats[typeIdx * 2];
    pos.y = pFloats[typeIdx * 2 + 1];
    nw4r::math::VEC3 trans(pos.x, pos.y, 0.0f);

    mpRootPane->SetTranslate(trans);
    mpLayout->calc();
}

/**
 * @brief Draws the layout
 */
void RPBowLytPin::draw() {
    mpLayout->draw();
}

/**
 * @brief Tests whether the layout animation has finished
 *
 * @return True if animation state is 0, false otherwise
 */
bool RPBowLytPin::isFinished() const {
    return mAnimationState == 0;
}
