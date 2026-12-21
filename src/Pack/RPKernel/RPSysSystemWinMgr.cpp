#include <Pack/RPAudio.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility.h>
#include <Pack/common_message.h>

#include <egg/core.h>

#include <nw4r/lyt.h>

namespace {

// Names of the button animations (for an old version?)
const char* cButtonAnmNamesOld[] = {
    "systemWindow_00_Offon_00.brlan",
    "systemWindow_00_push_00.brlan",
};

} // namespace

/**
 * @brief Names of the button animations
 */
const char* RPSysSystemWinMgr::cButtonAnmNames[cButtonAnm_Max] = {
    "systemWindow_00_activeButton_00.brlan", // cButtonAnm_Off
    "systemWindow_00_activeButton_00.brlan", // cButtonAnm_On
    "systemWindow_00_pushButton_00.brlan",   // cButtonAnm_Push
};

/**
 * @brief Names of the "any button" animations
 */
const char* RPSysSystemWinMgr::cAnyButtonAnmNames[cAnyButtonAnm_Max] = {
    "systemWindow_00_inAButton_00.brlan",    // cAnyButtonAnm_In
    "systemWindow_00_blinkAButton_00.brlan", // cAnyButtonAnm_Blink
};

/**
 * @brief Names of the button panes
 */
const char* RPSysSystemWinMgr::cButtonPaneNames[cButton_Max] = {
    "N_choicesL_00", // cButton_Left
    "N_choicesR_00", // cButton_Right
};

/**
 * @brief Names of the button bounding panes
 */
const char* RPSysSystemWinMgr::cButtonBoundingNames[cButton_Max] = {
    "B_choicesL_00", // cButton_Left
    "B_choicesR_00", // cButton_Right
};

/**
 * @brief Names of the button text-boxes
 */
const char* RPSysSystemWinMgr::cButtonTextBoxNames[cButton_Max] = {
    "T_choicesL_00", // cButton_Left
    "T_choicesR_00", // cButton_Right
};

/******************************************************************************
 *
 * ButtonInfo
 *
 ******************************************************************************/

/**
 * @brief Resets this button information
 */
void RPSysSystemWinMgr::ButtonInfo::reset() {
    pNPane = NULL;
    pBPane = NULL;
    pTxtPane = NULL;

    for (u8 i = 0; i < cButtonAnm_Max; i++) {
        pAnmObj[i] = NULL;
    }
}

/******************************************************************************
 *
 * RPSysSystemWinMgr
 *
 ******************************************************************************/

RP_SINGLETON_IMPL_EX(RPSysSystemWinMgr);

/**
 * @brief Opens a system window
 * @details Message groups using the cChoiceType_Custom attribute must set
 * message indices 1 and 2 to the text of the left and right buttons,
 * respectively.
 *
 * @param type Window type
 * @param group Message group ID
 * @param pMessage Message holder
 * @param argc Number of format arguments
 * @param ... Format arguments
 */
