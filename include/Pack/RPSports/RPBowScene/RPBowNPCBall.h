#ifndef RP_SPORTS_BOW_NPCBALL_H
#define RP_SPORTS_BOW_NPCBALL_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowObjBase.h>
#include <Pack/RPSports/RPBowScene/RPBowModelPair.h>

//! @addtogroup rp_bow
//! @{

struct BallReturnBall {
    // total size: 0x28
    nw4r::math::VEC3 mPos;        // offset 0x0, size 0xC
    nw4r::math::VEC3 unkVec_0xC;  // offset 0xC, size 0xC
    float mSpeed;                 // offset 0x18, size 0x4
    float mAngle;                 // offset 0x1C, size 0x4
    float mRepulsionForce;        // offset 0x20, size 0x4
    bool mClaimedByNPC;           // offset 0x24, size 0x1
    bool mIsOnRack;               // offset 0x25, size 0x1
    char pad_0x26[0x2];           // offset 0x26, size 0x2
};

class RPBowNPCBall : public RPBowObjBase, public IRPSysHostIOSocket {
public:
    // total size: 0xDC
    virtual ~RPBowNPCBall();
    virtual void resetScene();
    virtual void draw(void* pCtx);
    virtual void update();

    RPGrpModelPair mModels[4];    // offset 0x8, size 0x20
    s32 mSlotIndices[4];          // offset 0x28, size 0x10
    int mRackIndex;               // offset 0x38, size 0x4
    BallReturnBall mBalls[4];     // offset 0x3C, size 0xA0 (Order: Blue, Red, Green, Yellow)

    void initBallReturnRack(s32 index);
    void initBallSlotResources(s32 index, RPGrpModel* realModel, RPGrpModel* reflectionModel, s32 slotIndex);
    int selectBallForNPC();
    void removeBallFromRack(s32 index);
    u8 isBallOnRack(s32 index);
    void spawnBallOnRack(s32 index);
    void releaseBallFromNPC(s32 index);
    s32 getBallSlotIndex(s32 index);
};

struct BallReturnRackConstants {
    // total size: 0x3C
    nw4r::math::VEC3 mPositionOffsets[4];  // offset 0x0, size 0x30
    float mHeightLimit;                    // offset 0x30, size 0x4
    float mRepulsionThreshold;             // offset 0x34, size 0x4
    float mGravity;                        // offset 0x38, size 0x4
};

extern BallReturnRackConstants gBallReturnRackConstants;

//! @}

#endif
