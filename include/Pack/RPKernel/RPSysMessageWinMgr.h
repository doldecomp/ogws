#ifndef RP_KERNEL_MESSAGE_WIN_MGR_H
#define RP_KERNEL_MESSAGE_WIN_MGR_H
#include <Pack/types_pack.h>

#include <Pack/RPSingleton.h>

#include <egg/core.h>
#include <egg/prim.h>

#include <nw4r/lyt.h>

//! @addtogroup rp_kernel
//! @{

// Forward declarations
class RPSportsLytAButton;
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytResAccessor;
class RPSysLytTextBox;
class RPSysMessage;

/**
 * @brief Message window manager
 */
class RPSysMessageWinMgr {
    RP_SINGLETON_DECL_EX(RPSysMessageWinMgr);

public:
    /**
     * @brief Window color
     */
    enum EColor {
        cColor_Black, //!< Black window, white font
        cColor_White, //!< White window, black font

        cColor_Max
    };

    /**
     * @brief Window position
     */
    enum EPosition {
        cPosition_Up,     //!< Near the top edge
        cPosition_Center, //!< Centered on the screen
        cPosition_Down,   //!< Near the bottom edge

        cPosition_Max
    };

public:
    /**
     * @brief Configures the message window
     *
     * @param color Window color
     * @param position Window position
     */
    void setWindow(EColor color, EPosition position);

    /**
     * @brief Sets the message window's text
     *
     * @param pText Text string
     */
    void setText(const wchar_t* pText);

    /**
     * @brief Sets the window's message
     * @details If text is already displayed, it fades into the new message
     *
     * @param pMessage Message holder
     * @param group Message group ID
     * @param idx Message index
     * @return Success
     */
    bool setMessage(RPSysMessage* pMessage, u32 group, u32 idx);

    /**
     * @brief Starts the window's opening animation
     *
     * @param showAButton Whether to show the A button
     * @param displayTime Window display time, in frames (zero to stay open)
     * @return Success
     */
    bool startFadeIn(bool showAButton, u16 displayTime);

    /**
     * @brief Starts the window's closing animation
     *
     * @return Success
     */
    bool startFadeOut();

    /**
     * @brief Loads the assets required by the message window
     */
    void createMessageWindow();

    /**
     * @brief Initializes this manager's state
     */
    void init();

    /**
     * @brief Updates this manager's state
     */
    void update();

    /**
     * @brief Renders this manager's state
     */
    void draw();

    /**
     * @brief Tests whether the message window is fully open
     */
    bool isDisp() const {
        return mFlags.onBit(cFlag_Disp);
    }

    /**
     * @brief Tests whether the message window is idling
     */
    bool isIdle() const {
        return mFlags.onBit(cFlag_Idle);
    }

private:
    /**
     * @brief Window animation
     */
    enum EAnm {
        cAnm_FadeIn,  //!< Window opens
        cAnm_FadeOut, //!< Window closes

        cAnm_Max
    };

    /**
     * @brief State flags
     */
    enum {
        cFlag_Disp,        //!< Window is open
        cFlag_FadeIn,      //!< Window is opening
        cFlag_FadeOut,     //!< Window is closing
        cFlag_Idle,        //!< Window is idling
        cFlag_TextIn,      //!< Message is fading in
        cFlag_TextOut,     //!< Message is fading out
        cFlag_TextOutWait, //!< Waiting to fade out the message
        cFlag_FadeOutWait, //!< Waiting to close the window
    };

    /**
     * @brief Window message information
     */
    struct MessageInfo {
        //! Message holder
        RPSysMessage* pMessage; // at 0x0
        //! Message group ID
        u32 group; // at 0x4
        //! Message index
        u32 idx; // at 0x8

        /**
         * @brief Sets a new message information
         *
         * @param pMessage_ Message holder
         * @param group_ Message group ID
         * @param idx_ Message index
         */
        void set(RPSysMessage* pMessage_, u32 group_, u32 idx_) {
            pMessage = pMessage_;
            group = group_;
            idx = idx_;
        }

        /**
         * @brief Clears this message information
         */
        void clear() {
            set(NULL, 0, 0);
        }
    };

    //! Text buffer size, in characters
    static const int cTextBufferSize = 128;
    //! Message fade duration, in frames
    static const int cMaxFadeTimer = 10;
    //! Window idle time, in frames
    static const int cMaxWaitTimer = 10;

private:
    /**
     * @brief Changes the window to its next message
     */
    void changeNextMessage();

private:
    //! Layout resource accessor
    RPSysLytResAccessor* mpAccessor; // at 0x8

    //! Window layouts
    RPSysLayout* mpLayout[cColor_Max]; // at 0xC
    //! Window animations
    RPSysLytAnmObj* mpAnmObj[cColor_Max][cAnm_Max]; // at 0x14

    //! Window panes
    nw4r::lyt::Pane* mpTargetPane[cColor_Max]; // at 0x24
    //! Position panes for each position type
    nw4r::lyt::Pane* mpNullPane[cColor_Max][cPosition_Max]; // at 0x2C
    //! Window text-boxes
    RPSysLytTextBox* mpTextBox[cColor_Max]; // at 0x44

    //! State flags
    EGG::TBitFlag<u32> mFlags; // at 0x4C
    //! Window color
    EColor mColor; // at 0x50
    //! Window position
    EPosition mPosition; // at 0x54

    //! Time before the window closes, in frames
    u16 mDisplayTime; // at 0x58
    //! How long the window has been open, in frames
    u16 mDisplayTimer; // at 0x5A

    u16 unk5C;

    //! Frames until the next status
    u16 mWaitTimer; // at 0x5E
    //! Fade timer, in frames
    u16 mFadeTimer; // at 0x60

    //! Current message text
    wchar_t mText[cTextBufferSize]; // at 0x62
    //! Next message text
    wchar_t mNextText[cTextBufferSize]; // at 0x162

    //! Current message information
    MessageInfo mMessage; // at 0x264
    //! Next message information
    MessageInfo mNextMessage; // at 0x270

    //! Original text alpha
    u8 mTextAlpha[cColor_Max]; // at 0x27C
    //! Whether to show the A button
    bool mIsShowAButton; // at 0x27E
    //! A button layout
    RPSportsLytAButton* mpAButton; // at 0x280
};

//! @}

#endif