void RPSysSystemWinMgr::setSystemWindow(E_WINDOW_TYPE type, u32 group,
                                        RPSysMessage* pMessage, int argc, ...) {
    // Each textbox consumes its own argument list
    std::va_list argvCenter;
    std::va_list argvLeft;
    va_start(argvCenter, argc);
    va_start(argvLeft, argc);

    mResult = cResult_Wait;
    mStatus = cStatus_FadeIn;
    mWindowType = type;
    mMessageGroup = group;
    mAlign = cAlign_Left;

    setButtonSE(cButton_Left, cSound_Decide);
    setButtonSE(cButton_Right, cSound_Decide);
    setDefaultCursor(cButton_Left);

    switch (type) {
    case cWindowType_Message: {
        RP_GET_INSTANCE(RPSndAudioMgr)->startSystemSe("RP_COMMON_SE_MESS_10");

        mpLayout->changeFontColor(mpBigTextBox[cAlign_Center], 0);
        mpLayout->changeFontColor(mpBigTextBox[cAlign_Left], 0);
        mpLayout->changeFontColor(mpMainTextBox[cAlign_Center], 0);
        mpLayout->changeFontColor(mpMainTextBox[cAlign_Left], 0);
        break;
    }

    case cWindowType_Warning: {
        RP_GET_INSTANCE(RPSndAudioMgr)->startSystemSe("RP_COMMON_SE_MESS_20");

        mpLayout->changeFontColor(mpBigTextBox[cAlign_Center], 1);
        mpLayout->changeFontColor(mpBigTextBox[cAlign_Left], 1);
        mpLayout->changeFontColor(mpMainTextBox[cAlign_Center], 1);
        mpLayout->changeFontColor(mpMainTextBox[cAlign_Left], 1);
        break;
    }
    }

    if (pMessage == NULL) {
        pMessage = mpMessage;
    }

    mpFrameCursor->SetVisible(false);

    switch (pMessage->GetAttribute(group, 0)) {
    case cChoiceType_YesNo: {
        mpMainTextBox[cAlign_Center]->setMessage(pMessage, group, 0, argc,
                                                 argvCenter);
        mpMainTextBox[cAlign_Left]->setMessage(pMessage, group, 0, argc,
                                               argvLeft);

        mChoiceType = cChoiceType_YesNo;

        mMenuButton[cButton_Left].pTxtPane->setMessage(
            mpMessage, MSG_TUPLE(CMN_MSG_700_000));
        mMenuButton[cButton_Right].pTxtPane->setMessage(
            mpMessage, MSG_TUPLE(CMN_MSG_701_000));
        break;
    }

    case cChoiceType_NoYes: {
        mpMainTextBox[cAlign_Center]->setMessage(pMessage, group, 0, argc,
                                                 argvCenter);
        mpMainTextBox[cAlign_Left]->setMessage(pMessage, group, 0, argc,
                                               argvLeft);

        mChoiceType = cChoiceType_NoYes;

        mMenuButton[cButton_Left].pTxtPane->setMessage(
            mpMessage, MSG_TUPLE(CMN_MSG_701_000));
        mMenuButton[cButton_Right].pTxtPane->setMessage(
            mpMessage, MSG_TUPLE(CMN_MSG_700_000));
        break;
    }

    case cChoiceType_AnyButton: {
        mpMainTextBox[cAlign_Center]->setMessage(pMessage, group, 0, argc,
                                                 argvCenter);
        mpMainTextBox[cAlign_Left]->setMessage(pMessage, group, 0, argc,
                                               argvLeft);

        mChoiceType = cChoiceType_AnyButton;
        break;
    }

    case cChoiceType_Custom: {
        mpMainTextBox[cAlign_Center]->setMessage(pMessage, group, 0, argc,
                                                 argvCenter);
        mpMainTextBox[cAlign_Left]->setMessage(pMessage, group, 0, argc,
                                               argvLeft);

        mChoiceType = cChoiceType_Custom;

        mMenuButton[cButton_Left].pTxtPane->setMessage(pMessage, group, 1);
        mMenuButton[cButton_Right].pTxtPane->setMessage(pMessage, group, 2);
        break;
    }

    case cChoiceType_BigText: {
        mpBigTextBox[cAlign_Center]->setMessage(pMessage, group, 0, argc,
                                                argvCenter);
        mpBigTextBox[cAlign_Left]->setMessage(pMessage, group, 0, argc,
                                              argvLeft);

        mpMainTextBox[cAlign_Center]->setText(L"");
        mpMainTextBox[cAlign_Left]->setText(L"");

        mChoiceType = cChoiceType_BigText;
        break;
    }

    default: {
        RP_ASSERT(false);
        break;
    }
    }

    switch (mChoiceType) {
    case cChoiceType_YesNo:
    case cChoiceType_NoYes:
    case cChoiceType_Custom: {
        mpBigTextBox[cAlign_Center]->SetVisible(false);
        mpBigTextBox[cAlign_Left]->SetVisible(false);

        for (int i = 0; i < cAlign_Max; i++) {
            mpMainTextBox[i]->SetVisible(mAlign == i);
        }

        mMenuButton[cButton_Left].pNPane->SetVisible(true);
        mMenuButton[cButton_Right].pNPane->SetVisible(true);
        mAnyPushButton.pNPane->SetVisible(false);
        break;
    }

    case cChoiceType_AnyButton: {
        mpBigTextBox[cAlign_Center]->SetVisible(false);
        mpBigTextBox[cAlign_Left]->SetVisible(false);

        for (int i = 0; i < cAlign_Max; i++) {
            mpMainTextBox[i]->SetVisible(mAlign == i);
        }

        mMenuButton[cButton_Left].pNPane->SetVisible(false);
        mMenuButton[cButton_Right].pNPane->SetVisible(false);
        mAnyPushButton.pNPane->SetVisible(true);
        break;
    }

    case cChoiceType_BigText: {
        for (int i = 0; i < cAlign_Max; i++) {
            mpBigTextBox[i]->SetVisible(mAlign == i);
        }

        mpMainTextBox[cAlign_Center]->SetVisible(false);
        mpMainTextBox[cAlign_Left]->SetVisible(false);

        mMenuButton[cButton_Left].pNPane->SetVisible(false);
        mMenuButton[cButton_Right].pNPane->SetVisible(false);
        mAnyPushButton.pNPane->SetVisible(false);
        break;
    }

    default: {
        RP_ASSERT(false);
        break;
    }
    }

    RP_ASSERT(mpAccessor != NULL);

    ResetWindow();
    startFadeIn();
    AllButtonOff();
}

/**
 * @brief Sets the text alignment for this window
 *
 * @param align Text alignment
 */
