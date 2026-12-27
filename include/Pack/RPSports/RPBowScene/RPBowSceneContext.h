#ifndef RP_SPORTS_BOW_SCENE_CONTEXT_H
#define RP_SPORTS_BOW_SCENE_CONTEXT_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowPinStatus.h>

//! @addtogroup rp_bow
//! @{

struct SceneContext {
    // total size: 0xC64
    u8 pad_0x0[0x4];      // offset 0x0, size 0x4
    u32 mUnk4;            // offset 0x4, size 0x4
    u8 pad_0x8[0x2C];     // offset 0x8, size 0x2C
    u8 mUnk34;            // offset 0x34, size 0x1
    u8 pad_0x35[0x3];     // offset 0x35, size 0x3
    u8 pad_0x38[0xBE4];   // offset 0x38, size 0xBE4
    u8 mUnkC1C;           // offset 0xC1C, size 0x1
    u8 pad_0xC1D[0x3];    // offset 0xC1D, size 0x3
    PinStatus pinStatus;  // offset 0xC20, size 0x14
    u8 mUnkC34;           // offset 0xC34, size 0x1
    u8 pad_0xC35[0x3];    // offset 0xC35, size 0x3
    s32 field_0xC38;      // offset 0xC38, size 0x4
    s32 field_0xC3C;      // offset 0xC3C, size 0x4
    s32 field_0xC40;      // offset 0xC40, size 0x4
    u8 mUnkC44;           // offset 0xC44, size 0x1
    u8 unkC45[10];        // offset 0xC45, size 0xA
    u8 pad_0xC4F[0x1];    // offset 0xC4F, size 0x1
    s32 unkC50;           // offset 0xC50, size 0x4
    u8 mUnkC54;           // offset 0xC54, size 0x1
    bool mNoPinsRemaining;           // offset 0xC55, size 0x1
    u8 pad_0xC56[0x2];    // offset 0xC56, size 0x2
    s32 field_0xC58;      // offset 0xC58, size 0x4
    u8 pad_0xC5C[0x1];    // offset 0xC5C, size 0x1
    u8 mUnkC5D;           // offset 0xC5D, size 0x1
    u8 pad_0xC5E[0x2];    // offset 0xC5E, size 0x2
    s32 unkC60;           // offset 0xC60, size 0x4
};

//! @}

#endif
