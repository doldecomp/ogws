#ifndef RP_KERNEL_SYSTEM_WINDOW_MGR_H
#define RP_KERNEL_SYSTEM_WINDOW_MGR_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPSingleton.h>

#include <egg/core.h>
#include <egg/math.h>

#include <nw4r/lyt.h>

//! @addtogroup rp_kernel
//! @{

// Forward declarations
class RPSysLytBounding;
class RPSysLytResAccessor;
class RPSysLytTextBox;
class RPSysMessage;
class RPUtlLytFrameCursor;

/**
 * @brief System window manager
 */
class RPSysSystemWinMgr {
    RP_SINGLETON_DECL_EX(RPSysSystemWinMgr);

public:
    /**
     * @brief Message text alignment
     */
    enum E_ALIGN {
        ALIGN_CENTER,
        ALIGN_LEFT,

        ALIGN_MAX
    };

    /**
     * @brief Menu button
     */
    enum E_BUTTON {
        BUTTON_LEFT,
        BUTTON_RIGHT,

        BUTTON_MAX
    };

    /**
     * @brief Window type
     */
    enum E_WINDOW_TYPE {
        E_WINDOW_TYPE_TEXT,
        E_WINDOW_TYPE_ERROR,
    };

    /**
     * @brief Window result
     */
    enum E_RESULT {
        RESULT_NONE,
        RESULT_WAIT,     //!< Window is still open
        RESULT_YES,      //!< User selected "Yes"
        RESULT_NO,       //!< User selected "No"
        RESULT_LEFT,     //!< User selected the left button (custom text)
        RESULT_RIGHT,    //!< User selected the right button (custom text)
        RESULT_CONTINUE, //!< User closed the window
    };

    /**
     * @brief Button sound effect
     */
    enum ESound {
        ESound_Decide, //!< "Decide" sound
        ESound_Back,   //!< "Back" sound
    };

public:
    /**
     * @brief Opens the window
     *
     * @param type Window type
     * @param group Message group ID
     * @param pMessage Message holder (optional)
     * @param argc Number of arguments
     * @param ... Message format arguments
     */
    void setSystemWindow(E_WINDOW_TYPE type, u32 group, RPSysMessage* pMessage,
                         int argc, ...);

    /**
     * @brief Sets the message text alignment
     *
     * @param align Text alignment
     */
    void setAlign(E_ALIGN align);

    /**
     * @brief Closes the window
     */
    void startFadeOut();

    /**
     * @brief Creates the cursors which control the window
     */
    void setPlayerActive();

    /**
     * @brief Resets the state which is specific to the current window
     */
    void ResetWindow();

    /**
     * @brief Loads the system window's resources
     */
    void createSystemWindow();

    /**
     * @brief Resets the window's state
     */
    void reset();

    /**
     * @brief Updates the window's state
     */
    void update();

    /**
     * @brief Draws the window
     */
    void draw();

    /**
     * @brief Lets the active (main player) cursor control the window
     *
     * @return Success
     */
    bool setCursors();

    /**
     * @brief Lets only the specified player control the window
     *
     * @param player Player slot index
     * @return Success
     */
    bool setPlayerSeparate(RPSysCursorDrawMgr::EPlayer player);

    /**
     * @brief Tests whether the window is open
     */
    bool isActive() const {
        return mStatus != EStatus_None;
    }

    /**
     * @brief Sets the button which is selected when the window opens
     *
     * @param button Button kind
     */
    void setDefaultCursor(E_BUTTON button) {
        mNextButton = button;
        mSelectButton = button;

        mPointButton[0] = button;
        mPointButton[1] = button;
        mPointButton[2] = button;
        mPointButton[3] = button;
    }

    /**
     * @brief Sets the sound effect of the specified button
     *
     * @param button Button kind
     * @param back Whether to use the "back" sound instead of the "decide" sound
     */
    void setButtonSE(E_BUTTON button, bool back) {
        mButtonSE[button] = back;
    }

    /**
     * @brief Sets how long the window ignores input after opening
     *
     * @param frame Wait duration, in frames
     */
    void setWaitFrame(u16 frame) {
        mWaitFrame = frame;
    }

