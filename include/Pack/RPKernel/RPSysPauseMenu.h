#ifndef RP_KERNEL_PAUSE_MENU_H
#define RP_KERNEL_PAUSE_MENU_H
#include <Pack/types_pack.h>

#include <egg/core.h>

#include <nw4r/lyt.h>

//! @addtogroup rp_kernel
//! @{

// Forward declarations
class RPSysLytBounding;
class RPSysLytResAccessor;
class RPSysLytTextBox;
class RPUtlLytFrameCursor;
class RPSysLayout;
class RPSysLytAnmObj;

/**
 * @brief Pause menu
 */
class RPSysPauseMenu {
public:
    /**
     * @brief Menu update result
     */
    enum EResult {
        cResult_Continue, //!< Resume the game
        cResult_Retry,    //!< Restart the game
        cResult_Quit,     //!< Exit to the main menu

        cResult_None
    };

public:
    /**
     * @brief Constructor
     */
    RPSysPauseMenu();

    /**
     * @brief Destructor
     */
    ~RPSysPauseMenu();

    /**
     * @brief Loads this menu's resources
     */
    void loadResource();

    /**
     * @brief Opens this menu
     */
    void init();

    /**
     * @brief Updates this menu's state
     * @note Value returned is of @ref EResult
     */
    u8 update();

    /**
     * @brief Renders this menu's state
     */
    void draw();

    /**
     * @brief Sets the index of the player who opened this menu
     *
     * @param player Player index
     */
    void setPausePlayer(u8 player) {
        mPausePlayer = player;
    }

private:
    /**
     * @brief Menu button
     */
    enum EMenuButton {
        cMenuButton_First,  //!< "Continue" button
        cMenuButton_Second, //!< "Start over" button
        cMenuButton_Third,  //!< "Quit" button

        cMenuButton_Max
    };

    /**
     * @brief Menu flags
     */
    enum {
        cFlag_In = 1 << 0,        //!< Menu is opening
        cFlag_InActive = 1 << 1,  //!< Menu is accepting input
        cFlag_OutActive = 1 << 2, //!< Button was pushed
        cFlag_Out = 1 << 3        //!< Menu is closing
    };

    /**
     * @brief Button animation
     */
    enum EButtonAnm {
        cButtonAnm_Off,  //!< Button is deselected
        cButtonAnm_On,   //!< Button is selected
        cButtonAnm_Push, //!< Button is pushed

        cButtonAnm_Max
    };

    /**
     * @brief Menu button information
     */
    struct ButtonInfo {
        //! Animation index
        u8 anm; // at 0x0
        //! Animation index during the previous frame
        u8 prevAnm; // at 0x1

        //! Button pane
        nw4r::lyt::Pane* pNPane; // at 0x4
        //! Button bounding
        RPSysLytBounding* pBPane; // at 0x8
        //! Button text-box
        RPSysLytTextBox* pTxtPane; // at 0xC

        //! Button animations
        RPSysLytAnmObj* pAnmObj[cButtonAnm_Max]; // at 0x10
    };

private:
    /**
     * @brief Tests whether the cursor is pointing at any button
     */
    bool IsDpdOnMenu();

    /**
     * @brief Tests whether the player has pressed any direction button
     */
    bool IsKeyMenu();

    /**
     * @brief Updates this menu's active input type
     */
    void CheckInput();

    /**
     * @brief Begins animating the selected button
     */
    void PushButtonStart();

    /**
     * @brief Updates this menu in the InActive state
     */
    void CalcInActive();

    /**
     * @brief Finishes animating the selected button
     */
    void PushButtonEnd();

    /**
     * @brief Changes the specified button's animation
     *
     * @param button Button index
     * @param anm Animation index
     */
    void ChangeButtonAnm(u8 button, u8 anm);

    /**
     * @brief Updates this menu's selected button
     */
    void ChangeMenu();

    /**
     * @brief Plays the specified button's sound effect
     *
     * @param button Button index
     * @param player Player index
     */
    void StartButtonSe(u8 button, u8 player);

    /**
     * @brief Forces all buttons to the end of their selection animations
     */
    void AllButtonAdjust();

    /**
     * @brief Deselects all buttons
     */
    void AllButtonOff();

private:
    //! Names of the button animations (for an old version?)
    static const char* cButtonAnmNamesOld[cButtonAnm_Max];
    //! Names of the button animations
    static const char* cButtonAnmNames[cButtonAnm_Max];

    //! Names of the button panes
    static const char* cButtonPaneNames[cMenuButton_Max];
    //! Names of the button bounding panes
    static const char* cButtonBoundingNames[cMenuButton_Max];
    //! Names of the button text boxes
    static const char* cButtonTextBoxNames[cMenuButton_Max];

private:
    //! Layout resource accessor
    RPSysLytResAccessor* mpAccessor; // at 0x0
    //! Menu layout
    RPSysLayout* mpLayout; // at 0x4
    //! Opening animation
    RPSysLytAnmObj* mpAnmObjIn; // at 0x8
    //! Closing animation
    RPSysLytAnmObj* mpAnmObjOut; // at 0xC
    //! Frames until the next status
    s32 mWaitTimer; // at 0x10

    //! Pane affected by the opening and closing animations
    nw4r::lyt::Pane* mpTargetPane; // at 0x14
    //! Background pane
    nw4r::lyt::Pane* mpBgPane; // at 0x18

    //! Menu buttons
    ButtonInfo mMenuButton[cMenuButton_Max]; // at 0x1C
    //! Cursor which surrounds the selected button
    RPUtlLytFrameCursor* mpFrameCursor; // at 0x70

    //! Menu status
    EGG::TBitFlag<u32> mFlags; // at 0x74
    //! Whether the pointer cursor must be created
    bool mIsNotInitCursor; // at 0x78
    //! Whether the player is pointing at a button
    bool mIsDpdOnMenu; // at 0x79
    //! Whether the player was pointing at a button during the previous frame
    bool mPrevIsDpdOnMenu; // at 0x7A
    //! Whether the player has pressed a direction button
    bool mIsKeyMenu; // at 0x7B
    //! Whether this menu is being controlled using direction buttons
    bool mIsKeyMode; // at 0x7C

    //! Index of the button selected by the pointer
    u8 mDpdButton; // at 0x7D
    //! Index of the button selected by the direction buttons
    u8 mKeyButton; // at 0x7E
    //! Index of the button selected by the current input mode
    u8 mSelectButton; // at 0x7F

    //! Index of the player who opened this menu
    u8 mPausePlayer; // at 0x80
    //! Frames until the button animation ends
    s32 mButtonTimer; // at 0x84
};

//! @}

#endif