void RPSysSystemWinMgr::setAlign(E_ALIGN align) {
    mAlign = align;

    for (int i = 0; i < cAlign_Max; i++) {
        switch (mChoiceType) {
        case cChoiceType_BigText: {
            mpBigTextBox[i]->SetVisible(mAlign == i);
            break;
        }

        default: {
            mpMainTextBox[i]->SetVisible(mAlign == i);
            break;
        }
        }
    }
}

/**
 * @brief Starts this window's closing animation
 */
void RPSysSystemWinMgr::startFadeOut() {
    if (mStatus == cStatus_None) {
        return;
    }

    mStatus = cStatus_FadeOut;

    for (u8 i = 0; i < mCursorNum; i++) {
        if (mIsActiveCursor) {
            RP_GET_INSTANCE(RPSysCursorDrawMgr)->fadeActiveCursor();
        } else {
            RP_GET_INSTANCE(RPSysCursorDrawMgr)
                ->fadePlayerCursor(mCursorInfo[i].player);
        }
    }

    RP_GET_INSTANCE(RPSysCursorDrawMgr)->finishDpdCheck();

    mpLayout->unbindAnmObj(mpAnmObjOut);

    mpAnmObjOut->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
    mpAnmObjOut->play();

    RPSysLayout::bindAnmObjToPane(mpAnmObjOut, mpTargetPane);

    mWaitTimer = mpAnmObjOut->getLength();

    AllButtonAdjust();
}

/**
 * @brief Creates the cursors which control the system window
 */
void RPSysSystemWinMgr::setPlayerActive() {
    RP_GET_INSTANCE(RPSysCursorDrawMgr)->startDpdCheck();

    if (!mIsSetCursor) {
        setCursors();
    }

    for (u8 i = 0; i < mCursorNum; i++) {
        if (mIsActiveCursor) {
            RP_GET_INSTANCE(RPSysCursorDrawMgr)->createActiveCursor();

            if (mCursorInfo[i].channel < 0) {
                setCursors();
            }
        } else {
            RP_GET_INSTANCE(RPSysCursorDrawMgr)
                ->createPlayerCursor(mCursorInfo[i].player);

            if (mCursorInfo[i].channel < 0) {
                mCursorInfo[i].channel =
                    RP_GET_INSTANCE(RPSysCursorDrawMgr)
                        ->getPlayerCursorChannel(mCursorInfo[i].player);
            }
        }
    }
}

/**
 * @brief Resets the state of the system window
 */
void RPSysSystemWinMgr::ResetWindow() {
    for (u8 i = 0; i < cButton_Max; i++) {
        mMenuButton[i].anm = cButtonAnm_Off;
        mMenuButton[i].isSelect = false;
    }

    mButtonTimer = 0;
    mWaitFrame = 0;

    mIsActiveCursor = true;
    mIsSetCursor = false;
    mCursorNum = 0;

    mpFrameCursor->Reset();

    if (mChoiceType != cChoiceType_AnyButton &&
        mChoiceType != cChoiceType_BigText) {

        mIsKeyMode = true;
    } else {
        mIsKeyMode = false;
    }

    mIsCursorSe = false;

    mCursorSePos.x = 0.0f;
    mCursorSePos.y = 0.0f;
}

/**
 * @brief Loads the assets required by the system window
 */
