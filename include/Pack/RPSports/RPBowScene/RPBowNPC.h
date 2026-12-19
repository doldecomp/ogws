#ifndef RP_SPORTS_BOW_NPC_H
#define RP_SPORTS_BOW_NPC_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowLane.h>
#include <Pack/RPSports/RPBowScene/RPBowPhysics.h>
#include <Pack/RPSports/RPBowScene/RPBowPinStatus.h>

class RPBowNPCBall;
class RPBowNPCPlayer;

//! @addtogroup rp_bow
//! @{

class RPBowNPC: public IRPSysHostIOSocket {
public:
    // Total Size 0x58. See fn_80332B34
    // vtable                           // offset 0x0, size 0x4
    u32 pad_0x04;                       // offset 0x4, size 0x4
    int mStateId;                       // offset 0x8, size 0x4, 0 = Idle, 1 = Walk to approach area, 2 = Idle at approach area, 3 = Bowl, 4 = Watch ball, 5 = Walk to ball return or seat.
    int mStateTimer;                    // offset 0xC, size 0x4
    bool mHasReleasedBall;              // offset 0x10, size 0x1, Set to 1 the moment the first ball is thrown during a turn.
    bool mIsSecondThrow;                // offset 0x11, size 0x1, Set to 1 the moment the NPC walks up to the approach area on the second turn.
    bool mShouldReturnToSeat;           // offset 0x12, size 0x1, Set to 1 after the pins are knocked down and the NPC turns to walk back to their seat.
    u8 field_0x13;                      // offset 0x13, size 0x1
    RPBowLane* mpLaneContext;         // offset 0x14, size 0x4
    RPBowNPCPlayer* mpNpcs[3];         // offset 0x18, size 0xC
    RPBowNPCPlayer* mpCurrentNpc;      // offset 0x24, size 0x4
    int mLaneIdx;                       // offset 0x28, size 0x4
    int mCurrentNpcIdx;                 // offset 0x2C, size 0x4
    PinStatus mPinStatus;               // offset 0x30, size 0x14
    void* mpSoundAudioMgr;              // offset 0x44, size 0x4
    bool mHasPlayedGutterSfx;           // offset 0x48, size 0x1
    u8 mDisableResultSfx;               // offset 0x49, size 0x1
    u8 field_0x4A;                      // offset 0x4A, size 0x1
    u8 field_0x4B;                      // offset 0x4B, size 0x1
    RPBowNPCBall* mpReturnRack;  // offset 0x4C, size 0x4
    s32 mActiveSubObjIdx;               // offset 0x50, size 0x4
    void* mpSomeAudioStruct;            // offset 0x54, size 0x4

    void initAudioActors(int laneIdx);
    void setup(RPBowLane* pLaneContext, RPBowNPCPlayer* pNpc0, RPBowNPCPlayer* pNpc1, RPBowNPCPlayer* pNpc2, int laneIdx, RPBowNPCBall* pReturnRack, void* pAudioStruct);
    int isLaneIdle();
    void setStateFlag(u8 flag);
    void activateNpcTurn();
    void update();
    void debugPrintNpcState();

    inline RPBowNPC() {
        mPinStatus.pinBits[3] = -1;
        mPinStatus.pinBits[2] = -1;
        mPinStatus.pinBits[1] = -1;
        mPinStatus.pinBits[0] = -1;
        mPinStatus.pinCount = 10;
    }

    nw4r::math::MTX34 getPinWorldMatrix(int pinIndex) const {
        if (pinIndex >= mpLaneContext->pinCount) {
            nw4r::math::MTX34 matrix;
            nw4r::math::MTX34Identity(&matrix);
            return matrix;
        } else {
            PinPhysicsBody* pinData = mpLaneContext->pPinManager->pPinBodies[pinIndex];
            return nw4r::math::MTX34(
                pinData->state.basisX.x, pinData->state.basisY.x, pinData->state.basisZ.x, pinData->state.position.x,
                pinData->state.basisX.y, pinData->state.basisY.y, pinData->state.basisZ.y, pinData->state.position.y,
                pinData->state.basisX.z, pinData->state.basisY.z, pinData->state.basisZ.z, pinData->state.position.z
            );
        }
    }
};

//! @}

#endif
