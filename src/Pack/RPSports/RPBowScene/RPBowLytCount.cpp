#include <Pack/RPSports/RPBowScene/RPBowLytCount.h>
#include <Pack/RPSports/RPBowScene/RPBowSceneContext.h>

/**
 * @brief Destructor
 */
RPBowLytCount::~RPBowLytCount() {}

/**
 * @brief Initializes the training lives layout
 *
 * @param pAcc Layout resource accessor
 */
void RPBowLytCount::init(RPSysLytResAccessor* pAcc) {
    mpLayout = RPSysLayout::create(NULL, pAcc, "bwgCount_00.brlyt");
    mpRootPane = mpLayout->findPane("RootPane");

    char buf[64];
    for (int i = 0; i < 5; i++) {
        TrainingLifePane* pPane = &mAnmPanes[i];
        pPane->sizes[0] =
            mpLayout->createAnmObj(NULL, pAcc, "bwgCount_00_bigBall_00.brlan");
        pPane->sizes[1] = mpLayout->createAnmObj(
            NULL, pAcc, "bwgCount_00_smallBall_00.brlan");

        sprintf(buf, "N_ball_%02d", i);
        pPane->pane = mpLayout->findPane(buf);

        for (int j = 0; j < 5; j++) {
            sprintf(buf, "bwgCount_00_ballColor_%02d.brlan", j);
            pPane->colors[j] = mpLayout->createAnmObj(NULL, pAcc, buf);
        }
    }

    mAnimationState = 0;
}

/**
 * @brief Resets the layout and animation objects
 */
void RPBowLytCount::reset() {
    mpLayout->reset();
    mpLayout->unbindAllAnmObj();
    mAnimationState = 0;

    mAnmPanes[0].activeIdx2 = -1;
    mAnmPanes[0].activeIdx1 = -1;
    mAnmPanes[1].activeIdx2 = -1;
    mAnmPanes[1].activeIdx1 = -1;
    mAnmPanes[2].activeIdx2 = -1;
    mAnmPanes[2].activeIdx1 = -1;
    mAnmPanes[3].activeIdx2 = -1;
    mAnmPanes[3].activeIdx1 = -1;
    mAnmPanes[4].activeIdx2 = -1;
    mAnmPanes[4].activeIdx1 = -1;
}

// Global lookup array referenced for scaling
extern f32 lbl_803CADA8[2][4];

inline void RPBowLytCount::updateTransition(SceneContext* pContext) {
    int playerIdx = -pContext->mUnkC34;

    if (mAnimationState == 0 || mAnimationState == 3) {
        if (mUnk4) {
            mpLayout->startDynAnmIn((short)playerIdx);
            mAnimationState = 1;
            mpLayout->unbindAllAnmObj();

            mAnmPanes[0].activeIdx2 = -1;
            mAnmPanes[0].activeIdx1 = -1;
            mAnmPanes[1].activeIdx2 = -1;
            mAnmPanes[1].activeIdx1 = -1;
            mAnmPanes[2].activeIdx2 = -1;
            mAnmPanes[2].activeIdx1 = -1;
            mAnmPanes[3].activeIdx2 = -1;
            mAnmPanes[3].activeIdx1 = -1;
            mAnmPanes[4].activeIdx2 = -1;
            mAnmPanes[4].activeIdx1 = -1;
        }
    }

    if (mAnimationState == 1 || mAnimationState == 2) {
        if (!mUnk4) {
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
}

/**
 * @brief Updates the training lives logic and pane states
 *
 * @param pContext Bowling scene context
 */
void RPBowLytCount::update(SceneContext* pContext) {
    updateTransition(pContext);

    for (int i = 0; i < 5; i++) {
        TrainingLifePane* pPane = &mAnmPanes[i];
        s32 anmVal1 = 1;
        if (i == pContext->field_0xC40) {
            anmVal1 = 0;
        }

        if (pPane->activeIdx1 != anmVal1) {
            if (pPane->activeIdx1 >= 0) {
                RPSysLayout::unbindAnmObjToPane(
                    pPane->sizes[pPane->activeIdx1], pPane->pane,
                    true);
            }

            RPSysLayout::bindAnmObjToPane(pPane->sizes[anmVal1],
                                          pPane->pane, true);

            pPane->sizes[anmVal1]->play();

            pPane->activeIdx1 = anmVal1;
        }
    }

    for (int j = 0; j < 5; j++) {
        TrainingLifePane* pPane = &mAnmPanes[j];
        s32 anmVal2;
        if (j < pContext->field_0xC40) {
            anmVal2 = 0;
        } else {
            anmVal2 = (pContext->unkC60 % 4) + 1;
        }

        if (pPane->activeIdx2 != anmVal2) {
            if (pPane->activeIdx2 >= 0) {
                RPSysLayout::unbindAnmObjToPane(
                    pPane->colors[pPane->activeIdx2], pPane->pane,
                    true);
            }

            RPSysLayout::bindAnmObjToPane(pPane->colors[anmVal2],
                                          pPane->pane, true);

            pPane->colors[anmVal2]->play();

            pPane->activeIdx2 = anmVal2;
        }
    }

    int tvIdx = (EGG::Screen::GetTVMode() != EGG::Screen::TV_MODE_STD);
    int typeIdx = pContext->mUnkC1C;

    const f32* pFloats = lbl_803CADA8[tvIdx];
    nw4r::math::VEC2 pos;
    pos.x = pFloats[typeIdx * 2];
    pos.y = pFloats[typeIdx * 2 + 1];

    mpLayout->calc();
}

/**
 * @brief Draws the layout
 */
void RPBowLytCount::draw() {
    mpLayout->draw();
}

/**
 * @brief Tests whether the layout animation has finished
 *
 * @return True if animation state is 0, false otherwise
 */
bool RPBowLytCount::isFinished() const {
    return mAnimationState == 0;
}
