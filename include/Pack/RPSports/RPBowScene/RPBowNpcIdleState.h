#ifndef RP_SPORTS_BOW_NPC_IDLE_STATE_H
#define RP_SPORTS_BOW_NPC_IDLE_STATE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

struct NpcIdleStateSub {
    // total size: 0x3C
    int idleState;           // offset 0x0, size 0x4
    int frameCounter;        // offset 0x4, size 0x4
    int unk_0x8;             // offset 0x8, size 0x4
    float targetRotation;    // offset 0xC, size 0x4
    float rotationSpeed;     // offset 0x10, size 0x4
    nw4r::math::VEC3 pos;    // offset 0x14, size 0xC
    s32 bouncesRemaining;    // offset 0x20, size 0x4
    float bounceVelocity;    // offset 0x24, size 0x4
    s32 unk_countdown_0x28;  // offset 0x28, size 0x4
    u8 field_0x2C;           // offset 0x2C, size 0x1
    u8 pad_0x2D[3];          // offset 0x2D, size 0x3
    float field_0x30;        // offset 0x30, size 0x4
    float field_0x34;        // offset 0x34, size 0x4
    u8 field_0x38;           // offset 0x38, size 0x1
    u8 pad_0x39[3];          // offset 0x39, size 0x3
};

struct NpcIdleState {
    // total size: 0x48
    void* vtable;         // offset 0x0, size 0x4
    int unk_0x04;         // offset 0x4, size 0x4
    int unk_0x08;         // offset 0x8, size 0x4
    NpcIdleStateSub sub;  // offset 0xC, size 0x3C
};

//! @}

#endif
