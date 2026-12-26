#include <Pack/RPAssert.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSingleton.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSystem.h>

#include <egg/core.h>

#include <nw4r/lyt.h>
#include <nw4r/math.h>

#include <cwchar>

RP_SINGLETON_IMPL_EX(RPSysMessageWinMgr);

/**
 * @brief Configures the message window
 *
 * @param color Window color
 * @param position Window position
 */
void RPSysMessageWinMgr::setWindow(EColor color, EPosition position) {
    RP_ASSERT(color < cColor_Max);
    RP_ASSERT(position < cPosition_Max);

    mFlags.makeAllZero();
    mColor = color;
    mPosition = position;
}

/**
 * @brief Sets the window's message
 * @details If text is already displayed, it fades into the new message
 *
 * @param pMessage Message holder
 * @param group Message group ID
 * @param idx Message index
 * @return Success
 */
bool RPSysMessageWinMgr::setMessage(RPSysMessage* pMessage, u32 group,
                                    u32 idx) {
    RP_ASSERT(pMessage != NULL);

    if (mFlags.offBit(cFlag_Disp)) {
        mDisplayTime = 0;
        mFadeTimer = 0;
        mMessage.set(pMessage, group, idx);
        mNextMessage.clear();
        return true;
    }

    if (mFlags.onBit(cFlag_Idle)) {
        mFlags.resetBit(cFlag_Idle);
        mFlags.setBit(cFlag_TextOutWait);

        mDisplayTime = 0;
        mFadeTimer = 0;
        mNextMessage.set(pMessage, group, idx);
        return true;
    }

    return false;
}

/**
 * @brief Starts the window's opening animation
 *
 * @param showAButton Whether to show the A button
 * @param displayTime Window display time, in frames (zero to stay open)
 * @return Success
 */
bool RPSysMessageWinMgr::startFadeIn(bool showAButton, u16 displayTime) {
    if (mFlags.isZero()) {
        mFlags = mFlags | 1 << cFlag_Disp | 1 << cFlag_FadeIn;
        mIsShowAButton = showAButton;

        mpLayout[mColor]->unbindAllAnmObj();
        mpLayout[mColor]->bindAnmObj(mpAnmObj[mColor][cAnm_FadeIn]);
        mpAnmObj[mColor][cAnm_FadeIn]->play();

        mDisplayTime = displayTime;
        mDisplayTimer = 0;

        nw4r::math::VEC3 position =
            mpNullPane[mColor][mPosition]->GetTranslate();

        mpTargetPane[mColor]->SetTranslate(position);

        if (mIsShowAButton) {
            nw4r::lyt::Pane* pPane =
                mpLayout[mColor]->findPane("N_ABuPosition_00");
            RP_ASSERT(pPane != NULL);

            mpAButton->startFadeIn(pPane, 0.0f, 0.0f);
        }

        mWaitTimer = 0;
        return true;
    }

    return false;
}

/**
 * @brief Starts the window's closing animation
 *
 * @return Success
 */
bool RPSysMessageWinMgr::startFadeOut() {
    if (mFlags.onBit(cFlag_Disp)) {
        if (mFlags.onBit(cFlag_Idle)) {
            mFlags.makeAllZero();
            mFlags.setBit(cFlag_Disp);
            mFlags.setBit(cFlag_FadeOutWait);
            return true;
        }

        if (!mIsShowAButton) {
            mDisplayTime = 1;
            return true;
        }
    }

    return false;
}

/**
 * @brief Changes the window to its next message
 */
void RPSysMessageWinMgr::changeNextMessage() {
    mFadeTimer = 0;

    mFlags.resetBit(cFlag_TextOut);
    mFlags.setBit(cFlag_TextIn);

    // ???
    mText[0] = L'\0';

    // @bug Unsafe string operations
#if defined(BUG_FIX)
    std::wcsncpy(mText, mNextText, cTextBufferSize - 1);
    mText[cTextBufferSize - 1] = L'\0';
#else
    std::wcscpy(mText, mNextText);
#endif

    mNextText[0] = L'\0';

    mMessage = mNextMessage;
    mNextMessage.clear();
}

/**
 * @brief Loads the assets required by the message window
 */
