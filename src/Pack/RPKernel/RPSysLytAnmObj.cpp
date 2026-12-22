#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

/**
 * @brief Constructor
 */
RPSysLytAnmObj::RPSysLytAnmObj() {
    mFrameCtrl.init(1);
    mpAnimTrans = NULL;
    mNumAnimLinks = 0;
    mpAnimLinks = NULL;
}

/**
 * @brief Updates this animation's state
 */
void RPSysLytAnmObj::calc() {
#if defined(VERSION_RSPE01_00)
    mpAnimTrans->SetFrame(mFrameCtrl.getFrame());
    mFrameCtrl.update();

#elif defined(VERSION_RSPE01_01)
    // Maybe the update order fix was too risky to retroactively apply?
    switch (RP_GET_INSTANCE(RPSysProjectLocal)->getPackType()) {
    case RPSysSceneCreator::cPackType_SportsPack:
    case RPSysSceneCreator::cPackType_PartyPack: {
        mpAnimTrans->SetFrame(mFrameCtrl.getFrame());
        mFrameCtrl.update();
        break;
    }

    /* RPSysSceneCreator::cPackType_HealthPack */
    /* RPSysSceneCreator::cPackType_MusicPack */
    default: {
        mFrameCtrl.update();
        mpAnimTrans->SetFrame(mFrameCtrl.getFrame());
        break;
    }
    }

#endif
}

/**
 * @brief Starts playing this animation from the specified frame
 *
 * @param frame Starting frame (-1 to play from the current frame)
 */
void RPSysLytAnmObj::play(s16 frame) {
    if (frame < 0) {
        frame = mFrameCtrl.getFrame();
    }

    reset();
    mFrameCtrl.setFrame(frame);
    mFrameCtrl.play();
}

/**
 * @brief Initializes this animation
 *
 * @param frame Starting frame
 * @param frameNum Number of frames to animate
 * @param playMode Animation policy
 */
void RPSysLytAnmObj::init(s16 frame, s16 frameNum,
                          RPSysFrameCtrl::EPlayMode playMode) {
    mFrameCtrl.init(frameNum);
    mFrameCtrl.setStartFrame(frame);
    mFrameCtrl.setPlayMode(playMode);
    mFrameCtrl.play();
}

/**
 * @brief Gets the number of frames in this animation
 */
f32 RPSysLytAnmObj::getFrameMax() {
    return mpAnimTrans->GetFrameMax();
}
