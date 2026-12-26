#ifndef RP_SPORTS_BOW_NPCMOVE_H
#define RP_SPORTS_BOW_NPCMOVE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

class RPBowNPCMove : public IRPSysHostIOSocket {
public:
    // total size: 0x1C
    virtual ~RPBowNPCMove();

    s32 laneIdx;                      // offset 0x4, size 0x4
    s32 npcIdx;                       // offset 0x8, size 0x4
    u8 isMovementComplete;            // offset 0xC, size 0x1
    u8 pad0D[3];                      // offset 0xD, size 0x3
    nw4r::math::VEC3 returnStartPos;  // offset 0x10, size 0xC

    void fn_80346E5C();
    nw4r::math::VEC3 calculateLaneSeatCenter() const;
    void initNpcMovementState(int laneIdx, int npcIdx);
    void setNpcReturnStartPos(const nw4r::math::VEC3 *pCurrentPos);
};

//! @}

#endif