void RPSysMessageWinMgr::createMessageWindow() {
    if (mpAccessor != NULL) {
        return;
    }

    EGG::Heap* pHeap = RP_GET_INSTANCE(RPSysSystem)->getResourceHeap();

    mpAccessor = RPSysLytResAccessor::create(pHeap);
    RP_ASSERT(mpAccessor != NULL);

    EGG::Archive* pLocalArchive =
        RP_GET_INSTANCE(RPSysResourceManager)->GetStaticLocalArchive();
    RP_ASSERT(pLocalArchive != NULL);

    void* pLayoutArchive = RPSysResourceManager::GetFileFromArchive(
        pLocalArchive, "messageWindow.arc");

    mpAccessor->mountArchive(pLayoutArchive);

    mpLayout[cColor_Black] =
        RPSysLayout::create(pHeap, mpAccessor, "messageWindowB_00.brlyt");
    mpLayout[cColor_White] =
        RPSysLayout::create(pHeap, mpAccessor, "messageWindowW_00.brlyt");

    RP_ASSERT(mpLayout[cColor_Black] != NULL);
    RP_ASSERT(mpLayout[cColor_White] != NULL);

    mpAnmObj[cColor_Black][cAnm_FadeIn] = mpLayout[cColor_Black]->createAnmObj(
        pHeap, mpAccessor, "messageWindowB_00_in_00.brlan");
    mpAnmObj[cColor_Black][cAnm_FadeOut] = mpLayout[cColor_Black]->createAnmObj(
        pHeap, mpAccessor, "messageWindowB_00_out_00.brlan");
    mpAnmObj[cColor_White][cAnm_FadeIn] = mpLayout[cColor_White]->createAnmObj(
        pHeap, mpAccessor, "messageWindowW_00_in_00.brlan");
    mpAnmObj[cColor_White][cAnm_FadeOut] = mpLayout[cColor_White]->createAnmObj(
        pHeap, mpAccessor, "messageWindowW_00_out_00.brlan");

    RP_ASSERT(mpAnmObj[cColor_Black][cAnm_FadeIn] != NULL);
    RP_ASSERT(mpAnmObj[cColor_Black][cAnm_FadeOut] != NULL);
    RP_ASSERT(mpAnmObj[cColor_White][cAnm_FadeIn] != NULL);
    RP_ASSERT(mpAnmObj[cColor_White][cAnm_FadeOut] != NULL);

    mpLayout[cColor_Black]->bindAnmObj(mpAnmObj[cColor_Black][cAnm_FadeIn]);
    mpLayout[cColor_White]->bindAnmObj(mpAnmObj[cColor_White][cAnm_FadeIn]);

    for (int i = 0; i < cColor_Max; i++) {
        mpTargetPane[i] = mpLayout[i]->findPane("N_texWind_00");
        RP_ASSERT(mpTargetPane[i] != NULL);

        mpNullPane[i][cPosition_Up] = //
            mpLayout[i]->findPane("N_twPosition_00");
        RP_ASSERT(mpNullPane[i][cPosition_Up] != NULL);

        mpNullPane[i][cPosition_Center] = //
            mpLayout[i]->findPane("N_twPosition_01");
        RP_ASSERT(mpNullPane[i][cPosition_Center] != NULL);

        mpNullPane[i][cPosition_Down] = //
            mpLayout[i]->findPane("N_twPosition_02");
        RP_ASSERT(mpNullPane[i][cPosition_Down] != NULL);

        mpTextBox[i] = mpLayout[i]->findTextBox("T_message_00");
        RP_ASSERT(mpTextBox[i] != NULL);

        mTextAlpha[i] = mpTextBox[i]->getFontAlpha();
    }

    mpAButton->LoadResource(pLocalArchive, pHeap);
}

/**
 * @brief Initializes this manager's state
 */
void RPSysMessageWinMgr::init() {
    mFlags.makeAllZero();
    mColor = cColor_Black;
    mPosition = cPosition_Center;

    mDisplayTime = 0;
    mDisplayTimer = 0;

    unk5C = 120;

    mWaitTimer = 0;
    mFadeTimer = 0;

    mText[0] = L'\0';
    mNextText[0] = L'\0';

    mMessage.clear();
    mNextMessage.clear();

    mIsShowAButton = true;

    if (mpAccessor != NULL) {
        for (int i = 0; i < cColor_Max; i++) {
            mpLayout[i]->unbindAllAnmObj();
            mpLayout[i]->bindAnmObj(mpAnmObj[i][cAnm_FadeIn]);
            mpAnmObj[i][cAnm_FadeIn]->play();
            mpAnmObj[i][cAnm_FadeIn]->stop();
        }

        mpAButton->Reset();
    }
}

/**
 * @brief Updates this manager's state
 */
