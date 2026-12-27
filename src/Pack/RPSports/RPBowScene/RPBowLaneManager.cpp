#include <Pack/RPSports/RPBowScene/RPBowBallModel.h>
#include <Pack/RPSports/RPBowScene/RPBowCamera.h>
#include <Pack/RPSports/RPBowScene/RPBowLane.h>
#include <Pack/RPSports/RPBowScene/RPBowLaneManager.h>
#include <Pack/RPSports/RPBowScene/RPBowObjManager.h>
#include <Pack/RPSports/RPBowScene/RPBowPhysics.h>
#include <Pack/RPSports/RPBowScene/RPBowPinModel.h>
#include <Pack/RPSports/RPBowScene/RPBowPinStatus.h>

/**
 * @brief Pin target offsets
 * @details Controls where the triangle of pins is set up.
 */
float gLaneXOffsets[8] = {
    0,
    -16.1,
    17.6,
    -33.75,
    33.6,
    -49.85,
    51.15,
    0
};

extern void* lbl_803CA5F0[];

// Extern Functions
void fn_803295D0(LaneBvhData* pBvhData, void* pArg1, void* pArg2);

/**
 * @brief Creates and initializes the seven lane contexts
 *
 * @param objectManager Scene object manager
 */
void RPBowLaneManager::initializeLaneContexts(RPBowObjManager* objectManager) {
    for (int i = 0; i < 7; i++) {
        RPBowLane* ctx = new RPBowLane();
        pLanes[i] = ctx;
        ctx->fn_80327858(0, 10, gLaneXOffsets[i], objectManager->entities.setters[i]);
    }
}

/**
 * @brief Tests whether the ball's X position falls inside the hit-box radius of any lane boundary
 *
 * @param pBallXPos Ball's X position
 * @param radius Hit-box radius
 * @return True if the ball intersects with a lane boundary, false otherwise
 */
bool CheckBallLaneIntersection(float* pBallXPos, float radius) {
    for (int i = 0; i < 7; i++) {
        if (*pBallXPos > gLaneXOffsets[i] - radius && *pBallXPos < radius + gLaneXOffsets[i]) {
            return true;
        }
    }
    return false;
}

/**
 * @brief Initializes the context state and logic for all 7 lanes
 */
void RPBowLaneManager::initializeBallManagerLanes() {
    for (int i = 0; i < 7; i++) {
        pLanes[i]->fn_803277B4();
    }
}

/**
 * @brief Submits parameters to setup secondary components attached to each lane and flags the manager as initialized
 *
 * @param pArg1 First setup parameter
 * @param pArg2 Second setup parameter
 */
void RPBowLaneManager::setupBallManagerLaneObjects(void* pArg1, void* pArg2) {
    for (int i = 0; i < 7; i++) {
        fn_803295D0(pLanes[i]->pLaneBvhData, pArg1, pArg2);
    }
    isInitialized = 1;
}

/**
 * @brief Resets the pin layout mask to a fresh set of 10 standing pins for all 7 lanes
 */
void RPBowLaneManager::resetLanePinsAndAnimations() {
    for (int i = 0; i < 7; i++) {
        RPBowLane* pLane = pLanes[i];
        PinStatus status;
        status.pinBits[3] = -1;
        status.pinBits[2] = -1;
        status.pinBits[1] = -1;
        status.pinBits[0] = -1;
        status.pinCount = 10;

        pLane->fn_80327330(&status);
        pLanes[i]->resetPinSetterState(0);
    }
    field_0x21 = 0;
}

/**
 * @brief Pushes target state updates to all lanes
 *
 * @param value Target state value
 */
void RPBowLaneManager::setLaneUnknownState(int value) {
    for (int i = 0; i < 7; i++) {
        pLanes[i]->laneStateTarget = value;
    }
}

/**
 * @brief Ensures lane position offsets are correctly pushed to memory
 * @details Computes ball physics on NPC lanes, and skips computing it on the player lane unless conditions dictate otherwise.
 */