void RPSysSystemWinMgr::createSystemWindow() {
    if (mpAccessor != NULL) {
        return;
    }

    EGG::Heap* pHeap = RP_GET_INSTANCE(RPSysSystem)->getResourceHeap();
    RP_ASSERT(pHeap != NULL);

    mpAccessor = RPSysLytResAccessor::create(pHeap);
    RP_ASSERT(mpAccessor != NULL);

    EGG::Archive* pLocalArchive =
        RP_GET_INSTANCE(RPSysResourceManager)->GetStaticLocalArchive();
    RP_ASSERT(pLocalArchive != NULL);

    void* pLayoutArchive = RPSysResourceManager::GetFileFromArchive(
        pLocalArchive, "messageWindow.arc", NULL);
    RP_ASSERT(pLayoutArchive != NULL);

    mpAccessor->mountArchive(pLayoutArchive, NULL);

    mpLayout = RPSysLayout::create(pHeap, mpAccessor, "systemWindow_00.brlyt");
    RP_ASSERT(mpLayout);

    mpTargetPane = mpLayout->findPane("N_center_00");
    mpBigTextBox[cAlign_Center] = mpLayout->findTextBox("T_message_02");
    mpBigTextBox[cAlign_Left] = mpLayout->findTextBox("T_message_00");
    mpMainTextBox[cAlign_Center] = mpLayout->findTextBox("T_message_03");
    mpMainTextBox[cAlign_Left] = mpLayout->findTextBox("T_message_01");

    RP_ASSERT(mpTargetPane != NULL);

    RP_ASSERT(mpBigTextBox[cAlign_Center] != NULL);
    RP_ASSERT(mpBigTextBox[cAlign_Left] != NULL);
    RP_ASSERT(mpMainTextBox[cAlign_Center] != NULL);
    RP_ASSERT(mpMainTextBox[cAlign_Left] != NULL);

    for (u8 i = 0; i < cButton_Max; i++) {
        mMenuButton[i].pNPane = mpLayout->findPane(cButtonPaneNames[i]);
        mMenuButton[i].pBPane = mpLayout->findBounding(cButtonBoundingNames[i]);
        mMenuButton[i].pTxtPane = mpLayout->findTextBox(cButtonTextBoxNames[i]);
    }

    mAnyPushButton.pNPane = mpLayout->findPane("N_AButton_00");
    mAnyPushButton.pBPane = NULL;
    mAnyPushButton.pTxtPane = NULL;

    RP_ASSERT(mMenuButton[cButton_Left].pNPane != NULL);
    RP_ASSERT(mMenuButton[cButton_Left].pBPane != NULL);
    RP_ASSERT(mMenuButton[cButton_Left].pTxtPane != NULL);

    RP_ASSERT(mMenuButton[cButton_Right].pNPane != NULL);
    RP_ASSERT(mMenuButton[cButton_Right].pBPane != NULL);
    RP_ASSERT(mMenuButton[cButton_Right].pTxtPane != NULL);

    RP_ASSERT(mAnyPushButton.pNPane != NULL);

    mpAnmObjIn = mpLayout->createAnmObj(pHeap, mpAccessor,
                                        "systemWindow_00_in_00.brlan");

    mpAnmObjOut = mpLayout->createAnmObj(pHeap, mpAccessor,
                                         "systemWindow_00_out_00.brlan");

    mpAnmObjOut->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);

    for (u8 i = 0; i < cButton_Max; i++) {
        for (u8 j = 0; j < cButtonAnm_Max; j++) {
            mMenuButton[i].pAnmObj[j] =
                mpLayout->createAnmObj(pHeap, mpAccessor, cButtonAnmNames[j]);

            mMenuButton[i].pAnmObj[j]->setPlayMode(
                RPSysFrameCtrl::cPlayMode_OneTime);

            RPSysLayout::bindAnmObjToPane(mMenuButton[i].pAnmObj[j],
                                          mMenuButton[i].pNPane);
        }
    }

    for (u8 i = 0; i < cAnyButtonAnm_Max; i++) {
        mAnyPushButton.pAnmObj[i] =
            mpLayout->createAnmObj(pHeap, mpAccessor, cAnyButtonAnmNames[i]);

        mAnyPushButton.pAnmObj[i]->setPlayMode(
            RPSysFrameCtrl::cPlayMode_OneTime);

        RPSysLayout::bindAnmObjToPane(mAnyPushButton.pAnmObj[i],
                                      mAnyPushButton.pNPane);
    }

    void* pMessageData =
        RPSysResourceManager::GetMessageResource("common_message.bmg");
    RP_ASSERT(pMessageData != NULL);

    mpMessage = new (pHeap) RPSysMessage(pMessageData, pHeap);
    RP_ASSERT(mpMessage != NULL);

    mpFrameCursor->LoadResource(pLocalArchive, pHeap);
}

/**
 * @brief Resets this manager's state
 */
void RPSysSystemWinMgr::reset() {
    mStatus = cStatus_None;
    mWaitTimer = 0;
    mChoiceType = cChoiceType_AnyButton;
    mResult = cResult_None;
    mMessageGroup = 0;
    mCursorNum = 0;

    mIsDpdOnButton = false;
    mIsKeyInput = false;
    mIsKeyMode = false;

    ResetWindow();
}

/**
 * @brief Updates this manager's state
 */