void RPSysMessageWinMgr::update() {
    if (mFlags.offBit(cFlag_Disp)) {
        return;
    }

    if (mpAccessor == NULL) {
        return;
    }

    if (mFlags.onBit(cFlag_FadeIn)) {
        if (mpAnmObj[mColor][cAnm_FadeIn]->isFinished()) {
            if (mIsShowAButton) {
                if (mpAButton->isDisp()) {
                    mFlags.resetBit(cFlag_FadeIn);
                    mFlags.setBit(cFlag_Idle);
                }
            } else {
                mFlags.resetBit(cFlag_FadeIn);
                mFlags.setBit(cFlag_Idle);
            }
        }

    } else if (mFlags.onBit(cFlag_FadeOut)) {
        if (mpAnmObj[mColor][cAnm_FadeOut]->isFinished()) {
            if (mIsShowAButton) {
                if (mpAButton->isIdle()) {
                    mFlags.makeAllZero();
                }
            } else {
                mFlags.makeAllZero();
            }
        }

    } else if (mFlags.onBit(cFlag_TextIn)) {
        f32 fadeRate =
            static_cast<f32>(mFadeTimer) / static_cast<f32>(cMaxFadeTimer);

        mpTextBox[mColor]->setFontAlpha(fadeRate * mTextAlpha[mColor]);
        mFadeTimer += RP_GET_INSTANCE(RPSysSystem)->getFrameRate();

        if (mFadeTimer > cMaxFadeTimer) {
            mFadeTimer = cMaxFadeTimer;

            if (mIsShowAButton) {
                if (mpAButton->isDisp()) {
                    mFadeTimer = 0;

                    mFlags.resetBit(cFlag_TextIn);
                    mFlags.setBit(cFlag_Idle);
                }
            } else {
                mFadeTimer = 0;
                mFlags.resetBit(cFlag_TextIn);
                mFlags.setBit(cFlag_Idle);
            }
        }

    } else if (mFlags.onBit(cFlag_TextOut)) {
        f32 fadeRate = static_cast<f32>(cMaxFadeTimer - mFadeTimer) /
                       static_cast<f32>(cMaxFadeTimer);

        mpTextBox[mColor]->setFontAlpha(fadeRate * mTextAlpha[mColor]);
        mFadeTimer += RP_GET_INSTANCE(RPSysSystem)->getFrameRate();

        if (mFadeTimer > cMaxFadeTimer) {
            mFadeTimer = cMaxFadeTimer;

            if (mIsShowAButton) {
                if (mpAButton->isIdle()) {
                    changeNextMessage();

                    nw4r::lyt::Pane* pPane =
                        mpLayout[mColor]->findPane("N_ABuPosition_00");
                    RP_ASSERT(pPane != NULL);

                    mpAButton->startFadeIn(pPane, 0.0f, 0.0f);
                }
            } else {
                changeNextMessage();
            }
        }

    } else if (mFlags.onBit(cFlag_TextOutWait)) {
        mWaitTimer += RP_GET_INSTANCE(RPSysSystem)->getFrameRate();

        if (mWaitTimer > cMaxWaitTimer) {
            mWaitTimer = 0;

            mFlags.resetBit(cFlag_TextOutWait);
            mFlags.setBit(cFlag_TextOut);

            if (mIsShowAButton) {
                mpAButton->startFadeOut();
            }
        }

    } else if (mFlags.onBit(cFlag_FadeOutWait)) {
        mWaitTimer += RP_GET_INSTANCE(RPSysSystem)->getFrameRate();

        if (mWaitTimer > cMaxWaitTimer) {
            mWaitTimer = 0;

            mFlags.resetBit(cFlag_FadeOutWait);
            mFlags.setBit(cFlag_FadeOut);

            mpLayout[mColor]->unbindAllAnmObj();
            mpLayout[mColor]->bindAnmObj(mpAnmObj[mColor][cAnm_FadeOut]);
            mpAnmObj[mColor][cAnm_FadeOut]->play();

            if (mIsShowAButton) {
                mpAButton->startFadeOut();
            }
        }

    } else if (!mIsShowAButton && mDisplayTime > 0) {
        mDisplayTimer += RP_GET_INSTANCE(RPSysSystem)->getFrameRate();

        if (mDisplayTimer > mDisplayTime && startFadeOut()) {
            mDisplayTimer = 0;
        }
    }

    if (mText[0] != L'\0') {
        mpTextBox[mColor]->setText(mText);
    }

    if (mMessage.pMessage != NULL) {
        mpTextBox[mColor]->setMessage(mMessage.pMessage, mMessage.group,
                                      mMessage.idx);
    }

    mpLayout[mColor]->calc();
    mpAButton->Calculate();
}

/**
 * @brief Renders this manager's state
 */
void RPSysMessageWinMgr::draw() {
    if (mFlags.onBit(cFlag_Disp) && mpAccessor != NULL) {
        mpLayout[mColor]->draw();
        mpAButton->Draw();
    }
}

/**
 * @brief Constructor
 *
 * @param pHeap Parent heap
 */
RPSysMessageWinMgr::RPSysMessageWinMgr(EGG::Heap* pHeap) : mpParentHeap(pHeap) {
    init();

    mpAccessor = NULL;

    for (int i = 0; i < cColor_Max; i++) {
        mpLayout[i] = NULL;

        for (int j = 0; j < cAnm_Max; j++) {
            mpAnmObj[i][j] = NULL;
        }

        mpTargetPane[i] = NULL;

        for (int j = 0; j < cPosition_Max; j++) {
            mpNullPane[i][j] = NULL;
        }

        mpTextBox[i] = NULL;
        mTextAlpha[i] = 0;
    }

    mpAButton = new (pHeap) RPSportsLytAButton();
    RP_ASSERT(mpAButton != NULL);
}

/**
 * @brief Destructor
 */
RPSysMessageWinMgr::~RPSysMessageWinMgr() {}
