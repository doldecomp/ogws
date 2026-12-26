#include <Pack/RPAssert.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <egg/core.h>

//! Shadow offset from the normal cursor effect
#define SHADOW_OFFSET 3.0f

/**
 * @brief Position way outside of the screen boundaries
 */
const EGG::Vector2f RPSysCursorDrawMgr::cOutOfScreenPos(0.0f, 12800.0f);

RP_SINGLETON_IMPL_EX(RPSysCursorDrawMgr);

/**
 * @brief Pushes the current controller parameter set to the stack
 */
void RPSysCursorDrawMgr::stackControllerSetting() {
    RPSysCoreController::pushDpdCtrlStackAll(true);
    RPSysCoreController::pushKPADParamStackAll();
}

/**
 * @brief Pops the top controller parameter set from the stack
 */
void RPSysCursorDrawMgr::popControllerSetting() {
    RPSysCoreController::popDpdCtrlStackAll();
    RPSysCoreController::popKPADParamStackAll();
}

/**
 * @brief Pushes a new DPD cursor configuration to the stack
 */
void RPSysCursorDrawMgr::startDpdCheck() {
    mActiveCursorIndex = -1;
    for (int i = 0; i < cPlayer_Max; i++) {
        mCursorIndex[i] = -1;
    }

    if (isDpdCheckEnable()) {
        for (int i = (cMaxNumFlagStack - 1) - 1; i >= 0; i--) {
            mCursorFlagStack[i + 1] = mCursorFlagStack[i];
        }
    }

    // Clear all other flags
    mCursorFlagStack[0] = 1 << cFlag_DpdCheckEnable;

    // Cursors draw in port priority
    for (int i = cPlayer_P4; i >= cPlayer_P1; i--) {
        createShadow(i);
        createBlur(i);
        createCursor(i);

        drawCursor(i, false, false);
    }

    for (int i = 0; i < cPlayer_Max; i++) {
        mCursorPos[i] = cOutOfScreenPos;
        mCursorHideTime[i] = mCursorHideTimeMax;
        updateCursor(i, i);
    }

    stackControllerSetting();
}

/**
 * @brief Pops the top DPD cursor configuration from the stack
 */
void RPSysCursorDrawMgr::finishDpdCheck() {
    // May need to create cursors from previous configuration
    if (mCursorFlagStack[1].onBit(cFlag_DpdCheckEnable)) {
        for (int i = 0; i < cMaxNumFlagStack - 1; i++) {
            mCursorFlagStack[i] = mCursorFlagStack[i + 1];
        }

        mCursorFlagStack[cMaxNumFlagStack - 1].makeAllZero();

        if (checkActiveCursorEnable()) {
            createActiveCursor();

        } else if (checkPlayerCursorEnable()) {
            for (int i = 0; i < cPlayer_Max; i++) {
                if (isPlayerCursorEnable(static_cast<EPlayer>(i))) {
                    createPlayerCursor(static_cast<EPlayer>(i));
                }
            }
        }

    } else {
        mCursorFlagStack[0].makeAllZero();

        for (int i = 0; i < cPlayer_Max; i++) {
            killCursor(i);
        }
    }

    popControllerSetting();
}

/**
 * @brief Creates the active (main player) cursor
 */
void RPSysCursorDrawMgr::createActiveCursor() {
    if (isDpdCheckEnable()) {
        mActiveCursorIndex =
            RPSysCoreController::getActiveController()->getPlayerNo();

        for (int i = 0; i < cPlayer_Max; i++) {
            mCursorIndex[i] = -1;
        }

        mCursorFlagStack[0].makeAllZero();
        mCursorFlagStack[0].setBit(cFlag_DpdCheckEnable);
        mCursorFlagStack[0].setBit(cFlag_ActiveCursorEnable);

        for (int i = 0; i < cPlayer_Max; i++) {
            mCursorPos[i] = cOutOfScreenPos;

            drawCursor(i, true, mActiveCursorIndex == i);
            updateCursor(i, i);
        }
    }
}

