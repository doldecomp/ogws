#ifndef RP_KERNEL_LYT_ANM_OBJ_H
#define RP_KERNEL_LYT_ANM_OBJ_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysFrameCtrl.h>

#include <nw4r/lyt.h>
#include <nw4r/ut.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief Layout animation object
 */
class RPSysLytAnmObj {
    friend class RPSysLayout;

public:
    /**
     * @brief Constructor
     */
    RPSysLytAnmObj();

    /**
     * @brief Updates this animation's state
     */
    void calc();

    /**
     * @brief Starts playing this animation from the beginning
     */
    void play() {
        reset();
        mFrameCtrl.play();
    }

    /**
     * @brief Starts playing this animation from the specified frame
     *
     * @param frame Starting frame (-1 to play from the current frame)
     */
    void play(s16 frame);

    /**
     * @brief Starts playing this animation from its ending frame
     */
    void playFromEnd() {
        play(getFrameMax() - 1.0f);
    }

    /**
     * @brief Initializes this animation
     *
     * @param frame Starting frame
     * @param frameNum Number of frames to animate
     * @param playMode Animation policy
     */
    void init(s16 frame, s16 frameNum, RPSysFrameCtrl::EPlayMode playMode);

    /**
     * @brief Resets this animation's state
     */
    void reset() {
        mFrameCtrl.reset();
    }

    /**
     * @brief Stops playing this animation
     */
    void stop() {
        mFrameCtrl.stop();
    }

    /**
     * @brief Tests whether this animation is playing
     */
    bool isPlaying() const {
        return mFrameCtrl.isPlaying();
    }

    /**
     * @brief Tests whether this animation has finished
     */
    bool isFinished() const {
        return mFrameCtrl.isFinished();
    }

    /**
     * @brief Gets this animation's play policy
     */
    RPSysFrameCtrl::EPlayMode getPlayMode() const {
        return mFrameCtrl.getPlayMode();
    }
    /**
     * @brief Sets this animation's play policy
     *
     * @param playMode New play policy
     */
    void setPlayMode(RPSysFrameCtrl::EPlayMode playMode) {
        mFrameCtrl.setPlayMode(playMode);
    }

    /**
     * @brief Gets this animation's starting frame
     */
    s16 getStartFrame() const {
        return mFrameCtrl.getStartFrame();
    }
    /**
     * @brief Sets this animation's starting frame
     *
     * @param frame New starting frame
     */
    void setStartFrame(s16 frame) {
        mFrameCtrl.setStartFrame(frame);
    }

    /**
     * @brief Gets this animation's ending frame
     */
    s16 getEndFrame() const {
        return mFrameCtrl.getEndFrame();
    }
    /**
     * @brief Sets this animation's ending frame
     *
     * @param frame New ending frame
     */
    void setEndFrame(s16 frame) {
        mFrameCtrl.setEndFrame(frame);
    }

    /**
     * @brief Gets the length of this animation
     */
    s32 getLength() const {
        return mFrameCtrl.getLength();
    }

    /**
     * @brief Gets this animation's loop offset frame
     */
    s16 getLoopFrame() const {
        return mFrameCtrl.getLoopFrame();
    }
    /**
     * @brief Sets this animation's loop offset frame
     *
     * @param frame New loop offset frame
     */
    void setLoopFrame(s16 frame) {
        mFrameCtrl.setLoopFrame(frame);
    }

    /**
     * @brief Gets this animation's update rate
     */
    f32 getRate() const {
        return mFrameCtrl.getRate();
    }
    /**
     * @brief Sets this animation's update rate
     *
     * @param rate New update rate
     */
    void setRate(f32 rate) {
        mFrameCtrl.setRate(rate);
    }

    /**
     * @brief Gets this animation's current frame
     */
    f32 getFrame() const {
        return mFrameCtrl.getFrame();
    }
    /**
     * @brief Sets this animation's current frame
     *
     * @param frame New frame
     */
    void setFrame(f32 frame) {
        mFrameCtrl.setFrame(frame);
    }

    /**
     * @brief Gets the number of frames in this animation
     */
    f32 getFrameMax();

    /**
     * @brief Accesses this animation's frame controller
     */
    RPSysFrameCtrl* getFrameCtrl() {
        return &mFrameCtrl;
    }

private:
    //! Animation transform
    nw4r::lyt::AnimTransform* mpAnimTrans; // at 0x0
    //! Animation controller
    RPSysFrameCtrl mFrameCtrl; // at 0x4

    //! Number of animation contents
    u16 mNumAnimLinks; // at 0x18
    //! Animation contents
    nw4r::lyt::AnimationLink* mpAnimLinks; // at 0x1C

public:
    //! Linked-list node
    NW4R_UT_LIST_LINK_DECL(); // at 0x20
};

//! @}

#endif
