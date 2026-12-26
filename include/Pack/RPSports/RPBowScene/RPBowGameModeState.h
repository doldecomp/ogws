#ifndef RP_SPORTS_BOW_GAME_MODE_STATE_H
#define RP_SPORTS_BOW_GAME_MODE_STATE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

struct DebugOverlaySettings {
    // total size: 0x34
    u8 pad_0x0[0x1];   // offset 0x0, size 0x1
    u8 showScore;      // offset 0x1, size 0x1
    u8 pad_0x2[0x2];   // offset 0x2, size 0x2
    u8 field_0x4;      // offset 0x4, size 0x1
    u8 field_0x5;      // offset 0x5, size 0x1
    u8 pad_0x6[0x2];   // offset 0x6, size 0x2
    u8 field_0x8;      // offset 0x8, size 0x1
    u8 pad_0x9[0x1];   // offset 0x9, size 0x1
    u8 field_0xA;      // offset 0xA, size 0x1
    u8 field_0xB;      // offset 0xB, size 0x1
    u8 pad_0xC[0x2];   // offset 0xC, size 0x2
    u8 showDebugA;     // offset 0xE, size 0x1
    u8 pad_0xF[0x4];   // offset 0xF, size 0x4
    u8 showDebugB;     // offset 0x13, size 0x1
    u8 pad_0x14[0x1];  // offset 0x14, size 0x1
    u8 showDebugC;     // offset 0x15, size 0x1
    u8 pad_0x16[0x2];  // offset 0x16, size 0x2
    u8 showDebugD;     // offset 0x18, size 0x1
    u8 field_0x19;     // offset 0x19, size 0x1
    u8 pad_0x1A[0x8];  // offset 0x1A, size 0x8
    u8 field_0x22;     // offset 0x22, size 0x1
    u8 field_0x23;     // offset 0x23, size 0x1
    u8 pad_0x24[0x4];  // offset 0x24, size 0x4
    int field_0x28;    // offset 0x28, size 0x4
    u8 pad_0x2C[0x4];  // offset 0x2C, size 0x4
    int counter;       // offset 0x30, size 0x4
};

struct UnkModeVal5 {
    void* vtable;      // offset 0x0, size 0x4
    void* unkPtr_0x4;  // offset 0x4, size 0x4
    u8 pad_0x8[0x64];  // offset 0x8, size 0x64
    void* field_0x6C;  // offset 0x6C, size 0x4
};

struct RPBowGameModeState {
    // total size: 0x84
    DebugOverlaySettings current;   // offset 0x0, size 0x34
    DebugOverlaySettings previous;  // offset 0x34, size 0x34

    // Either a RPBowScoreManager or DebugOverlaySub2 can be stored here for some reason.
    void* modeVal1;                 // offset 0x68, size 0x4
    void* modeVal2;                 // offset 0x6C, size 0x4
    void* modeVal3;                 // offset 0x70, size 0x4
    void* modeVal4;                 // offset 0x74, size 0x4

    // Stores some unknown struct
    UnkModeVal5* modeVal5;          // offset 0x78, size 0x4

    int field_0x7C;                 // offset 0x7C, size 0x4
    void* startupModePtr;           // offset 0x80, size 0x4
};

struct DebugOverlaySub1 {
    // total size: 0x3E4
    u8 pad_00[0xD8];       // offset 0x0, size 0xD8
    u32 trackingValue1;    // offset 0xD8, size 0x4
    u8 pad_DC[0x304];      // offset 0xDC, size 0x304
    float trackingValue2;  // offset 0x3E0, size 0x4
};

struct DebugOverlaySub2 {
    // total size: 0xE4
    u8 pad_00[0x10];        // offset 0x0, size 0x10
    u32 validCount;         // offset 0x10, size 0x4
    u8 isValidArray[0xCC];  // offset 0x14, size 0xCC
    float trackingValue3;   // offset 0xE0, size 0x4
};

//! @}

#endif