void RPSysSystemWinMgr::update() {
    if (mStatus == cStatus_None || mpAccessor == NULL) {
        return;
    }

    mResult = cResult_Wait;

    if (mButtonTimer > 0 && mChoiceType != cChoiceType_AnyButton) {
        mButtonTimer--;
    }

    if (mWaitTimer == 0) {
        switch (mStatus) {
        case cStatus_FadeIn: {
            if (mWaitFrame == 0) {
                startActive();
            } else {
                mWaitTimer = mWaitFrame;
                mStatus = cStatus_Wait;
            }

            if (mChoiceType == cChoiceType_YesNo ||
                mChoiceType == cChoiceType_NoYes ||
                mChoiceType == cChoiceType_Custom) {

                if (mCursorInfo[0].channel < 0) {
                    setCursors();
                }
            }
            break;
        }

        case cStatus_Wait: {
            startActive();
            break;
        }

        case cStatus_Active: {
            switch (mChoiceType) {
            case cChoiceType_YesNo: {
                CalcInChoice();
                break;
            }

            case cChoiceType_NoYes: {
                CalcInChoice();
                break;
            }

            case cChoiceType_Custom: {
                CalcInChoice();
                break;
            }

            case cChoiceType_AnyButton: {
                CalcInAnyButton();
                break;
            }

            case cChoiceType_BigText: {
                break;
            }

            default: {
                RP_ASSERT(false);
                break;
            }
            }
            break;
        }

        case cStatus_ButtonPush: {
            startFadeOut();
            AllButtonAdjust();
            break;
        }

        case cStatus_FadeOut: {
            switch (mChoiceType) {
            case cChoiceType_Custom: {
                switch (mSelectButton) {
                case cButton_Left: {
                    mResult = cResult_Left;
                    break;
                }

                case cButton_Right: {
                    mResult = cResult_Right;
                    break;
                }

                default: {
                    mResult = cResult_Continue;
                    break;
                }
                }
                break;
            }

            case cChoiceType_YesNo: {
                switch (mSelectButton) {
                case cButton_Left: {
                    mResult = cResult_Yes;
                    break;
                }

                case cButton_Right: {
                    mResult = cResult_No;
                    break;
                }

                default: {
                    mResult = cResult_Continue;
                    break;
                }
                }
                break;
            }

            case cChoiceType_NoYes: {
                switch (mSelectButton) {
                case cButton_Left: {
                    mResult = cResult_No;
                    break;
                }

                case cButton_Right: {
                    mResult = cResult_Yes;
                    break;
                }

                default: {
                    mResult = cResult_Continue;
                    break;
                }
                }
                break;
            }

            case cChoiceType_AnyButton: {
                mResult = cResult_Continue;
                break;
            }

            case cChoiceType_BigText: {
                mResult = cResult_Continue;
                break;
            }

            default: {
                RP_ASSERT(false);
                break;
            }
            }

            mpFrameCursor->SetVisible(false);
            mStatus = cStatus_None;
            break;
        }

        default: {
            break;
        }
        }
    } else {
        mWaitTimer--;

        if (mChoiceType == cChoiceType_AnyButton && //
            mStatus == cStatus_Wait &&              //
            !mAnyPushButton.pNPane->IsVisible() &&  //
            mWaitTimer <=
                mAnyPushButton.pAnmObj[cAnyButtonAnm_In]->getLength()) {

            ChangeAnyButtonAnm(cAnyButtonAnm_In);
        }
    }

    mpLayout->calc();

    if (mStatus == cStatus_FadeIn && mWaitTimer == 3) {
        setPlayerActive();
    }

    if (mStatus == cStatus_FadeIn && mWaitTimer == 0) {
        if (mChoiceType == cChoiceType_YesNo ||
            mChoiceType == cChoiceType_NoYes ||
            mChoiceType == cChoiceType_Custom) {

            CheckInput();
            CheckButtonAnime();
        }
    }

    if (mStatus >= cStatus_Active) {
        mpFrameCursor->SetVisible(mIsKeyMode);
    }

    mpFrameCursor->SetPane(mMenuButton[mSelectButton].pBPane);
    mpFrameCursor->Calculate();

    if (mIsCursorSe) {
        if (mIsKeyMode) {
            mCursorSePos = mpFrameCursor->GetPanePos();
        }

        mIsCursorSe = false;

        RP_GET_INSTANCE(RPSndAudioMgr)
            ->startPointCursorSe("RP_COMMON_SE_KEY_CURSOR_01", mCursorSePos,
                                 0.5f, RPSndSpeakerMgr::cRemoteFlag_None);
    }
}

/**
 * @brief Renders this manager's state
 */
void RPSysSystemWinMgr::draw() {
    if (mStatus != cStatus_None && mpAccessor != NULL) {
        mpLayout->draw();
        mpFrameCursor->Draw();
    }
}

/**
 * @brief Updates the system window while it waits for a choice
 */
void RPSysSystemWinMgr::CalcInChoice() {
    CheckInput();
    CheckButtonAnime();
    CheckButtonPush();
}

/**
 * @brief Updates the system window while it waits for any button
 */
void RPSysSystemWinMgr::CalcInAnyButton() {
    if (mButtonTimer == 0) {
        mpLayout->unbindAnmObj(mAnyPushButton.pAnmObj[cAnyButtonAnm_Blink]);

        mAnyPushButton.pAnmObj[cAnyButtonAnm_Blink]->reset();
        mAnyPushButton.pAnmObj[cAnyButtonAnm_Blink]->setPlayMode(
            RPSysFrameCtrl::cPlayMode_OneTime);
        mAnyPushButton.pAnmObj[cAnyButtonAnm_Blink]->play();

        RPSysLayout::bindAnmObjToPane(
            mAnyPushButton.pAnmObj[cAnyButtonAnm_Blink], mAnyPushButton.pNPane);

        mButtonTimer = mAnyPushButton.pAnmObj[cAnyButtonAnm_Blink]->getLength();
    } else {
        mButtonTimer--;
    }

    for (u8 i = 0; i < mCursorNum; i++) {
        if (mCursorInfo[i].channel >= 0 &&
            RP_GET_CORE_CTRL(mCursorInfo[i].channel)
                ->downTrigger(EGG::cCORE_BUTTON_A)) {

            PushButtonStart(mCursorInfo[i].channel);
        }
    }
}

