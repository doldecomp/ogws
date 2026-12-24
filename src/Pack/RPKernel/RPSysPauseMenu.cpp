#include <Pack/RPAudio.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility.h>
#include <Pack/common_message.h>

#include <egg/core.h>

#include <nw4r/lyt.h>

namespace {

/**
 * @brief Names of the button animations (for an old version?)
 */
const char* cButtonAnmNamesOld[] = {
    "pause_00_Offon_00.brlan", // cButtonAnm_Off
    "pause_00_Offon_00.brlan", // cButtonAnm_On
    "pause_00_push_00.brlan",  // cButtonAnm_Push
};

} // namespace

/**
 * @brief Names of the button animations
 */
const char* RPSysPauseMenu::cButtonAnmNames[cButtonAnm_Max] = {
    "pause_00_active_00.brlan", // cButtonAnm_Off
    "pause_00_active_00.brlan", // cButtonAnm_On
    "pause_00_push_00.brlan",   // cButtonAnm_Push
};

/**
 * @brief Names of the button panes
 */
const char* RPSysPauseMenu::cButtonPaneNames[cMenuButton_Max] = {
    "N_choicesF_00", // cMenuButton_Top
    "N_choicesS_00", // cMenuButton_Middle
    "N_choicesT_00", // cMenuButton_Bottom
};

/**
 * @brief Names of the button bounding panes
 */
const char* RPSysPauseMenu::cButtonBoundingNames[cMenuButton_Max] = {
    "B_choicesF_00", // cMenuButton_Top
    "B_choicesS_00", // cMenuButton_Middle
    "B_choicesT_00", // cMenuButton_Bottom
};

/**
 * @brief Names of the button text-boxes
 */
const char* RPSysPauseMenu::cButtonTextBoxNames[cMenuButton_Max] = {
    "T_choicesF_00", // cMenuButton_Top
    "T_choicesS_00", // cMenuButton_Middle
    "T_choicesT_00", // cMenuButton_Bottom
};

/******************************************************************************
 *
 * ButtonInfo
 *
 ******************************************************************************/

/**
 * @brief Resets this button information
 */
void RPSysPauseMenu::ButtonInfo::reset() {
    pNPane = NULL;
    pBPane = NULL;
    pTxtPane = NULL;

    for (u8 i = 0; i < cButtonAnm_Max; i++) {
        pAnmObj[i] = NULL;
    }
}

/******************************************************************************
 *
 * RPSysPauseMenu
 *
 ******************************************************************************/

/**
 * @brief Loads this menu's resources
 */
