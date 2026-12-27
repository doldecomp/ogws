#include <Pack/RPSports/RPBowScene/RPBowLane.h>
#include <Pack/RPSports/RPBowScene/RPBowPhysics.h>
#include <Pack/RPSports/RPBowScene/RPBowPinsetter.h>

#define SWEEPER_BALL_Z_TRIGGER -192.0f
#define SWEEPER_FRAME_LIFT_PINS 0x73
#define SWEEPER_FRAME_START_SWEEP 0xAF
#define SWEEPER_FRAME_PLACE_PINS 0xF5
#define SWEEPER_FRAME_END 0x1B8

/**
 * @brief Resets the pin setter state
 *
 * @param isNewRack Flag indicating if this is a new rack
 */
void RPBowLane::resetPinSetterState(u8 isNewRack) {
    memset(&setterAnimation, 0, 0x10);
    setterAnimation.isNewRack = isNewRack;

    RPBowPinsetter* pSetter = pPinSetter;
    pSetter->mSequencePhase = 0;
    pSetter->mPrimaryState = 0;
    pSetter->mFrameTimer = 0.0f;
}

/**
 * @brief Triggers the pin setter animation sequence
 *
 * @param spawnNewRack Flag indicating if a new rack should be spawned
 */
void RPBowLane::triggerPinSetter(int spawnNewRack) {
    if (setterAnimation.sequenceFrameCount == 0) {
        setterAnimation.sequenceFrameCount = 1;
        if (spawnNewRack != 0) {
            setterAnimation.isNewRack = 1;
        }
    }
}

static inline void placeNewPin(PinPhysicsBody* pBody, nw4r::math::VEC3 pos) {
    pBody->state.position = pos;
    pBody->state.basisX = nw4r::math::VEC3(1.0f, 0.0f, 0.0f);
    pBody->state.basisY = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);
    pBody->state.basisZ = nw4r::math::VEC3(0.0f, 0.0f, 1.0f);
}

/**
 * @brief Updates the pin setter state and animations
 *
 * @return 1 on success, otherwise 0
 */
int RPBowLane::updatePinSetter() {
    int currentAnimMode = throwContext.animationMode;
    setterAnimation.animOffsetZ = 0.0f;
    setterAnimation.animRotationY = -180.5f;

    if (currentAnimMode == 2) {
        return 1;
    }

    int sequenceFrame = setterAnimation.sequenceFrameCount;
    if (sequenceFrame == 0) {
        for (int i = 0; i < pinCount; i++) {
            pPinManager->pPinBodies[i]->mode = PinPhysicsBody::MODE_FREE;
        }

        nw4r::math::VEC3 ballPos(throwContext.ballMtx._03,
                                 throwContext.ballMtx._13,
                                 throwContext.ballMtx._23);

        if (ballPos.z < SWEEPER_BALL_Z_TRIGGER) {
            pPinSetter->mSequencePhase = 1;
        }
        return 1;
    }

    if (currentAnimMode != 0) {
        return 1;
    }

    if (sequenceFrame == 1 && setterAnimation.isNewRack == 0) {
        pPinSetter->mSequencePhase = 2;
    }

    if (setterAnimation.sequenceFrameCount == SWEEPER_FRAME_LIFT_PINS && setterAnimation.isNewRack == 0) {
        for (int i = 0; i < pinCount; i++) {
            if (pPinManager->pPinBodies[i]->fallen == 0) {
                pPinManager->pPinBodies[i]->mode = PinPhysicsBody::MODE_LIFT;
            }
        }
    }

    if (setterAnimation.sequenceFrameCount == SWEEPER_FRAME_START_SWEEP) {
        pPinSetter->mSequencePhase = 3;
    }

    if (setterAnimation.sequenceFrameCount > SWEEPER_FRAME_START_SWEEP) {
        setterAnimation.animOffsetZ = 0.28f * ((float)setterAnimation.sequenceFrameCount - (float)SWEEPER_FRAME_START_SWEEP);
    }

    if (setterAnimation.sequenceFrameCount == SWEEPER_FRAME_PLACE_PINS && setterAnimation.isNewRack == 0) {
        for (int i = 0; i < pinCount; i++) {
            if (pPinManager->pPinBodies[i]->fallen == 0) {
                pPinManager->pPinBodies[i]->mode = PinPhysicsBody::MODE_LOWER;
            }
        }
    }

    if (setterAnimation.sequenceFrameCount == SWEEPER_FRAME_PLACE_PINS && setterAnimation.isNewRack != 0) {
        for (int i = 0; i < pinCount; i++) {
            pPinManager->pPinBodies[i]->reset();

            pPinManager->pPinBodies[i]->isActive = 1;

            PinPhysicsBody* pBody = pPinManager->pPinBodies[i];
            placeNewPin(pBody, nw4r::math::VEC3(pBody->homePosition.x, 8.0f,
                                                pBody->homePosition.z));
            pPinManager->pPinBodies[i]->mode = PinPhysicsBody::MODE_LOWER;
        }
    }

    setterAnimation.sequenceFrameCount++;
    return 1;
}

/**
 * @brief Tests whether the pin setter is currently active
 *
 * @return 1 if active, 0 otherwise
 */
int RPBowLane::isPinSetterActive() {
    int frame = setterAnimation.sequenceFrameCount;
    if (frame != 0 && frame < SWEEPER_FRAME_END) {
        return 1;
    }
    return 0;
}

/**
 * @brief Unknown function (stubbed)
 */
void RPBowLane::fn_803345F0() {
    ;
}