/**
 * @brief Fades away the active (main player) cursor
 */
void RPSysCursorDrawMgr::fadeActiveCursor() {
    if (isDpdCheckEnable()) {
        // Clear all other flags
        mCursorFlagStack[0] = 1 << cFlag_DpdCheckEnable;

        for (int i = 0; i < cPlayer_Max; i++) {
            drawCursor(i, false, false);
        }
    }
}

/**
 * @brief Gets the screen position of the active (main player) cursor
 */
const EGG::Vector2f& RPSysCursorDrawMgr::getActiveCursorPos() const {
    if (isDpdCheckEnable() && isActiveCursorEnable() &&
        mActiveCursorIndex >= 0) {

        return mCursorPos[mActiveCursorIndex];
    }

    return cOutOfScreenPos;
}

/**
 * @brief Gets the DPD valid flag of the active (main player) cursor
 */
s32 RPSysCursorDrawMgr::getActiveCursorValid() const {
    if (isDpdCheckEnable() && isActiveCursorEnable() &&
        mActiveCursorIndex >= 0) {

        return mCursorValid[mActiveCursorIndex];
    }

    return 0;
}

/**
 * @brief Gets the player index of the active (main player) cursor
 *
 * @return Player slot index, or -1 if no such cursor exists
 */
s32 RPSysCursorDrawMgr::getActiveCursorPlayer() const {
    if (isDpdCheckEnable() && isActiveCursorEnable()) {
        return RPSysCoreController::getActiveController()->getPlayerNo();
    }

    return -1;
}

/**
 * @brief Creates the cursor for the specified player
 *
 * @param player Player slot index
 */
void RPSysCursorDrawMgr::createPlayerCursor(EPlayer player) {
    RP_ASSERT(player >= cPlayer_P1 && player < cPlayer_Max);

    if (isDpdCheckEnable()) {
        mActiveCursorIndex = -1;
        mCursorIndex[player] = -1;

        RPSysPlayerMgr* pPlayerMgr = RP_GET_INSTANCE(RPSysPlayerMgr);

        if (player < pPlayerMgr->getPlayerNum()) {
            mCursorIndex[player] = pPlayerMgr->getChannel(player);
            mCursorFlagStack[0].setBit(cFlag_Player1CursorEnable + player);

            // Player cursors replace the active cursor
            mCursorFlagStack[0] = mCursorFlagStack[0] & cPlayerFlagMask;

            for (int i = 0; i < cPlayer_Max; i++) {
                mCursorPos[i] = cOutOfScreenPos;

                drawCursor(i, isPlayerCursorEnable(static_cast<EPlayer>(i)),
                           true);

                updateCursor(i, i);
            }
        }
    }
}

/**
 * @brief Fades away the specified player cursor
 *
 * @param player Player slot index
 */
void RPSysCursorDrawMgr::fadePlayerCursor(EPlayer player) {
    if (isDpdCheckEnable()) {
        mCursorFlagStack[0].resetBit(cFlag_Player1CursorEnable + player);
        mCursorFlagStack[0] = mCursorFlagStack[0] & cPlayerFlagMask;

        mCursorPos[player] = cOutOfScreenPos;
        drawCursor(player, false, false);
    }
}

/**
 * @brief Gets the position of the specified player cursor
 *
 * @param player Player slot index
 */
const EGG::Vector2f&
RPSysCursorDrawMgr::getPlayerCursorPos(EPlayer player) const {
    if (isDpdCheckEnable() && isPlayerCursorEnable(player) &&
        mCursorIndex[player] >= 0) {

        return mCursorPos[mCursorIndex[player]];
    }

    return cOutOfScreenPos;
}

/**
 * @brief Gets the controller channel used by the specified player cursor
 *
 * @param player Player slot index
 * @return Controller channel, or -1 if no such cursor exists
 */
s32 RPSysCursorDrawMgr::getPlayerCursorChannel(EPlayer player) const {
    if (isDpdCheckEnable() && isPlayerCursorEnable(player)) {
        return RP_GET_INSTANCE(RPSysPlayerMgr)->getChannel(player);
    }

    return -1;
}