void RPSysPauseMenu::loadResource() {
    static const bmg_message messages[cMenuButton_Max] = {
        MSG_TUPLE(CMN_MSG_750_000), // cMenuButton_Top
        MSG_TUPLE(CMN_MSG_751_000), // cMenuButton_Middle
        MSG_TUPLE(CMN_MSG_752_000), // cMenuButton_Bottom
    };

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

    void* pLayoutArchive =
        RPSysResourceManager::GetFileFromArchive(pLocalArchive, "pause.arc");
    RP_ASSERT(pLayoutArchive != NULL);

    mpAccessor->mountArchive(pLayoutArchive);

    mpLayout = RPSysLayout::create(pHeap, mpAccessor, "pause_00.brlyt");
    RP_ASSERT(mpLayout != NULL);

    mpTargetPane = mpLayout->findPane("N_center_00");
    mpBgPane = mpLayout->findPane("N_bg_00");

    for (s16 i = 0; i < cMenuButton_Max; i++) {
        mMenuButton[i].pNPane = mpLayout->findPane(cButtonPaneNames[i]);

        nw4r::lyt::Pane* pBound = mpLayout->findPane(cButtonBoundingNames[i]);
        RP_ASSERT(pBound != NULL);
        mMenuButton[i].pBPane = RPSysLayout::castToBounding(pBound);

        mMenuButton[i].pTxtPane = mpLayout->findTextBox(cButtonTextBoxNames[i]);
    }

    RP_ASSERT(mpTargetPane != NULL);

    RP_ASSERT(mMenuButton[cMenuButton_Top].pNPane != NULL);
    RP_ASSERT(mMenuButton[cMenuButton_Top].pBPane != NULL);
    RP_ASSERT(mMenuButton[cMenuButton_Top].pTxtPane != NULL);

    RP_ASSERT(mMenuButton[cMenuButton_Middle].pNPane != NULL);
    RP_ASSERT(mMenuButton[cMenuButton_Middle].pBPane != NULL);
    RP_ASSERT(mMenuButton[cMenuButton_Middle].pTxtPane != NULL);

    RP_ASSERT(mMenuButton[cMenuButton_Bottom].pNPane != NULL);
    RP_ASSERT(mMenuButton[cMenuButton_Bottom].pBPane != NULL);
    RP_ASSERT(mMenuButton[cMenuButton_Bottom].pTxtPane != NULL);

    mpAnmObjIn =
        mpLayout->createAnmObj(pHeap, mpAccessor, "pause_00_in_00.brlan");

    mpAnmObjOut =
        mpLayout->createAnmObj(pHeap, mpAccessor, "pause_00_out_00.brlan");

    mpAnmObjOut->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);

    for (s16 i = 0; i < cMenuButton_Max; i++) {
        for (s16 j = 0; j < cButtonAnm_Max; j++) {
            mMenuButton[i].pAnmObj[j] =
                mpLayout->createAnmObj(pHeap, mpAccessor, cButtonAnmNames[j]);

            mMenuButton[i].pAnmObj[j]->setPlayMode(
                RPSysFrameCtrl::cPlayMode_OneTime);
        }
    }

    void* pMessageData =
        RPSysResourceManager::GetMessageResource("common_message.bmg");
    RP_ASSERT(pMessageData != NULL);

    RPSysMessage* pMessage = new (pHeap) RPSysMessage(pMessageData, pHeap);
    RP_ASSERT(pMessage != NULL);

    for (s16 i = 0; i < cMenuButton_Max; i++) {
        mMenuButton[i].pTxtPane->setMessage(pMessage, messages[i].group,
                                            messages[i].index);
    }

    mpFrameCursor->LoadResource(pLocalArchive, pHeap);
}

/**
 * @brief Opens this menu
 */
void RPSysPauseMenu::init() {
    mIsDpdOnMenu = false;
    mIsKeyMenu = false;
    mIsKeyMode = true;
    mButtonTimer = 0;

    for (int i = 0; i < cMenuButton_Max; i++) {
        mMenuButton[i].anm = cButtonAnm_Off;
        mMenuButton[i].prevAnm = cButtonAnm_Off;
    }

    mDpdButton = cMenuButton_Top;
    mKeyButton = cMenuButton_Top;
    mSelectButton = cMenuButton_Top;

    mFlags = cFlag_In;
    mWaitTimer = mpAnmObjIn->getLength();

    mpLayout->unbindAnmObj(mpAnmObjIn);
    mpAnmObjIn->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
    mpAnmObjIn->play();
    RPSysLayout::bindAnmObjToPane(mpAnmObjIn, mpTargetPane);

    RPSysProjectLocal* pProjectLocal = RP_GET_INSTANCE(RPSysProjectLocal);

    if (pProjectLocal->getPackType() == //
        RPSysSceneCreator::cPackType_SportsPack) {

        mpBgPane->SetVisible(true);

    } else if (pProjectLocal->getPackType() ==
               RPSysSceneCreator::cPackType_PartyPack) {

        mpBgPane->SetVisible(false);
    }

    mIsNotInitCursor = true;
    mpFrameCursor->Reset();

    AllButtonOff();

    mpFrameCursor->SetVisible(false);
    CheckInput();
}

/**
 * @brief Updates this menu's state
 * @note Value returned is of @ref EResult
 */
