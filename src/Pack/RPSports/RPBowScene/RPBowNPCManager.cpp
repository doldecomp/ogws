#include <Pack/RPSports/RPBowScene/RPBowLaneManager.h>
#include <Pack/RPSports/RPBowScene/RPBowNPC.h>
#include <Pack/RPSports/RPBowScene/RPBowNPCManager.h>
#include <Pack/RPSports/RPBowScene/RPBowObjManager.h>
#include <Pack/RPUtility/RPUtlRandom.h>

/**
 * @brief Initializes the manager context and its sub-managers
 */
void RPBowNPCManager::initialize() {
    for (int i = 0; i < 6; i++) {
        mpManagers[i] = new RPBowNPC();
        mpManagers[i]->initAudioActors(i);
    }
    mIsEnabled = 0;
}

static inline RPBowNPCBall* GetBallReturn(RPBowObjManager* pManager, int index) {
    return pManager->entities.ballReturns[index];
}

/**
 * @brief Links NPC lanes to ball returns and balls
 *
 * @param pLaneManager Global lane manager instance
 * @param pSceneObjectManager Scene object manager instance
 */
void RPBowNPCManager::linkNpcLanes(RPBowLaneManager* pLaneManager, RPBowObjManager* pSceneObjectManager) {
    for (int i = 0; i < 6; i++) {
        const int sBallReturnMapping[] = { 0, 1, 0, 3, 2, 3 };

        mpManagers[i]->setup(
            pLaneManager->pLanes[i + 1],
            pSceneObjectManager->entities.npcs[i * 3 + 0],
            pSceneObjectManager->entities.npcs[i * 3 + 1],
            pSceneObjectManager->entities.npcs[i * 3 + 2],
            i,
            GetBallReturn(pSceneObjectManager, sBallReturnMapping[i]),
            pSceneObjectManager->entities.balls[i + 1]
        );
    }
}

/**
 * @brief Sets the state flag for all NPC managers
 *
 * @param flag Status value applied to each NPC manager
 */
void RPBowNPCManager::setNpcStateFlags(u8 flag) {
    for (int i = 0; i < 6; i++) {
        mpManagers[i]->setStateFlag(flag);
    }
}

struct WeightedLanes {
    u8 data[15];
};

static const WeightedLanes sTargetLaneWeights = {{
    0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x01, 0x01, 0x01, 0x02,
    0x02, 0x03, 0x03, 0x04, 0x05
}};

/**
 * @brief Updates the six NPC bowling lanes and starts a new NPC turn if permitted
 *
 * @details Lanes closer to the player are heavily preferred when a new NPC is activated.
 * A maximum of 2 NPCs are allowed to be active at once. New NPCs have a 1-in-180 chance to start per frame.
 */
void RPBowNPCManager::updateNpcs() {
    int activeCount = 0;

    for (int i = 0; i < 6; i++) {
        mpManagers[i]->update();

        if (mpManagers[i]->isLaneIdle() == 0) {
            activeCount++;
        }
    }

    if (activeCount >= 2) {
        return;
    }

    int targetLane = -1;

    if ((RPUtlRandom::getU32() % 180) == 0) {
        WeightedLanes weightedLanes = sTargetLaneWeights;
        u32 idx = (u32)(RPUtlRandom::getF32() * 15.0f);
        targetLane = weightedLanes.data[idx];
    }

    if (targetLane != -1) {
        if (mpManagers[targetLane]->isLaneIdle() != 0) {
            mpManagers[targetLane]->activateNpcTurn();
        }
    }
}

/**
 * @brief Prints debug information for all NPC managers
 */
void RPBowNPCManager::debugPrintStates() {
    if (mIsEnabled != 0) {
        for (int i = 0; i < 6; i++) {
            mpManagers[i]->debugPrintNpcState();
        }
    }
}
