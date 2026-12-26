#ifndef RP_KERNEL_LYT_DYNAMIC_ANM_H
#define RP_KERNEL_LYT_DYNAMIC_ANM_H
#include <Pack/types_pack.h>

#include <egg/core.h>

#include <nw4r/lyt.h>
#include <nw4r/ut.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief Layout "dynamic" in/out animation
 * @details Layout designers can configure the animation via userdata
 */
class RPSysLytDynamicAnm {
public:
    /**
     * @brief Direction in which the pane will animate out
     */
    enum EDirection {
        cDirection_Up,    //!< Leave through the top screen edge
        cDirection_Down,  //!< Leave through the bottom screen edge
        cDirection_Left,  //!< Leave through the left screen edge
        cDirection_Right, //!< Leave through the right screen edge
        cDirection_None,  //!< Do not move
    };

public:
    /**
     * @brief Constructor
     *
     * @param pPane Pane to animate
     * @param direction Animation direction
     * @param frameNum Number of frames in the animation
     */
    RPSysLytDynamicAnm(nw4r::lyt::Pane* pPane, EDirection direction,
                       s16 frameNum);

    /**
     * @brief Resets this animation's state
     */
    void reset();

    /**
     * @brief Flips the horizontal direction of this animation
     *
     * @param reverse Whether to reverse the direction
     */
    void reverseDynAnmHDirection(bool reverse);

    /**
     * @brief Starts playing this animation inwards towards
     *
     * @param frame Starting frame (-1 to play from the ending frame)
     */
    void startAnmIn(s16 frame = -1);

    /**
     * @brief Starts playing this animation outwards
     *
     * @param frame Starting frame (-1 to play from the ending frame)
     */
    void startAnmOut(s16 frame = -1);

    /**
     * @brief Updates this animation's state
     */
    void calc();

    /**
     * @brief Tests whether this animation has finished moving inward
     */
    bool isFinishedAnmIn() const {
        return mState == cState_FinishIn;
    }

    /**
     * @brief Tests whether this animation has finished moving outward
     */
    bool isFinishedAnmOut() const {
        return mState == cState_FinishOut;
    }

private:
    /**
     * @brief Animation state
     */
    enum EState {
        cState_FinishOut, //!< This animation has finished moving outward
        cState_StartIn,   //!< This animation is preparing to move inward
        cState_FinishIn,  //!< This animation has finished moving inward
        cState_StartOut,  //!< This animation is preparing to move outward
        cState_None,      //!< The pane is not animating
    };

private:
    //! Current animation state
    s16 mState; // at 0x0
    //! Requested animation state
    s16 mNextState; // at 0x2

    //! Current frame of the animation
    s16 mFrame; // at 0x4
    //! Number of frames in the animation
    s16 mFrameNum; // at 0x6
    //! Requested animation frame
    s16 mNextFrame; // at 0x8
    //! Animation direction
    EDirection mDirection; // at 0xC

    //! Pane to animate
    nw4r::lyt::Pane* mpPane; // at 0x10
    //! Initial transparency
    u8 mBaseAlpha; // at 0x14

    //! Stopping point of inward animation
    EGG::Vector3f mInPosition; // at 0x18
    //! Stopping point of outward animation
    EGG::Vector3f mOutPosition; // at 0x24

public:
    //! Linked-list node
    NW4R_UT_LIST_LINK_DECL(); // at 0x30

private:
    static const u32* lbl_804BF588;
    static const u32 lbl_804C1750[];
};

//! @}

#endif
