#ifndef RP_SPORTS_COMMON_LYT_A_BUTTON_H
#define RP_SPORTS_COMMON_LYT_A_BUTTON_H
#include <Pack/types_pack.h>

#include <egg/core.h>

#include <nw4r/lyt.h>
#include <nw4r/math.h>

//! @addtogroup rp_sports
//! @{

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;

/**
 * @brief "A Button" prompt layout
 */
class RPSportsLytAButton {
public:
    /**
     * @brief Loads the assets required by this layout
     *
     * @param pArchive Resource archive
     * @param pHeap Heap to use for allocations
     */
    void LoadResource(EGG::Archive* pArchive, EGG::Heap* pHeap = NULL);

    /**
     * @brief Resets this layout's state
     */
    void Reset();

    /**
     * @brief Updates this layout's state
     */
    void Calculate();

    /**
     * @brief Renders this layout's state
     */
    void Draw();

    /**
     * @brief Starts fading in this button
     *
     * @param pParent Pane to which this button should be attached
     * @param x Button X position (relative to the parent)
     * @param y Button Y position (relative to the parent)
     */
    void startFadeIn(nw4r::lyt::Pane* pParent, f32 x, f32 y);

    /**
     * @brief Starts fading out this button
     */
    void startFadeOut();

    /**
     * @brief Tests whether this button is waiting for input
     */
    bool isDisp() const;

    /**
     * @brief Tests whether this button is idling
     */
    bool isIdle() const;

    /**
     * @brief Sets whether this layout is visible
     *
     * @param visible Whether this layout is visible
     */
    void setVisible(bool visible) {
        mIsVisible = visible;
    }

private:
    /**
     * @brief Button status
     */
    enum EStatus {
        cStatus_Idle,    //!< Button is hidden
        cStatus_FadeIn,  //!< Button is fading in
        cStatus_Disp,    //!< Button is blinking
        cStatus_FadeOut, //!< Button is fading out
    };

    enum EAnm {
        cAnm_In,    //!< Fade-in animation
        cAnm_Out,   //!< Fade-out animation
        cAnm_Blink, //!< Blinking animation

        cAnm_Max
    };

private:
    //! Button layout
    RPSysLayout* mpLayout; // at 0x0

    //! Fade-in animation
    RPSysLytAnmObj* mpAnmObjs[cAnm_Max]; // at 0x4

    //! Root pane of this layout
    nw4r::lyt::Pane* mpTopPane; // at 0x10
    //! Pane to which this button is attached
    nw4r::lyt::Pane* mpParentPane; // at 0x14
    //! Pane to which animations apply
    nw4r::lyt::Pane* mpAnimPane; // at 0x18

    //! Button status
    EStatus mStatus; // at 0x1C

    //! Whether to draw this layout
    bool mIsDraw; // at 0x20
    //! Whether this layout is visible
    bool mIsVisible; // at 0x21
};

//! @}

#endif
