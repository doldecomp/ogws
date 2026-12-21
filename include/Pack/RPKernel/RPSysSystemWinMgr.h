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
        cAlign_Center, //!< Text is aligned to the box center
        cAlign_Left,   //!< Text is aligned to the left edge

        cAlign_Max
    };

    /**
     * @brief Menu button
     */
    enum E_BUTTON {
        cButton_Left,  //!< The button for the left choice
        cButton_Right, //!< The button for the right choice

        cButton_Max
    };

    /**
     * @brief Window type
     */
    enum E_WINDOW_TYPE {
        cWindowType_Message, //!< Standard message, in white text
        cWindowType_Warning, //!< Warning message, in red text
    };

    /**
     * @brief Window result
     */
    enum E_RESULT {
        cResult_None,     //!< Window is not open
        cResult_Wait,     //!< Window is still open
        cResult_Yes,      //!< User selected "Yes"
        cResult_No,       //!< User selected "No"
        cResult_Left,     //!< User selected the left button (custom text)
        cResult_Right,    //!< User selected the right button (custom text)
        cResult_Continue, //!< User closed this window
    };

    /**
     * @brief Button sound effect
     */
    enum ESound {
        cSound_Decide, //!< "Decide" sound
        cSound_Back,   //!< "Back" sound
    };

public:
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
    void setSystemWindow(E_WINDOW_TYPE type, u32 group, RPSysMessage* pMessage,
                         int argc = 0, ...);

    /**
     * @brief Sets the text alignment for system windows
     *
     * @param align Text alignment
     */
    void setAlign(E_ALIGN align);

    /**
     * @brief Starts this window's closing animation
     */
    void startFadeOut();

    /**
     * @brief Creates the cursors which control the system window
     */
    void setPlayerActive();

    /**
     * @brief Resets the state of the system window
     */
    void ResetWindow();

    /**
     * @brief Loads the assets required by the system window
     */
    void createSystemWindow();

    /**
     * @brief Resets this manager's state
     */
    void reset();

    /**
     * @brief Updates this manager's state
     */
    void update();

    /**
     * @brief Renders this manager's state
     */
    void draw();

    /**
     * @brief Transfers control of the system window to the active (main) player
     *
     * @return Success
     */
    bool setCursors();

    /**
     * @brief Transfers control of the system window to the specified player
     *
     * @param player Player slot index
     * @return Success
     */
    bool setPlayerSeparate(RPSysCursorDrawMgr::EPlayer player);

    /**
     * @brief Tests whether the system window is open
     */
    bool isActive() const {
        return mStatus != cStatus_None;
    }

    /**
     * @brief Sets the button which is selected by default
     *
     * @param button Default button
     */
    void setDefaultCursor(E_BUTTON button) {
        mKeyButton = button;
        mSelectButton = button;

        mDpdButton[RPSysCursorDrawMgr::cPlayer_P1] = button;
        mDpdButton[RPSysCursorDrawMgr::cPlayer_P2] = button;
        mDpdButton[RPSysCursorDrawMgr::cPlayer_P3] = button;
        mDpdButton[RPSysCursorDrawMgr::cPlayer_P4] = button;
    }

    /**
     * @brief Sets the sound effect of the specified button
     *
     * @param button Button kind
     * @param back Whether to use the "back" sound instead of the "decide" sound
     */
    void setButtonSE(E_BUTTON button, ESound sound) {
        mButtonSE[button] = sound;
    }

    /**
     * @brief Sets how long this window ignores input after opening
     *
     * @param frame Wait duration, in frames
     */
    void setWaitFrame(u16 frame) {
        mWaitFrame = frame;
    }

    /**
     * @brief Gets this window's result
     */
    E_RESULT getResult() {
        return mResult;
    }

private:
    /**
     * @brief Window status
     */
    enum E_STATUS {
        cStatus_None,       //!< Window is closed
        cStatus_FadeIn,     //!< Window is opening
        cStatus_Wait,       //!< Window is ignoring input
        cStatus_Active,     //!< Window is accepting input
        cStatus_ButtonPush, //!< Button was pushed
        cStatus_FadeOut,    //!< Window is closing
    };

    /**
     * @brief Choice type
     * @details This value is an attribute of the system window's message.
     */
    enum E_CHOICE_TYPE {
        cChoiceType_AnyButton = 0, //!< Press the A button to continue
        cChoiceType_Custom = 2,    //!< Two buttons with custom text
        cChoiceType_BigText = 888, //!< Large text without any input
        cChoiceType_NoYes = 998,   //!< "No" and "Yes" buttons
        cChoiceType_YesNo = 999,   //!< "Yes" and "No" buttons
    };

    /**
     * @brief Menu button animation
     */
    enum E_BUTTON_ANM {
        cButtonAnm_Off,  //!< Button is deselected
        cButtonAnm_On,   //!< Button is selected
        cButtonAnm_Push, //!< Button is pushed

        cButtonAnm_Max
    };

    /**
     * @brief "Any button" animation
     */
    enum E_ANY_BUTTON_ANM {
        cAnyButtonAnm_In,    //!< Button appears
        cAnyButtonAnm_Blink, //!< Button is blinking

        cAnyButtonAnm_Max
    };

    /**
     * @brief Button information
     */
    struct ButtonInfo {
        //! Button pane
        nw4r::lyt::Pane* pNPane; // at 0x0
        //! Button bounding
        RPSysLytBounding* pBPane; // at 0x4
        //! Button text-box
        RPSysLytTextBox* pTxtPane; // at 0x8

        //! Button animations
        RPSysLytAnmObj* pAnmObj[cButtonAnm_Max]; // at 0xC

        //! Animation index
        u8 anm; // at 0x18
        //! Whether this button is selected
        bool isSelect; // at 0x19

        /**
         * @brief Resets this button information
         */
        void reset();
    };

    /**
     * @brief Information about a cursor which controls this window
     */
    struct CursorInfo {
        //! Player index
        RPSysCursorDrawMgr::EPlayer player; // at 0x0
        //! Remote channel
        s32 channel; // at 0x4
    };

