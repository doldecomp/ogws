#ifndef RP_SPORTS_BOW_LANE_MANAGER_H
#define RP_SPORTS_BOW_LANE_MANAGER_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

struct CameraProjection;
class RPBowCamera;
class RPBowLane;
class RPBowObjManager;

//! @addtogroup rp_bow
//! @{

class RPBowLaneManager {
public:
    // total size: 0x24
    u8 pad_00[0x04];         // offset 0x0, size 0x4
    RPBowLane* pLanes[7];  // offset 0x4, size 0x1C
    u8 isInitialized;        // offset 0x20, size 0x1
    u8 field_0x21;           // offset 0x21, size 0x1
    u8 pad_22[0x2];          // offset 0x22, size 0x2

    void initializeLaneContexts(RPBowObjManager* objectManager);
    void initializeBallManagerLanes();
    void setupBallManagerLaneObjects(void* arg1, void* arg2);
    void resetLanePinsAndAnimations();
    void setLaneUnknownState(int value);
    void updateBallsPhysics();
    void tickNpcLanes();
    void updateLaneItems(RPBowCamera* transform, CameraProjection* pObj, RPBowObjManager* pObjectManager, bool isPlayerTurn);
    void updateBallsMdl(RPBowObjManager* pObjectManager);
};

//! @}

#endif