/**
 * @brief Updates the system window's active input type
 */
void RPSysSystemWinMgr::CheckInput() {
    if (mButtonTimer == 0) {
        mIsDpdOnButton = false;
    }

    mIsKeyInput = false;

    mMenuButton[cButton_Left].isSelect = false;
    mMenuButton[cButton_Right].isSelect = false;

    for (u8 i = 0; i < mCursorNum; i++) {
        if (mButtonTimer == 0) {
            mIsDpdOnButton += IsDpdOnButton(i);
        }

        mIsKeyInput += IsKeyInput(i);
    }

    if (mIsDpdOnButton) {
        mIsKeyMode = false;
        bool first = true;

        for (u8 i = 0; i < mCursorNum; i++) {
            if (mDpdButton[i] != cButton_Max) {
                if (first) {
                    first = false;
                    mSelectButton = mDpdButton[i];
                }

                mMenuButton[mDpdButton[i]].isSelect = true;
            }
        }
    } else if (mIsKeyInput) {
        if (mIsKeyMode) {
            mMenuButton[mKeyButton].isSelect = true;
            mSelectButton = mKeyButton;
        } else {
            mMenuButton[mSelectButton].isSelect = true;
        }

        mIsKeyMode = true;
    } else if (mIsKeyMode) {
        mMenuButton[mSelectButton].isSelect = true;
    }
}

/**
 * @brief Updates the system window's button selection animations
 */
void RPSysSystemWinMgr::CheckButtonAnime() {
    for (u8 i = 0; i < cButton_Max; i++) {
        if (mMenuButton[i].anm != mMenuButton[i].isSelect) {
            mIsCursorSe = true;

            if (mMenuButton[i].isSelect) {
                ChangeButtonAnm(i, cButtonAnm_On);
            } else {
                ChangeButtonAnm(i, cButtonAnm_Off);
            }
        }
    }
}

/**
 * @brief Begins accepting input to the system window
 */
void RPSysSystemWinMgr::startActive() {
    mStatus = cStatus_Active;

    if (mChoiceType == cChoiceType_AnyButton) {
        ChangeAnyButtonAnm(cAnyButtonAnm_In);
        mButtonTimer = 0;
    }
}

/**
 * @brief Checks if any controller has pushed a menu button
 */
void RPSysSystemWinMgr::CheckButtonPush() {
    for (u8 i = 0; i < mCursorNum; i++) {
        if (mCursorInfo[i].channel < 0) {
            break;
        }

        if (RP_GET_CORE_CTRL(mCursorInfo[i].channel)
                ->downTrigger(EGG::cCORE_BUTTON_A)) {

            if (mDpdButton[i] != cButton_Max) {
                mSelectButton = mDpdButton[i];
                PushButtonStart(mCursorInfo[i].channel);
                break;
            }

            if (mIsKeyMode) {
                PushButtonStart(mCursorInfo[i].channel);
                mpFrameCursor->SetVisible(false);
                mIsKeyMode = false;
                break;
            }
        }
    }
}

/**
 * @brief Tests whether the specified cursor is pointing at any button
 *
 * @param cursor Cursor index
 */
bool RPSysSystemWinMgr::IsDpdOnButton(u16 cursor) {
    EGG::Vector2f pos;
    s32 channel;

    if (mIsActiveCursor) {
        pos = RP_GET_INSTANCE(RPSysCursorDrawMgr)->getActiveCursorPos();
        channel = RP_GET_INSTANCE(RPSysCursorDrawMgr)->getActiveCursorPlayer();
    } else {
        pos = RP_GET_INSTANCE(RPSysCursorDrawMgr)
                  ->getPlayerCursorPos(mCursorInfo[cursor].player);

        channel = RP_GET_INSTANCE(RPSysCursorDrawMgr)
                      ->getPlayerCursorChannel(mCursorInfo[cursor].player);
    }

    if (channel < 0) {
        return false;
    }

    for (u8 i = 0; i < cButton_Max; i++) {
        if (!mpLayout->isInsideBounding(mMenuButton[i].pBPane, pos)) {
            continue;
        }

        if (i != mDpdButton[cursor]) {
            RP_GET_CORE_CTRL(channel)->rumble(
                RPSysCoreController::cRumblePattern_Cursor);

            mCursorSePos = pos;
        }

        mDpdButton[cursor] = i;
        return true;
    }

    mDpdButton[cursor] = cButton_Max;
    return false;
}

/**
 * @brief Tests whether the specified cursor has pressed any direction
 * button
 *
 * @param cursor Cursor index
 */
