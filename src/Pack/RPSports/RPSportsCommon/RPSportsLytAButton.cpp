#include <Pack/RPAssert.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSystem.h>

#include <egg/gfxe.h>

/**
 * @brief Loads the assets required by this layout
 *
 * @param pArchive Resource archive
 * @param pHeap Heap to use for allocations
 */
void RPSportsLytAButton::LoadResource(EGG::Archive* pArchive,
                                      EGG::Heap* pHeap) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(pHeap);

    void* pLayoutArchive =
        RPSysResourceManager::GetFileFromArchive(pArchive, "AButton.arc");

    pAccessor->mountArchive(pLayoutArchive);

    mpLayout = RPSysLayout::create(pHeap, pAccessor, "AButton.brlyt");

    mpAnmObjs[cAnm_In] =
        mpLayout->createAnmObj(pHeap, pAccessor, "AButton_in_00.brlan");
    RP_ASSERT(mpAnmObjs[cAnm_In] != NULL);

    mpAnmObjs[cAnm_Out] =
        mpLayout->createAnmObj(pHeap, pAccessor, "AButton_out_00.brlan");
    RP_ASSERT(mpAnmObjs[cAnm_Out] != NULL);

    mpAnmObjs[cAnm_Blink] =
        mpLayout->createAnmObj(pHeap, pAccessor, "AButton_blink_00.brlan");
    RP_ASSERT(mpAnmObjs[cAnm_Blink] != NULL);

    mpTopPane = mpLayout->findPane("RootPane");
    RP_ASSERT(mpTopPane != NULL);

    mpAnimPane = mpLayout->findPane("N_AButton_00");
    RP_ASSERT(mpAnimPane != NULL);
}

/**
 * @brief Resets this layout's state
 */
void RPSportsLytAButton::Reset() {
    if (mpTopPane->GetParent() != NULL) {
        mpTopPane->GetParent()->RemoveChild(mpTopPane);
    }

    mpLayout->reset();
    mpLayout->unbindAllAnmObj();

    mIsDraw = false;
    mStatus = cStatus_Idle;
    mpParentPane = NULL;
}

/**
 * @brief Updates this layout's state
 */
void RPSportsLytAButton::Calculate() {
    switch (mStatus) {
    case cStatus_Idle: {
        mIsDraw = false;
        break;
    }

    case cStatus_FadeIn: {
        if (mpAnmObjs[cAnm_In]->isFinished()) {
            mpLayout->unbindAllAnmObj();
            RPSysLayout::bindAnmObjToPane(mpAnmObjs[cAnm_Blink], mpAnimPane);
            mpAnmObjs[cAnm_Blink]->play();

            mStatus = cStatus_Disp;
        }

        mpLayout->calc();
        mIsDraw = true;
        break;
    }

    case cStatus_Disp: {
        mpLayout->calc();
        mIsDraw = true;
        break;
    }

    case cStatus_FadeOut: {
        mpLayout->calc();
        mIsDraw = false;

        if (mpAnmObjs[cAnm_Out]->isFinished()) {
            mStatus = cStatus_Idle;

            if (mpParentPane != NULL) {
                mpParentPane->RemoveChild(mpTopPane);
            }
        }
        break;
    }
    }

    mpTopPane->SetVisible(mIsVisible);
}

/**
 * @brief Renders this layout's state
 */
void RPSportsLytAButton::Draw() {
    if (mIsDraw) {
        mpLayout->draw();
    }
}

/**
 * @brief Starts fading in this button
 *
 * @param pParent Pane to which this button should be attached
 * @param x Button X position (relative to the parent)
 * @param y Button Y position (relative to the parent)
 */
void RPSportsLytAButton::startFadeIn(nw4r::lyt::Pane* pParent, f32 x, f32 y) {
    RP_ASSERT(mStatus == cStatus_Idle);

    if (pParent != NULL) {
        if (mpTopPane->GetParent() != NULL) {
            mpTopPane->GetParent()->RemoveChild(mpTopPane);
        }

        mpParentPane = pParent;
        pParent->AppendChild(mpTopPane);
    }

    mpTopPane->SetTranslate(nw4r::math::VEC2(x, y));
    mpTopPane->SetLocationAdjust(true);

    mpLayout->reset();
    mpLayout->unbindAllAnmObj();

    RPSysLayout::bindAnmObjToPane(mpAnmObjs[cAnm_In], mpAnimPane);
    mpAnmObjs[cAnm_In]->play();

    mStatus = cStatus_FadeIn;
    mIsVisible = true;
}

/**
 * @brief Starts fading out this button
 */
void RPSportsLytAButton::startFadeOut() {
    RP_ASSERT(mStatus == cStatus_Disp);

    mpLayout->unbindAllAnmObj();

    mpLayout->bindAnmObj(mpAnmObjs[cAnm_Out]);
    mpAnmObjs[cAnm_Out]->play();

    mStatus = cStatus_FadeOut;
}

/**
 * @brief Tests whether this button is waiting for input
 */
bool RPSportsLytAButton::isDisp() const {
    return mStatus == cStatus_Disp;
}

/**
 * @brief Tests whether this button is idling
 */
bool RPSportsLytAButton::isIdle() const {
    return mStatus == cStatus_Idle;
}