private:
    /**
     * @brief Updates the system window while it waits for a choice
     */
    void CalcInChoice();

    /**
     * @brief Updates the system window while it waits for any button
     */
    void CalcInAnyButton();

    /**
     * @brief Updates the system window's active input type
     */
    void CheckInput();

    /**
     * @brief Updates the system window's button selection animations
     */
    void CheckButtonAnime();

    /**
     * @brief Begins accepting input to the system window
     */
    void startActive();

    /**
     * @brief Checks if any controller has pushed a menu button
     */
    void CheckButtonPush();

    /**
     * @brief Tests whether the specified cursor is pointing at any button
     *
     * @param cursor Cursor index
     */
    bool IsDpdOnButton(u16 cursor);

    /**
     * @brief Tests whether the specified cursor has pressed any direction
     * button
     *
     * @param cursor Cursor index
     */
    bool IsKeyInput(u16 cursor);

    /**
     * @brief Forces all buttons to the end of their selection animations
     */
    void AllButtonAdjust();

    /**
     * @brief Plays the specified sound effect
     *
     * @param sound Sound effect
     * @param remoteFlag Remote speaker output flags
     */
    void StartSe(u8 sound, u32 remoteFlag);

    /**
     * @brief Begins animating the selected button
     *
     * @param channel Channel of the controller which pushed the button
     */
    void PushButtonStart(s32 channel);

    /**
     * @brief Starts this window's opening animation
     */
    void startFadeIn();

    /**
     * @brief Deselects all buttons
     */
    void AllButtonOff();

    /**
     * @brief Changes the specified button's animation
     *
     * @param button Button index
     * @param anm Animation index
     */
    void ChangeButtonAnm(u8 button, u8 anm);

    /**
     * @brief Changes the any button animation
     *
     * @param anm Animation index
     */
    void ChangeAnyButtonAnm(u8 anm);

private:
    //! Names of the button animations
    static const char* cButtonAnmNames[cButtonAnm_Max];
    //! Names of the "any button" animations
    static const char* cAnyButtonAnmNames[cAnyButtonAnm_Max];

    //! Names of the button panes
    static const char* cButtonPaneNames[cButton_Max];
    //! Names of the button bounding panes
    static const char* cButtonBoundingNames[cButton_Max];
    //! Names of the button text-boxes
    static const char* cButtonTextBoxNames[cButton_Max];

private:
    //! Layout resource accessor
    RPSysLytResAccessor* mpAccessor; // at 0x8
    //! Window layout
    RPSysLayout* mpLayout; // at 0xC

    //! Menu buttons
    ButtonInfo mMenuButton[cButton_Max]; // at 0x10
    //! Button shown when this window has no choices
    ButtonInfo mAnyPushButton; // at 0x48

    //! Window pane
    nw4r::lyt::Pane* mpTargetPane; // at 0x64
    //! Large message textboxes
    RPSysLytTextBox* mpBigTextBox[cAlign_Max]; // at 0x68
    //! Message textboxes
    RPSysLytTextBox* mpMainTextBox[cAlign_Max]; // at 0x70

    //! Opening animation
    RPSysLytAnmObj* mpAnmObjIn; // at 0x78
    //! Closing animation
    RPSysLytAnmObj* mpAnmObjOut; // at 0x7C

    //! Frames until the next status
    s32 mWaitTimer; // at 0x80
    //! How long this window ignores input after opening, in frames
    u16 mWaitFrame; // at 0x84
    //! Frames until the button animation finishes
    s32 mButtonTimer; // at 0x88

    //! Window status
    E_STATUS mStatus; // at 0x8C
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
    //! Whether any controller has pressed a direction button
    bool mIsKeyInput; // at 0xA9
    //! Whether this window is being controlled using direction buttons
    bool mIsKeyMode; // at 0xAA

    //! Index of the button selected by each cursor
    u8 mDpdButton[RPSysCursorDrawMgr::cPlayer_Max]; // at 0xAB
    //! Index of the button selected by the direction buttons
    u8 mKeyButton; // at 0xAF
    //! Index of the button selected by the current input mode
    u8 mSelectButton; // at 0xB0

    //! Whether the cursors have been set
    bool mIsSetCursor; // at 0xB1
    //! Whether the active (main player) cursor controls this window
    bool mIsActiveCursor; // at 0xB2
    //! Number of cursors which control this window
    u8 mCursorNum; // at 0xB3
    //! Cursors which control this window
    CursorInfo mCursorInfo[RPSysCursorDrawMgr::cPlayer_Max]; // at 0xB4

    //! Sound effect of each menu button
    u8 mButtonSE[cButton_Max]; // at 0xD4
    //! Whether to play the cursor sound effect
    bool mIsCursorSe; // at 0xD6
    //! Position of the cursor sound effect
    EGG::Vector2f mCursorSePos; // at 0xD8
};

//! @}

#endif