    /**
     * @brief Gets the window's result
     */
    E_RESULT getResult() {
        return mResult;
    }

private:
    /**
     * @brief Window status
     */
    enum EStatus {
        EStatus_None,       //!< Window is closed
        EStatus_FadeIn,     //!< Window is opening
        EStatus_Wait,       //!< Window is ignoring input
        EStatus_Active,     //!< Window is accepting input
        EStatus_ButtonPush, //!< Button was pushed
        EStatus_FadeOut,    //!< Window is closing
    };

    /**
     * @brief Choice type
     * @details This value is an attribute of the window's message.
     */
    enum EChoiceType {
        EChoiceType_AnyButton = 0, //!< Press the A button to continue
        EChoiceType_Custom = 2,    //!< Two buttons with custom text
        EChoiceType_BigText = 888, //!< Large text without any input
        EChoiceType_NoYes = 998,   //!< "No" and "Yes" buttons
        EChoiceType_YesNo = 999,   //!< "Yes" and "No" buttons
    };

    /**
     * @brief Menu button animation
     */
    enum EButtonAnm {
        EButtonAnm_Off,  //!< Button is deselected
        EButtonAnm_On,   //!< Button is selected
        EButtonAnm_Push, //!< Button is pushed

        EButtonAnm_Max
    };

    /**
     * @brief "Any button" animation
     */
    enum EAnyButtonAnm {
        EAnyButtonAnm_In,    //!< Button appears
        EAnyButtonAnm_Blink, //!< Button is blinking

        EAnyButtonAnm_Max
    };

    /**
     * @brief Button information
     */
    struct ButtonInfo {
        nw4r::lyt::Pane* pNPane;                 // at 0x0
        RPSysLytBounding* pBPane;                // at 0x4
        RPSysLytTextBox* pTxtPane;               // at 0x8
        RPSysLytAnmObj* pAnmObj[EButtonAnm_Max]; // at 0xC
        u8 anm;                                  // at 0x18
        bool isSelect;                           // at 0x19

        void reset() {
            pNPane = NULL;
            pBPane = NULL;
            pTxtPane = NULL;

            for (int i = 0; i < EButtonAnm_Max; i++) {
                pAnmObj[i] = NULL;
            }
        }
    };

    /**
     * @brief Information about a cursor which controls the window
     */
    struct CursorInfo {
        RPSysCursorDrawMgr::EPlayer player; // at 0x0
        s32 channel;                        // at 0x4
    };

private:
    /**
     * @brief Pushes the selected button
     *
     * @param channel Channel of the controller which pushed the button
     */
    void PushButtonStart(s32 channel);

    /**
     * @brief Forces the menu buttons to the end of their selection animations
     */
    void AllButtonAdjust();

    /**
     * @brief Checks the specified controller for directional input
     *
     * @param cursor Cursor index
     * @return Whether there was any input
     */
    bool IsKeyInput(u16 cursor);

    /**
     * @brief Checks whether the specified cursor is pointing at a button
     *
     * @param cursor Cursor index
     */
    bool IsDpdOnButton(u16 cursor);

    /**
     * @brief Checks whether a controller has pushed a menu button
     */
    void CheckButtonPush();

    /**
     * @brief Updates the selected button using the controllers' input
     */
    void CheckInput();

    /**
     * @brief Updates the window while it waits for any button
     */
    void CalcInAnyButton();

    /**
     * @brief Updates the window while it waits for a choice
     */
    void CalcInChoice() {
        CheckInput();
        CheckButtonAnime();
        CheckButtonPush();
    }

    /**
     * @brief Begins to accept input
     */
    void startActive() {
        mStatus = EStatus_Active;

        if (mChoiceType == EChoiceType_AnyButton) {
            startAnyButtonAnm(EAnyButtonAnm_In);
            mButtonTimer = 0;
        }
    }

    /**
     * @brief Starts the window's opening animation
     */
    void startFadeIn() {
        mWaitTimer = mpAnmObjIn->getFrameCtrl()->getEndFrame() -
                     mpAnmObjIn->getFrameCtrl()->getStartFrame();

        mpLayout->unbindAnmObj(mpAnmObjIn);
        mpAnmObjIn->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
        mpAnmObjIn->play();
        RPSysLayout::bindAnmObjToPane(mpAnmObjIn, mpTargetPane, true);

        mStatus = EStatus_FadeIn;
    }

    /**
     * @brief Deselects all menu buttons
     */
    void AllButtonOff() {
        for (u8 i = 0; i < BUTTON_MAX; i++) {
            mMenuButton[i].isSelect = false;
            startButtonOff(i);
        }
    }

