#ifndef RP_KERNEL_FRAME_CTRL_H
#define RP_KERNEL_FRAME_CTRL_H
#include <Pack/types_pack.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief Frame animation controller
 */
class RPSysFrameCtrl {
public:
    /**
     * @brief Animation play policy
     */
    enum EPlayMode {
        cPlayMode_OneTime, //!< Animation plays once
        cPlayMode_Rewind,  //!< Animation plays once, then rewinds to the start
        cPlayMode_Loop,    //!< Animation loops indefinitely
    };

public:
    /**
     * @brief Initializes this animation's state
     *
     * @param frameNum Number of frames to animate
     */
    void init(s16 frameNum);

    /**
     * @brief Updates this animation's state
     */
    void update();

    /**
     * @brief Resets this animation's state
     */
    void reset() {
        mFrame = mStartFrame;
        mFlags = 0;
    }

    /**
     * @brief Starts playing this animation from the current frame
     */
    void play() {
        mState = cState_Playing;
    }

    /**
     * @brief Stops playing this animation
     */
    void stop() {
        mState = cState_Stopped;
    }

    /**
     * @brief Tests whether this animation is playing
     */
    bool isPlaying() const {
        return mState == cState_Playing;
    }

    /**
     * @brief Tests whether this animation has finished
     */
    bool isFinished() const {
        return mFlags & cFlag_Finished;
    }

    /**
     * @brief Gets this animation's play policy
     */
    EPlayMode getPlayMode() const {
        return static_cast<EPlayMode>(mPlayMode);
    }
    /**
     * @brief Sets this animation's play policy
     *
     * @param playMode New play policy
     */
    void setPlayMode(EPlayMode playMode) {
        mPlayMode = static_cast<u8>(playMode);
    }

    /**
     * @brief Gets this animation's starting frame
     */
    s16 getStartFrame() const {
        return mStartFrame;
    }
    /**
     * @brief Sets this animation's starting frame
     *
     * @param frame New starting frame
     */
    void setStartFrame(s16 frame) {
        mStartFrame = frame;
        mFrame = frame;
    }

    /**
     * @brief Gets this animation's ending frame
     */
    s16 getEndFrame() const {
        return mEndFrame;
    }
    /**
     * @brief Sets this animation's ending frame
     *
     * @param frame New ending frame
     */
    void setEndFrame(s16 frame) {
        mEndFrame = frame;
    }

    /**
     * @brief Gets the length of this animation
     */
    s32 getLength() const {
        return getEndFrame() - getStartFrame();
    }

    /**
     * @brief Gets this animation's loop offset frame
     */
    s16 getLoopFrame() const {
        return mLoopFrame;
    }
    /**
     * @brief Sets this animation's loop offset frame
     *
     * @param frame New loop offset frame
     */
    void setLoopFrame(s16 frame) {
        mLoopFrame = frame;
    }

    /**
     * @brief Gets this animation's update rate
     */
    f32 getRate() const {
        return mUpdateRate;
    }
    /**
     * @brief Sets this animation's update rate
     *
     * @param rate New update rate
     */
    void setRate(f32 rate) {
        mUpdateRate = rate;
    }

    /**
     * @brief Gets this animation's current frame
     */
    f32 getFrame() const {
        return mFrame;
    }
    /**
     * @brief Sets this animation's current frame
     *
     * @param frame New frame
     */
    void setFrame(f32 frame) {
        mFrame = frame;
    }

private:
    /**
     * @brief Animation result flags
     */
    enum {
        cFlag_Finished = 1 << 0, //!< Non-looping animation has finished
        cFlag_Looped = 1 << 1,   //!< Animation has looped at least once
    };

    /**
     * @brief Animation state
     */
    enum EState {
        cState_Stopped, //!< Animation will not update
        cState_Playing, //!< Animation will update
    };

private:
    //! Animation play policy
    u8 mPlayMode; // at 0x0
    //! Animation result flags
    u8 mFlags; // at 0x1
    //! Animation current state
    s16 mState; // at 0x2

    //! First frame of this animation's
    s16 mStartFrame; // at 0x4
    //! Last frame of this animation's
    s16 mEndFrame; // at 0x6
    //! Offset to apply when looping
    s16 mLoopFrame; // at 0x8

    //! Animation update speed
    f32 mUpdateRate; // at 0xC
    //! Current animation position
    f32 mFrame; // at 0x10
};

//! @}

#endif