/**
 * @brief Forces a player cursor to the specified screen position
 *
 * @param rPos New cursor position
 * @param player Player slot index
 * @param clearHorizon Whether to reset the cursor horizon to zero
 */
void RPSysCursorDrawMgr::setPlayerCursorPos(const EGG::Vector2f& rPos,
                                            EPlayer player, bool clearHorizon) {
    if (isDpdCheckEnable() && //
        isPlayerCursorEnable(player) && mCursorIndex[player] >= 0) {

        mCursorPos[mCursorIndex[player]] = rPos;

        if (clearHorizon) {
            mCursorHorizon[mCursorIndex[player]] = 0.0f;
        }
    }
}

/**
 * @brief Clears this manager's state
 */
void RPSysCursorDrawMgr::init() {
    for (int i = 0; i < cMaxNumFlagStack; i++) {
        mCursorFlagStack[i].makeAllZero();
    }

    mActiveCursorIndex = -1;
    for (int i = 0; i < cPlayer_Max; i++) {
        mCursorIndex[i] = -1;
    }

    for (int i = 0; i < cPlayer_Max; i++) {
        mCursorHideTime[i] = mCursorHideTimeMax;
    }

    for (int i = 0; i < cPlayer_Max; i++) {
        mCursorPos[i] = cOutOfScreenPos;

        killCursor(i);
    }
}

/**
 * @brief Performs pre-update logic for the active (main player) cursor
 */
void RPSysCursorDrawMgr::preUpdateActive() {
    // Hide active DPD cursor when buttons are pressed
    if (isActiveCursorEnable() && mActiveCursorIndex >= 0) {

        if (RP_GET_CORE_CTRL(mActiveCursorIndex)
                ->getCoreStatus()
                ->down(RPSysCoreController::cCursorButtons)) {

            mCursorHideTime[mActiveCursorIndex] = 0;
        }
    }
}

/**
 * @brief Performs pre-update logic for player cursors
 */
void RPSysCursorDrawMgr::preUpdatePlayer() {
    // Hide player DPD cursor(s) when buttons are pressed
    if (checkPlayerCursorEnable()) {
        s32 playerNum = RP_GET_INSTANCE(RPSysPlayerMgr)->getPlayerNum();

        for (int i = 0; i < playerNum; i++) {
            if (mCursorIndex[i] < 0 ||
                !isPlayerCursorEnable(static_cast<EPlayer>(i))) {

                continue;
            }

            if (RP_GET_CORE_CTRL(mCursorIndex[i])
                    ->getCoreStatus()
                    ->down(RPSysCoreController::cCursorButtons)) {

                mCursorHideTime[mCursorIndex[i]] = 0;
            }
        }
    }
}

/**
 * @brief Gets the number of remotes to poll for cursor data
 */
s32 RPSysCursorDrawMgr::getRemoteNum() const {
    int remoteNum = RP_GET_INSTANCE(RPSysPlayerMgr)->getRemoteNum();

    if (remoteNum == 0) {
        remoteNum = RP_PARTY_MAX_PLAYERS;

        if (RP_GET_INSTANCE(RPSysProjectLocal)->getPackType() ==
            RPSysSceneCreator::cPackType_SportsPack) {

            remoteNum = RP_SPORTS_MAX_PLAYERS;
        }
    }

    return remoteNum;
}

/**
 * @brief Hides player cursors whose controller is not supported
 */
void RPSysCursorDrawMgr::checkPlayerCursorDevice() {
    // Hide player cursors if the device is not supported
    if (checkPlayerCursorEnable()) {
        s32 playerNum = RP_GET_INSTANCE(RPSysPlayerMgr)->getPlayerNum();

        for (int i = 0; i < playerNum; i++) {
            mCursorIndex[i] = RP_GET_INSTANCE(RPSysPlayerMgr)->getChannel(i);

            if (RP_GET_CORE_CTRL(mCursorIndex[i])->isCoreBaseDevice()) {
                continue;
            }

            mCursorPos[mCursorIndex[i]] = cOutOfScreenPos;
        }
    }
}