    /**
     * @brief Updates the menu buttons' selection animations
     */
    void CheckButtonAnime() {
        for (u8 i = 0; i < BUTTON_MAX; i++) {
            if (mMenuButton[i].anm != mMenuButton[i].isSelect) {
                mIsCursorSe = true;

                if (mMenuButton[i].isSelect) {
                    startButtonOn(i);
                } else {
                    startButtonOff(i);
                }
            }
        }
    }

    /**
     * @brief Plays the specified button sound effect
     *
     * @param sound Sound effect
     * @param remoteFlag Remote speaker output flags
     */
    void startButtonSe(u8 sound, u32 remoteFlag);

    /**
     * @brief Starts the specified "any button" animation
     *
     * @param anm Animation index
     */
    void startAnyButtonAnm(u8 anm) {
        mpLayout->unbindAnmObj(mAnyPushButton.pAnmObj[anm]);
        mAnyPushButton.pAnmObj[anm]->reset();
        mAnyPushButton.pAnmObj[anm]->setPlayMode(
            RPSysFrameCtrl::cPlayMode_OneTime);
        mAnyPushButton.pAnmObj[anm]->play();
        RPSysLayout::bindAnmObjToPane(mAnyPushButton.pAnmObj[anm],
                                      mAnyPushButton.pNPane, true);
    }

    /**
     * @brief Starts the specified button's "selected" animation
     *
     * @param button Button index
     */
    void startButtonOn(u8 button) {
        if (mMenuButton[button].anm != EButtonAnm_On) {
            mpLayout->unbindAnmObj(mMenuButton[button].pAnmObj[EButtonAnm_On]);
            mMenuButton[button].pAnmObj[EButtonAnm_On]->reset();
            mMenuButton[button].pAnmObj[EButtonAnm_On]->setPlayMode(
                RPSysFrameCtrl::cPlayMode_OneTime);
            mMenuButton[button].pAnmObj[EButtonAnm_On]->play();
            RPSysLayout::bindAnmObjToPane(
                mMenuButton[button].pAnmObj[EButtonAnm_On],
                mMenuButton[button].pNPane, true);

            mButtonTimer = mMenuButton[button]
                               .pAnmObj[EButtonAnm_On]
                               ->getFrameCtrl()
                               ->getEndFrame() -
                           mMenuButton[button]
                               .pAnmObj[EButtonAnm_On]
                               ->getFrameCtrl()
                               ->getStartFrame();
            mMenuButton[button].anm = EButtonAnm_On;
        }
    }

    /**
     * @brief Starts the specified button's "deselected" animation
     *
     * @param button Button index
     */
    void startButtonOff(u8 button) {
        if (mMenuButton[button].anm != EButtonAnm_Off) {
            mpLayout->unbindAnmObj(mMenuButton[button].pAnmObj[EButtonAnm_Off]);
            mMenuButton[button].pAnmObj[EButtonAnm_Off]->reset();
            mMenuButton[button].pAnmObj[EButtonAnm_Off]->setPlayMode(
                RPSysFrameCtrl::cPlayMode_Rewind);
            mMenuButton[button].pAnmObj[EButtonAnm_Off]->playFromEnd();
            RPSysLayout::bindAnmObjToPane(
                mMenuButton[button].pAnmObj[EButtonAnm_Off],
                mMenuButton[button].pNPane, true);

            mButtonTimer = mMenuButton[button]
                               .pAnmObj[EButtonAnm_Off]
                               ->getFrameCtrl()
                               ->getEndFrame() -
                           mMenuButton[button]
                               .pAnmObj[EButtonAnm_Off]
                               ->getFrameCtrl()
                               ->getStartFrame();
            mMenuButton[button].anm = EButtonAnm_Off;
        }
    }