u8 RPSysPauseMenu::update() {
    if (mIsNotInitCursor) {
        mIsNotInitCursor = false;
        RP_GET_INSTANCE(RPSysCursorDrawMgr)->startDpdCheck();

        RP_GET_INSTANCE(RPSysCursorDrawMgr)
            ->createPlayerCursor(
                static_cast<RPSysCursorDrawMgr::EPlayer>(mPausePlayer));
    }

    u8 result = cResult_None;

    if (mButtonTimer > 0) {
        mButtonTimer--;
    }

    switch (mFlags) {
    case cFlag_In: {
        if (mWaitTimer == 0) {
            mFlags = cFlag_Active;
            CheckInput();
            ChangeMenu();
            mpFrameCursor->SetVisible(mIsKeyMode);
        } else {
            mWaitTimer--;
        }
        break;
    }

    case cFlag_Active: {
        CalcInActive();
        break;
    }

    case cFlag_ButtonPush: {
        if (mWaitTimer == 0) {
            PushButtonEnd();
        } else {
            mWaitTimer--;
        }
        break;
    }

    case cFlag_Out: {
        if (mWaitTimer == 0) {
            result = mSelectButton;
            mWaitTimer = -1;
        } else if (mWaitTimer < 0) {
            result = mSelectButton;
        } else {
            mWaitTimer--;
        }
        break;
    }

    default: {
        break;
    }
    }

    mpLayout->calc();
    mpFrameCursor->SetPane(mMenuButton[mSelectButton].pBPane);
    mpFrameCursor->Calculate();

    return result;
}

/**
 * @brief Renders this menu's state
 */
void RPSysPauseMenu::draw() {
    if (!mIsNotInitCursor) {
        mpLayout->draw();
        mpFrameCursor->Draw();
    }
}

/**
 * @brief Tests whether the cursor is pointing at any button
 */
bool RPSysPauseMenu::IsDpdOnMenu() {
    EGG::Vector2f pos =
        RP_GET_INSTANCE(RPSysCursorDrawMgr)
            ->getPlayerCursorPos(
                static_cast<RPSysCursorDrawMgr::EPlayer>(mPausePlayer));

    for (u8 i = 0; i < cMenuButton_Max; i++) {
        if (mpLayout->isInsideBounding(mMenuButton[i].pBPane, pos)) {
            mDpdButton = i;
            return true;
        }
    }

    return false;
}

/**
 * @brief Tests whether the player has pressed any direction button
 */
bool RPSysPauseMenu::IsKeyMenu() {
    if (RP_GET_CORE_CTRL(mPausePlayer)->getCursorTrig() &
        (EGG::cCORE_BUTTON_UP | EGG::cCORE_FSSTICK_UP)) {

        // Why not just mSelectButton - 1?
        mKeyButton = (mSelectButton + cMenuButton_Max - 1) % cMenuButton_Max;
        return true;
    }

    if (RP_GET_CORE_CTRL(mPausePlayer)->getCursorTrig() &
        (EGG::cCORE_BUTTON_DOWN | EGG::cCORE_FSSTICK_DOWN)) {

        // Why not just mSelectButton + 1?
        mKeyButton = (mSelectButton + cMenuButton_Max + 1) % cMenuButton_Max;
        return true;
    }

    if (RP_GET_CORE_CTRL(mPausePlayer)->getCursorTrig() &
        (EGG::cCORE_BUTTON_LEFT | EGG::cCORE_FSSTICK_LEFT)) {

        return true;
    }

    if (RP_GET_CORE_CTRL(mPausePlayer)->getCursorTrig() &
        (EGG::cCORE_BUTTON_RIGHT | EGG::cCORE_FSSTICK_RIGHT)) {

        return true;
    }

    return false;
}

/**
 * @brief Updates this menu's active input type
 */
void RPSysPauseMenu::CheckInput() {
    mPrevIsDpdOnMenu = mIsDpdOnMenu;

    if (mButtonTimer == 0) {
        mIsDpdOnMenu = IsDpdOnMenu();
    } else {
        mIsDpdOnMenu = mPrevIsDpdOnMenu;
    }

    mIsKeyMenu = IsKeyMenu();
}

/**
 * @brief Begins animating the selected button
 */