/**
 * @brief Performs logic that must occur before the scene is updated
 */
void RPSysCursorDrawMgr::preUpdate() {
    if (!isDpdCheckEnable()) {
        return;
    }

    s32 remoteNum = getRemoteNum();

    // Hide active cursor if the device is not supported
    if (isActiveCursorEnable()) {
        if (RPSysCoreController::getActiveController()->isCoreBaseDevice()) {
            mActiveCursorIndex =
                RPSysCoreController::getActiveController()->getPlayerNo();

        } else if (mActiveCursorIndex >= 0) {
            mCursorPos[mActiveCursorIndex] = cOutOfScreenPos;
        }
    }

    checkPlayerCursorDevice();

    RPGrpView* pCursorView = RPGrpRenderer::GetCurrent() //
                                 ->GetView(RPGrpViewDefine::cViewID_System2D);

    if (pCursorView != NULL) {
        RPGrpScreen* pScreen = pCursorView->GetScreen();

        if (pScreen != NULL) {
            preUpdateActive();
            preUpdatePlayer();

            // Poll latest cursor state
            for (int i = 0; i < remoteNum; i++) {
                // Hidden cursor(s) wait to wake-up
                if (mCursorHideTime[i] < mCursorHideTimeMax) {
                    updateUnusedController(i);
                }
                // Process valid cursor
                else {
                    EGG::CoreStatus status =
                        *RP_GET_CORE_CTRL(i)->getCoreStatus();

                    mCursorValid[i] = status.getDPDValidFlag();

                    if (mCursorValid[i] > 0 &&
                        RP_GET_CORE_CTRL(i)->isCoreBaseDevice()) {

                        EGG::Vector2f pos = status.getDpdPos();
                        pos.x = EGG::Mathf::clamp2(pos.x, -1.0f, 1.0f);
                        pos.y = EGG::Mathf::clamp2(pos.y, -1.0f, 1.0f);

                        pScreen->ConvertFromNormalCC(
                            pos.x, -pos.y, &mCursorPos[i].x, &mCursorPos[i].y);

                        EGG::Vector2f hori = status.getHorizon();
                        mCursorHorizon[i] = EGG::Mathf::atan2(hori.y, hori.x);
                    } else {
                        mCursorPos[i] = cOutOfScreenPos;
                    }
                }
            }
        }
    }
}

/**
 * @brief Performs logic that must occur after the scene is updated
 */
void RPSysCursorDrawMgr::postUpdate() {
    if (isDpdCheckEnable()) {
        postUpdateActive();
        postUpdatePlayer();
    }
}

/**
 * @brief Performs post-update logic for the active (main player) cursor
 */
void RPSysCursorDrawMgr::postUpdateActive() {
    if (mCursorFlagStack[0] & 1 << cFlag_ActiveCursorEnable) {
        int playerNum = RP_MAX_PLAYERS;

        if (RP_GET_INSTANCE(RPSysProjectLocal)->getPackType() ==
            RPSysSceneCreator::cPackType_PartyPack) {

            playerNum = RP_PARTY_MAX_PLAYERS;
        }

        if (mCursorFlagStack[0] & 1 << cFlag_ActiveCursorEnable) {
            for (int i = 0; i < playerNum; i++) {
                updateCursor(i, i);
            }
        }
    }
}

/**
 * @brief Performs post-update logic for player cursors
 */