    /**
     * @brief Starts the specified button's "pushed" animation
     *
     * @param button Button index
     */
    void startButtonPush(u8 button) {
        if (mMenuButton[button].anm != EButtonAnm_Push) {
            mpLayout->unbindAnmObj(
                mMenuButton[button].pAnmObj[EButtonAnm_Push]);
            mMenuButton[button].pAnmObj[EButtonAnm_Push]->reset();
            mMenuButton[button].pAnmObj[EButtonAnm_Push]->setPlayMode(
                RPSysFrameCtrl::cPlayMode_OneTime);
            mMenuButton[button].pAnmObj[EButtonAnm_Push]->play();
            RPSysLayout::bindAnmObjToPane(
                mMenuButton[button].pAnmObj[EButtonAnm_Push],
                mMenuButton[button].pNPane, true);

            mButtonTimer = mMenuButton[button]
                               .pAnmObj[EButtonAnm_Push]
                               ->getFrameCtrl()
                               ->getEndFrame() -
                           mMenuButton[button]
                               .pAnmObj[EButtonAnm_Push]
                               ->getFrameCtrl()
                               ->getStartFrame();
            mMenuButton[button].anm = EButtonAnm_On;
        }
    }

private:
    //! Layout file names of the menu button animations
    static const char* BUTTON_ANM_NAMES[EButtonAnm_Max];
    //! Layout file names of the "any button" animations
    static const char* ANY_BUTTON_ANM_NAMES[EAnyButtonAnm_Max];
    //! Names of the menu button panes
    static const char* BUTTON_PANE_NAMES[BUTTON_MAX];
    //! Names of the menu button bounding panes
    static const char* BUTTON_BOUNDING_NAMES[BUTTON_MAX];
    //! Names of the menu button textboxes
    static const char* BUTTON_TEXT_BOX_NAMES[BUTTON_MAX];

private:
    //! Layout resource accessor
    RPSysLytResAccessor* mpResAccessor; // at 0x8
    //! Window layout
    RPSysLayout* mpLayout; // at 0xC

    //! Menu buttons
    ButtonInfo mMenuButton[BUTTON_MAX]; // at 0x10
    //! Button shown when the window has no choices
    ButtonInfo mAnyPushButton; // at 0x48

    //! Window pane
    nw4r::lyt::Pane* mpTargetPane; // at 0x64
    //! Large message textboxes
    RPSysLytTextBox* mpBigTextBox[ALIGN_MAX]; // at 0x68
    //! Message textboxes
    RPSysLytTextBox* mpMainTextBox[ALIGN_MAX]; // at 0x70

    //! Window opening animation
    RPSysLytAnmObj* mpAnmObjIn; // at 0x78
    //! Window closing animation
    RPSysLytAnmObj* mpAnmObjOut; // at 0x7C

    //! Frames until the next status change
    int mWaitTimer; // at 0x80
    //! How long the window ignores input after opening, in frames
    u16 mWaitFrame; // at 0x84
    //! Frames until the button animation finishes
    int mButtonTimer; // at 0x88

    //! Window status
    int mStatus; // at 0x8C
    //! Window result
    E_RESULT mResult; // at 0x90
    //! Window type
    u16 mWindowType; // at 0x94
    //! Choice type
    u16 mChoiceType; // at 0x96
    //! Message text alignment
    E_ALIGN mAlign; // at 0x98

    //! Common message holder
    RPSysMessage* mpMessage; // at 0x9C
    //! Message group ID
    u32 mMessageGroup; // at 0xA0

    //! Cursor which surrounds the selected button
    RPUtlLytFrameCursor* mpFrameCursor; // at 0xA4
    //! Whether any cursor is pointing at a button
    bool mIsDpdOnButton; // at 0xA8
    //! Whether any controller has directional input
    bool mIsKeyInput; // at 0xA9
    //! Whether the buttons are controlled with directional input
    bool mIsKeyMode; // at 0xAA

    //! Button at which each cursor is pointing
    u8 mPointButton[RPSysCursorDrawMgr::cPlayer_Max]; // at 0xAB
    //! Button to select through directional input
    u8 mNextButton; // at 0xAF
    //! Selected button
    u8 mSelectButton; // at 0xB0

    //! Whether the cursors have been set
    bool mIsSetCursor; // at 0xB1
    //! Whether the active (main player) cursor controls the window
    bool mIsActiveCursor; // at 0xB2
    //! Number of cursors which control the window
    u8 mCursorNum; // at 0xB3
    //! Cursors which control the window
    CursorInfo mCursorInfo[RPSysCursorDrawMgr::cPlayer_Max]; // at 0xB4

    //! Sound effect of each menu button
    u8 mButtonSE[BUTTON_MAX]; // at 0xD4
    //! Whether to play the cursor sound effect
    bool mIsCursorSe; // at 0xD6
    //! Position of the cursor sound effect
    EGG::Vector2f mCursorSePos; // at 0xD8
};

//! @}

#endif