bool RPSysSystemWinMgr::IsKeyInput(u16 cursor) {
    s32 channel = mCursorInfo[cursor].channel;

    if (channel < 0) {
        return false;
    }

    if (RP_GET_CORE_CTRL(channel)->downTrigger(EGG::cCORE_BUTTON_LEFT |
                                               EGG::cCORE_FSSTICK_LEFT)) {
        if (mSelectButton > 0) {
            mKeyButton = mSelectButton - 1;
        }

        return true;
    }

    if (RP_GET_CORE_CTRL(channel)->downTrigger(EGG::cCORE_BUTTON_RIGHT |
                                               EGG::cCORE_FSSTICK_RIGHT)) {
        if (mSelectButton < cButton_Max - 1) {
            mKeyButton = mSelectButton + 1;
        }

        return true;
    }

    if (RP_GET_CORE_CTRL(channel)->downTrigger(EGG::cCORE_BUTTON_UP |
                                               EGG::cCORE_FSSTICK_UP)) {
        return true;
    }

    if (RP_GET_CORE_CTRL(channel)->downTrigger(EGG::cCORE_BUTTON_DOWN |
                                               EGG::cCORE_FSSTICK_DOWN)) {
        return true;
    }

    return false;
}

/**
 * @brief Forces all buttons to the end of their selection animations
 */
void RPSysSystemWinMgr::AllButtonAdjust() {
    for (u8 i = 0; i < cButton_Max; i++) {
        u8 anm;

        if (i == mSelectButton) {
            mMenuButton[i].isSelect = true;
            anm = cButtonAnm_On;
        } else {
            mMenuButton[i].isSelect = false;
            anm = cButtonAnm_Off;
        }

        mpLayout->unbindAnmObj(mMenuButton[i].pAnmObj[anm]);
        mMenuButton[i].pAnmObj[anm]->reset();

        if (anm == cButtonAnm_On) {
            mMenuButton[i].pAnmObj[anm]->setPlayMode(
                RPSysFrameCtrl::cPlayMode_OneTime);
            mMenuButton[i].pAnmObj[anm]->playFromEnd();
            mMenuButton[i].pAnmObj[anm]->stop();
        } else {
            mMenuButton[i].pAnmObj[anm]->setPlayMode(
                RPSysFrameCtrl::cPlayMode_Rewind);
            mMenuButton[i].pAnmObj[anm]->setFrame(0.0f);
            mMenuButton[i].pAnmObj[anm]->stop();
        }

        RPSysLayout::bindAnmObjToPane(mMenuButton[i].pAnmObj[anm],
                                      mMenuButton[i].pNPane);

        mMenuButton[i].anm = anm != cButtonAnm_Off;
    }
}

/**
 * @brief Plays the specified sound effect
 *
 * @param sound Sound effect
 * @param remoteFlag Remote speaker output flags
 */
void RPSysSystemWinMgr::StartSe(u8 sound, u32 remoteFlag) {
    switch (sound) {
    case cSound_Back: {
        RP_GET_INSTANCE(RPSndAudioMgr)
            ->startSystemSeWithRemote("RP_COMMON_SE_KEY_BACK_01_CTSP",
                                      remoteFlag);

        RP_GET_INSTANCE(RPSndAudioMgr)
            ->startSystemSeWithRemote("RP_COMMON_SE_KEY_BACK_01_TVSP",
                                      remoteFlag);
        break;
    }

    case cSound_Decide: {
        RP_GET_INSTANCE(RPSndAudioMgr)
            ->startSystemSeWithRemote("RP_COMMON_SE_KEY_A_04_CTSP", remoteFlag);

        RP_GET_INSTANCE(RPSndAudioMgr)
            ->startSystemSeWithRemote("RP_COMMON_SE_KEY_A_04_TVSP", remoteFlag);
        break;
    }
    }
}

/**
 * @brief Begins animating the selected button
 *
 * @param channel Channel of the controller which pushed the button
 */
void RPSysSystemWinMgr::PushButtonStart(s32 channel) {
    mStatus = cStatus_ButtonPush;

    u32 remoteFlag;

    switch (channel) {
    case WPAD_CHAN0: {
        remoteFlag = RPSndSpeakerMgr::cRemoteFlag_P1;
        break;
    }

    case WPAD_CHAN1: {
        remoteFlag = RPSndSpeakerMgr::cRemoteFlag_P2;
        break;
    }

    case WPAD_CHAN2: {
        remoteFlag = RPSndSpeakerMgr::cRemoteFlag_P3;
        break;
    }

    case WPAD_CHAN3: {
        remoteFlag = RPSndSpeakerMgr::cRemoteFlag_P4;
        break;
    }

    default: {
        // @bug Remote flag variable is possibly uninitialized
#if defined(BUG_FIX)
        remoteFlag = RPSndSpeakerMgr::cRemoteFlag_P1;
#endif
        break;
    }
    }

    if (mChoiceType == cChoiceType_AnyButton) {
        mAnyPushButton.pAnmObj[cAnyButtonAnm_Blink]->setPlayMode(
            RPSysFrameCtrl::cPlayMode_OneTime);

        StartSe(mButtonSE[cButton_Left], remoteFlag);
    } else {
        ChangeButtonAnm(mSelectButton, cButtonAnm_Push);
        StartSe(mButtonSE[mSelectButton], remoteFlag);
    }

    mWaitTimer =
        mMenuButton[mSelectButton].pAnmObj[cButtonAnm_Push]->getLength();
}