void RPSysPauseMenu::PushButtonStart() {
    mFlags = cFlag_ButtonPush;
    ChangeButtonAnm(mSelectButton, cButtonAnm_Push);

    StartButtonSe(mSelectButton, mPausePlayer);
    mIsKeyMode = false;

    mWaitTimer =
        mMenuButton[mSelectButton].pAnmObj[cButtonAnm_Push]->getLength();
}

/**
 * @brief Updates this menu while waiting for a choice
 */
void RPSysPauseMenu::CalcInActive() {
    CheckInput();
    ChangeMenu();

    if (RP_GET_CORE_CTRL(mPausePlayer)->downTrigger(EGG::cCORE_BUTTON_A) &&
        !RP_GET_CORE_CTRL(mPausePlayer)->downTrigger(EGG::cCORE_BUTTON_PLUS)) {

        if (mIsDpdOnMenu || mIsKeyMode) {
            PushButtonStart();
        }
    }

    if (RP_GET_CORE_CTRL(mPausePlayer)->downTrigger(EGG::cCORE_BUTTON_PLUS)) {
        if (mSelectButton != cMenuButton_Top) {
            ChangeButtonAnm(mSelectButton, cButtonAnm_Off);
            mSelectButton = cMenuButton_Top;
        }

        PushButtonStart();
    }

    mpFrameCursor->SetPane(mMenuButton[mSelectButton].pBPane);
    mpFrameCursor->SetVisible(mIsKeyMode);
}

/**
 * @brief Finishes animating the selected button
 */
void RPSysPauseMenu::PushButtonEnd() {
    mFlags = cFlag_Out;

    RP_GET_INSTANCE(RPSysCursorDrawMgr)
        ->fadePlayerCursor(
            static_cast<RPSysCursorDrawMgr::EPlayer>(mPausePlayer));

    RP_GET_INSTANCE(RPSysCursorDrawMgr)->finishDpdCheck();

    if (mSelectButton != cMenuButton_Top &&
        RP_GET_INSTANCE(RPSysProjectLocal)->getPackType() ==
            RPSysSceneCreator::cPackType_SportsPack) {

        mWaitTimer = mpAnmObjOut->getLength();
    } else {
        mpLayout->unbindAnmObj(mpAnmObjOut);
        mpAnmObjOut->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
        mpAnmObjOut->play();

        RPSysLayout::bindAnmObjToPane(mpAnmObjOut, mpTargetPane);

        mWaitTimer = mpAnmObjOut->getLength();
    }

    AllButtonAdjust();
}

/**
 * @brief Changes the specified button's animation
 *
 * @param button Button index
 * @param anm Animation index
 */
void RPSysPauseMenu::ChangeButtonAnm(u8 button, u8 anm) {
    mpLayout->unbindAnmObj(mMenuButton[button].pAnmObj[anm]);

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
                                  mMenuButton[button].pNPane, true);

    mButtonTimer = mMenuButton[button].pAnmObj[anm]->getLength();
}

/**
 * @brief Updates this menu's selected button
 */
void RPSysPauseMenu::ChangeMenu() {
    for (int i = 0; i < cMenuButton_Max; i++) {
        mMenuButton[i].anm = cButtonAnm_Off;
    }

    if (mIsDpdOnMenu) {
        mSelectButton = mDpdButton;
        mMenuButton[mDpdButton].anm = cButtonAnm_On;

        if (mMenuButton[mSelectButton].prevAnm != cButtonAnm_On) {
            RP_GET_CORE_CTRL(mPausePlayer)
                ->rumble(RPSysCoreController::cRumblePattern_Cursor);

            RP_GET_INSTANCE(RPSndAudioMgr)
                ->startSystemSe("RP_COM_GAME_SE_PAUSE_Cursor_01");
        }

        mIsKeyMode = false;
    } else if (mIsKeyMenu) {
        if (mIsKeyMode) {
            if (mSelectButton != mKeyButton) {
                mSelectButton = mKeyButton;

                RP_GET_INSTANCE(RPSndAudioMgr)
                    ->startSystemSe("RP_COM_GAME_SE_PAUSE_Cursor_01");
            }
        } else {
            mIsKeyMode = true;

            RP_GET_INSTANCE(RPSndAudioMgr)
                ->startSystemSe("RP_COM_GAME_SE_PAUSE_Cursor_01");
        }
    }

    if (mIsKeyMode) {
        mMenuButton[mSelectButton].anm = cButtonAnm_On;
    }

    for (u8 i = 0; i < cMenuButton_Max; i++) {
        if (mMenuButton[i].prevAnm != mMenuButton[i].anm) {
            ChangeButtonAnm(i, mMenuButton[i].anm);
        }

        mMenuButton[i].prevAnm = mMenuButton[i].anm;
    }
}