void RPSysCursorDrawMgr::postUpdatePlayer() {
    if (!checkPlayerCursorEnable()) {
        return;
    }

    s32 playerNum = RP_GET_INSTANCE(RPSysPlayerMgr)->getPlayerNum();

    // @bug Undefined behavior
#if defined(BUG_FIX)
    bool update[cPlayer_Max] = {};
#else
    bool update[cPlayer_Max];
#endif

    for (int i = 0; i < playerNum; i++) {
        update[i] = true;
    }

    for (int i = 0; i < playerNum; i++) {
        if (mCursorIndex[i] < 0) {
            continue;
        }

        if (!update[mCursorIndex[i]]) {
            continue;
        }

        if (!isPlayerCursorEnable(static_cast<EPlayer>(i))) {
            continue;
        }

        update[mCursorIndex[i]] = false;
        updateCursor(i, mCursorIndex[i]);
    }

    for (int i = 0; i < playerNum; i++) {
        if (mCursorIndex[i] < 0) {
            continue;
        }

        if (!update[mCursorIndex[i]]) {
            continue;
        }

        update[mCursorIndex[i]] = false;
        updateCursor(i, mCursorIndex[i]);
    }
}

/**
 * @brief Updates the state of an unused cursor
 *
 * @param idx Controller index
 */
void RPSysCursorDrawMgr::updateUnusedController(int idx) {
    mCursorValid[idx] = 0;
    mCursorPos[idx] = cOutOfScreenPos;

    mCursorHideTime[idx] += RP_GET_INSTANCE(RPSysSystem)->getFrameRate();
}

/**
 * @brief Creates the cursor effect of the specified cursor
 *
 * @param idx Cursor index
 */
void RPSysCursorDrawMgr::createCursor(int idx) {
    RP_ASSERT(0 <= idx && idx < cPlayer_Max);
    mpCursorEffect[idx]->create();
}

/**
 * @brief Creates the blur effect of the specified cursor
 *
 * @param idx Cursor index
 */
void RPSysCursorDrawMgr::createBlur(int idx) {
    RP_ASSERT(0 <= idx && idx < cPlayer_Max);
    mpBlurEffect[idx]->create();
}

/**
 * @brief Creates the shadow effect of the specified cursor
 *
 * @param idx Cursor index
 */
void RPSysCursorDrawMgr::createShadow(int idx) {
    RP_ASSERT(0 <= idx && idx < cPlayer_Max);
    mpShadowEffect[idx]->create();
}

/**
 * @brief Kills all effects of the specified cursor
 *
 * @param idx Cursor index
 */
void RPSysCursorDrawMgr::killCursor(int idx) {
    RP_ASSERT(0 <= idx && idx < cPlayer_Max);

    mpShadowEffect[idx]->forceKill();
    mpBlurEffect[idx]->forceKill();
    mpCursorEffect[idx]->forceKill();
}

/**
 * @brief Configures the effect draw settings of the specified cursor
 *
 * @param idx Cursor index
 * @param visible Whether the cursor should be visible
 * @param enabled Whether the cursor should be enabled (not faded)
 */
void RPSysCursorDrawMgr::drawCursor(s32 idx, bool visible, bool enabled) {
    RP_ASSERT(idx >= 0 && idx < cPlayer_Max);

    if (visible) {
        if (enabled) {
            mpCursorEffect[idx]->setColor(255, 255, 255, 255);
            mpCursorEffect[idx]->setDisableDraw(false);
            mpBlurEffect[idx]->setDisableDraw(false);
            mpShadowEffect[idx]->setDisableDraw(false);
        } else {
            mpCursorEffect[idx]->setColor(255, 255, 255, mDisabledAlpha);
            mpCursorEffect[idx]->setDisableDraw(false);

            mpBlurEffect[idx]->setDisableDraw(true);
            mpShadowEffect[idx]->setDisableDraw(true);
        }
    } else {
        mpCursorEffect[idx]->setDisableDraw(true);
        mpBlurEffect[idx]->setDisableDraw(true);
        mpShadowEffect[idx]->setDisableDraw(true);
    }
}

/**
 * @brief Updates the specified cursor to match the latest DPD data
 *
 * @param idx Cursor index
 * @param player Player index
 */
