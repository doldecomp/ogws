#ifndef RP_SPORTS_BOW_WAIT_PLAYER_H
#define RP_SPORTS_BOW_WAIT_PLAYER_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowObjBase.h>
#include <Pack/RPSports/RPBowScene/RPBowNpcIdleState.h>

//! @addtogroup rp_bow
//! @{

class RPBowWaitPlayer : public RPBowObjBase, public IRPSysHostIOSocket {
public:
    // total size: 0x78
    virtual ~RPBowWaitPlayer();  // offset 0x0, size 0x4
    virtual void resetScene();
    virtual void draw(void* pCtx);
    virtual void update();
    RPSysKokeshi* mKokeshis[2];     // offset 0x8, size 0x8
    u32 index;                      // offset 0x10, size 0x4
    nw4r::math::VEC3 pos;           // offset 0x14, size 0xC
    nw4r::math::VEC3 rot;           // offset 0x20, size 0xC
    u8 isVisible;                   // offset 0x2C, size 0x1
    u8 pad_0x2D[0x3];               // offset 0x2D, size 0x3
    NpcIdleState npcIdleState;      // offset 0x30, size 0x48

    void init(RPSysKokeshi* realKokeshi, RPSysKokeshi* reflectionKokeshi, int index);
    void hideActiveBowler();
};

//! @}

#endif