/**
 * @brief Plays the specified button's sound effect
 *
 * @param button Button index
 * @param player Player index
 */
void RPSysPauseMenu::StartButtonSe(u8 button, u8 player) {
    switch (button) {
    case cMenuButton_Top: {
        RP_GET_INSTANCE(RPSndAudioMgr)
            ->startPauseSe("RP_COM_GAME_SE_PAUSE_KEY_A_01_CTSP",
                           "RP_COM_GAME_SE_PAUSE_KEY_A_01_TVSP", false, player);
        break;
    }

    case cMenuButton_Middle: {
        RP_GET_INSTANCE(RPSndAudioMgr)
            ->startPauseSe("RP_COM_GAME_SE_PAUSE_KEY_A_02_CTSP",
                           "RP_COM_GAME_SE_PAUSE_KEY_A_02_TVSP", false, player);

        RP_GET_INSTANCE(RPSndAudioMgr)->stopAllSoundOnPauseOff();
        break;
    }

    case cMenuButton_Bottom: {
        RP_GET_INSTANCE(RPSndAudioMgr)
            ->startPauseSe("RP_COM_GAME_SE_PAUSE_KEY_A_03_CTSP",
                           "RP_COM_GAME_SE_PAUSE_KEY_A_03_TVSP", false, player);

        RP_GET_INSTANCE(RPSndAudioMgr)->stopAllSoundOnPauseOff();
        break;
    }

    default: {
        break;
    }
    }
}

/**
 * @brief Forces all buttons to the end of their selection animations
 */
void RPSysPauseMenu::AllButtonAdjust() {
    for (u8 i = 0; i < cMenuButton_Max; i++) {
        u8 anm = i == mSelectButton ? cButtonAnm_On : cButtonAnm_Off;
        mMenuButton[i].anm = anm;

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
    }
}

/**
 * @brief Deselects all buttons
 */
void RPSysPauseMenu::AllButtonOff() {
    for (u8 i = 0; i < cMenuButton_Max; i++) {
        mMenuButton[i].anm = cButtonAnm_Off;
        mMenuButton[i].prevAnm = cButtonAnm_Off;

        mpLayout->unbindAnmObj(mMenuButton[i].pAnmObj[cButtonAnm_Off]);

        mMenuButton[i].pAnmObj[cButtonAnm_Off]->reset();
        mMenuButton[i].pAnmObj[cButtonAnm_Off]->setPlayMode(
            RPSysFrameCtrl::cPlayMode_Rewind);
        mMenuButton[i].pAnmObj[cButtonAnm_Off]->play();

        RPSysLayout::bindAnmObjToPane(mMenuButton[i].pAnmObj[cButtonAnm_Off],
                                      mMenuButton[i].pNPane);
    }
}

/**
 * @brief Constructor
 */
RPSysPauseMenu::RPSysPauseMenu() {
    mpAccessor = NULL;
    mpLayout = NULL;
    mpTargetPane = NULL;

    for (u8 i = 0; i < cMenuButton_Max; i++) {
        mMenuButton[i].reset();
    }

    mpFrameCursor = new RPUtlLytFrameCursor();
}

/**
 * @brief Destructor
 */
RPSysPauseMenu::~RPSysPauseMenu() {}