/**
 * @brief Transfers control of the system window to the active (main) player
 *
 * @return Success
 */
bool RPSysSystemWinMgr::setCursors() {
    mIsSetCursor = true;
    mIsActiveCursor = true;

    mCursorInfo[RPSysCursorDrawMgr::cPlayer_P1].player =
        RPSysCursorDrawMgr::cPlayer_Max;

    mCursorInfo[RPSysCursorDrawMgr::cPlayer_P1].channel =
        RP_GET_INSTANCE(RPSysCursorDrawMgr)->getActiveCursorPlayer();

    mCursorNum = 1;

    return true;
}

/**
 * @brief Starts this window's opening animation
 */
void RPSysSystemWinMgr::startFadeIn() {
    mWaitTimer = mpAnmObjIn->getLength();

    mpLayout->unbindAnmObj(mpAnmObjIn);

    mpAnmObjIn->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
    mpAnmObjIn->play();

    RPSysLayout::bindAnmObjToPane(mpAnmObjIn, mpTargetPane, true);

    mStatus = cStatus_FadeIn;
}

/**
 * @brief Deselects all buttons
 */
void RPSysSystemWinMgr::AllButtonOff() {
    for (u8 i = 0; i < cButton_Max; i++) {
        mMenuButton[i].isSelect = false;
        ChangeButtonAnm(i, cButtonAnm_Off);
    }
}

/**
 * @brief Transfers control of the system window to the specified player
 *
 * @param player Player slot index
 * @return Success
 */
bool RPSysSystemWinMgr::setPlayerSeparate(RPSysCursorDrawMgr::EPlayer player) {
    mIsSetCursor = true;
    mIsActiveCursor = false;

    mCursorInfo[RPSysCursorDrawMgr::cPlayer_P1].player = player;

    mCursorInfo[RPSysCursorDrawMgr::cPlayer_P1].channel =
        RP_GET_INSTANCE(RPSysCursorDrawMgr)->getPlayerCursorChannel(player);

    mCursorNum = 1;

    return true;
}

/**
 * @brief Changes the specified button's animation
 *
 * @param button Button index
 * @param anm Animation index
 */
void RPSysSystemWinMgr::ChangeButtonAnm(u8 button, u8 anm) {
    if (mMenuButton[button].anm == anm) {
        return;
    }

    mpLayout->unbindAnmObj(mMenuButton[button].pAnmObj[anm]);
    mMenuButton[button].pAnmObj[anm]->reset();

    if (anm == cButtonAnm_Off) {
        mMenuButton[button].pAnmObj[anm]->setPlayMode(
            RPSysFrameCtrl::cPlayMode_Rewind);

        mMenuButton[button].pAnmObj[anm]->playFromEnd();
    } else {
        mMenuButton[button].pAnmObj[anm]->setPlayMode(
            RPSysFrameCtrl::cPlayMode_OneTime);

        mMenuButton[button].pAnmObj[anm]->play();
    }

    RPSysLayout::bindAnmObjToPane(mMenuButton[button].pAnmObj[anm],
                                  mMenuButton[button].pNPane);

    mButtonTimer =
        mMenuButton[button].pAnmObj[anm]->getFrameCtrl()->getLength();

    // The pushed button stays selected
    mMenuButton[button].anm =
        anm == cButtonAnm_Off ? cButtonAnm_Off : cButtonAnm_On;
}

/**
 * @brief Changes the any button animation
 *
 * @param anm Animation index
 */
void RPSysSystemWinMgr::ChangeAnyButtonAnm(u8 anm) {
    mpLayout->unbindAnmObj(mAnyPushButton.pAnmObj[anm]);
    mAnyPushButton.pAnmObj[anm]->reset();

    mAnyPushButton.pAnmObj[anm]->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
    mAnyPushButton.pAnmObj[anm]->play();

    RPSysLayout::bindAnmObjToPane(mAnyPushButton.pAnmObj[anm],
                                  mAnyPushButton.pNPane, true);
}

/**
 * @brief Constructor
 *
 * @param pHeap Parent heap
 */
RPSysSystemWinMgr::RPSysSystemWinMgr(EGG::Heap* pHeap)
    : mpParentHeap(pHeap), mpAccessor(NULL), mpMessage(NULL) {

    mpLayout = NULL;
    mpAnmObjIn = NULL;
    mpAnmObjOut = NULL;
    mpTargetPane = NULL;

    for (u8 i = 0; i < cButton_Max; i++) {
        mMenuButton[i].reset();
        mMenuButton[i].isSelect = false;
    }

    mAnyPushButton.reset();

    mpFrameCursor = new RPUtlLytFrameCursor();
}

/**
 * @brief Destructor
 */
RPSysSystemWinMgr::~RPSysSystemWinMgr() {}