void RPBowLaneManager::updateBallsPhysics() {
    for (int i = 0; i < 7; i++) {
        pLanes[i]->laneXOffset = gLaneXOffsets[i];
        if (i != 0 || field_0x21 == 0) {
            pLanes[i]->fn_80327218();
        }
    }
}

/**
 * @brief Executes a sub-tick physics/state update on the player lane and all 6 NPC lanes
 */
void RPBowLaneManager::tickNpcLanes() {
    for (int i = 0; i < 7; i++) {
        pLanes[i]->fn_80325154();
    }
}

static inline void setPinMatrix(nw4r::math::MTX34& m,
                                f32 t00, f32 t01, f32 t02, f32 t03,
                                f32 t10, f32 t11, f32 t12, f32 t13,
                                f32 t20, f32 t21, f32 t22, f32 t23) {
    m._00 = t00; m._01 = t01; m._02 = t02; m._03 = t03;
    m._10 = t10; m._11 = t11; m._12 = t12; m._13 = t13;
    m._20 = t20; m._21 = t21; m._22 = t22; m._23 = t23;
}

static inline nw4r::math::MTX34* getPinMatrix(RPBowLane* pLane, int index, int count,
                                              nw4r::math::MTX34& mtx) {
    if (index >= count) {
        nw4r::math::MTX34 identity;
        MTX34Identity(&identity);
        mtx = identity;
        return &mtx;
    } else {
        const PhysicsBodyState& s = pLane->pPinManager->pPinBodies[index]->state;
        // The body's local axes are the columns of its world transform.
        setPinMatrix(mtx,
                     s.basisX.x, s.basisY.x, s.basisZ.x, s.position.x,
                     s.basisX.y, s.basisY.y, s.basisZ.y, s.position.y,
                     s.basisX.z, s.basisY.z, s.basisZ.z, s.position.z);
        return &mtx;
    }
}

/**
 * @brief Update the active pin models on the player lane and six NPC lanes.
 */
void RPBowLaneManager::updateLaneItems(RPBowCamera* transform, CameraProjection* pObj, RPBowObjManager* pObjectManager, bool isPlayerTurn) {
    if (isInitialized == 0) return;

    nw4r::math::MTX34* pResultMtx = pObjectManager->processCamera(pObj, transform);

    for (int i = 0; i < 7; i++) {
        RPBowPinModel* pinManager = pObjectManager->entities.pinManagers[i];
        int validCount = 0;

        for (int j = 0; j < 10; j++) {
            RPBowLane* pLane = pLanes[i];
            int limit = pLane->pinCount;
            u8 isValid;

            if (j >= limit) {
                isValid = 0;
            } else {
                PinPhysicsBody* pBody = pLane->pPinManager->pPinBodies[j];
                isValid = pBody->isActive;
            }

            if (isValid != 0) {
                nw4r::math::MTX34 mtx;
                nw4r::math::MTX34* pMtx = getPinMatrix(pLane, j, limit, mtx);
                BOOL skipReflectionAdjustment = FALSE;
                if (i == 0 && isPlayerTurn != 0) {
                    skipReflectionAdjustment = TRUE;
                }

                pinManager->calculatePinTransforms(validCount, pLanes[i]->VF_0x14(),
                                                    pResultMtx, pMtx, skipReflectionAdjustment);
                validCount++;
            }
        }
        pinManager->hideExcessPins(validCount);
    }
}

/**
 * @brief Applies physics matrix translations onto the game's ball models
 * @details Also artificially moves the ball out of view bounds (y = 9999.0f) if it falls completely below the floor bounds.
 *
 * @param pObjectManager Scene object manager for balls
 */
void RPBowLaneManager::updateBallsMdl(RPBowObjManager* pObjectManager) {
    for (int i = 0; i < 7; i++) {
        RPBowLane* pLane = pLanes[i];
        RPBowBallModel* pBall = pObjectManager->entities.balls[i];

        nw4r::math::MTX34 mtx = pLane->throwContext.ballMtx;
        if (mtx._23 < -210.0f) {
            mtx._23 = 9999.0f;
        }

        float field_110 = gBowlingPhysicsData.field_110;
        pBall->mtx = mtx;
        pBall->field_0x74 = field_110;
    }
}