void RPSysCursorDrawMgr::updateCursor(s32 idx, s32 player) {
    RP_ASSERT(idx >= 0 && idx < cPlayer_Max);
    RP_ASSERT(player >= cPlayer_P1 && player < cPlayer_Max);

    EGG::Vector3f cursorPos(  //
        mCursorPos[player].x, //
        mCursorPos[player].y, //
        0.0f                  //
    );

    EGG::Vector3f shadowPos(         //
        cursorPos.x + SHADOW_OFFSET, //
        cursorPos.y - SHADOW_OFFSET, //
        0.0f                         //
    );

    EGG::Vector3f cursorRot(   //
        0.0f,                  //
        0.0f,                  //
        mCursorHorizon[player] //
    );

    mpCursorEffect[idx]->setPos(cursorPos);
    mpCursorEffect[idx]->setParticleRotate(cursorRot);
    mpCursorEffect[idx]->update();

    mpBlurEffect[idx]->setPos(cursorPos);
    mpBlurEffect[idx]->setParticleRotate(cursorRot);
    mpBlurEffect[idx]->update();

    mpShadowEffect[idx]->setPos(shadowPos);
    mpShadowEffect[idx]->setParticleRotate(cursorRot);
    mpShadowEffect[idx]->update();
}

/**
 * @brief Constructor
 *
 * @param pHeap Parent heap
 */
RPSysCursorDrawMgr::RPSysCursorDrawMgr(EGG::Heap* pHeap)
    : IRPSysHostIOSocket("Cursor Manager"), mpParentHeap(pHeap) {

    for (int i = 0; i < cMaxNumFlagStack; i++) {
        mCursorFlagStack[i].makeAllZero();
    }

    mActiveCursorIndex = -1;
    for (int i = 0; i < cPlayer_Max; i++) {
        mCursorIndex[i] = -1;
    }

    mCursorHideTimeMax = cDefaultMaxHideTime;
    for (int i = 0; i < cPlayer_Max; i++) {
        mCursorHideTime[i] = mCursorHideTimeMax;
    }

    mDisabledAlpha = cDefaultDisabledAlpha;

    const char* pNormalNames[cPlayer_Max][2] = {
        // clang-format off
        "def_cursor_normal_1p",
        "def_cursor_normal_1p_n",

        "def_cursor_normal_2p",
        "def_cursor_normal_2p_n",

        "def_cursor_normal_3p",
        "def_cursor_normal_3p_n",

        "def_cursor_normal_4p",
        "def_cursor_normal_4p_n",
        // clang-format on
    };

    const char* pBlurNames[cPlayer_Max] = {
        "def_cursor_normal_1p_blur",
        "def_cursor_normal_2p_blur",
        "def_cursor_normal_3p_blur",
        "def_cursor_normal_4p_blur",
    };

    // Wii Sports uses the _n ("neon"?) version
    int cursorType = 0;
    if (RP_GET_INSTANCE(RPSysProjectLocal)->getPackType() ==
        RPSysSceneCreator::cPackType_SportsPack) {

        cursorType = 1;
    }

    for (int i = 0; i < cPlayer_Max; i++) {
        mCursorValid[i] = 0;
        mCursorPos[i] = cOutOfScreenPos;

        mpCursorEffect[i] = new (pHeap) RPSysEffect( //
            pNormalNames[i][cursorType],             //
            RPSysEffectDefine::cDrawSceneID_Cursor,  //
            RPSysEffectMgr::cCreatorType_Cursor);

        RP_ASSERT(mpCursorEffect[i] != NULL);

        mpBlurEffect[i] = new (pHeap) RPSysEffect(  //
            pBlurNames[i],                          //
            RPSysEffectDefine::cDrawSceneID_Cursor, //
            RPSysEffectMgr::cCreatorType_Cursor);

        RP_ASSERT(mpBlurEffect[i] != NULL);

        mpShadowEffect[i] = new (pHeap) RPSysEffect( //
            "def_cursor_normal_sd",                  //
            RPSysEffectDefine::cDrawSceneID_Cursor,  //
            RPSysEffectMgr::cCreatorType_Cursor);

        RP_ASSERT(mpShadowEffect[i] != NULL);
    }
}

/**
 * @brief Destructor
 */
RPSysCursorDrawMgr::~RPSysCursorDrawMgr() {}
