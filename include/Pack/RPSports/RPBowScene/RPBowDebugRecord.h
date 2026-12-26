#ifndef RP_SPORTS_BOW_DEBUG_RECORD_H
#define RP_SPORTS_BOW_DEBUG_RECORD_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

struct BallPhysicsState {
    // total size: 0x118
    u8 pad_00[0x10];        // offset 0x0, size 0x10
    f32 previousState[19];  // offset 0x10, size 0x4C
    f32 field_5C;           // offset 0x5C, size 0x4
    u32 unk_60;             // offset 0x60, size 0x4
    f32 currentState[38];   // offset 0x64, size 0x98
    u8 pad_FC[0x18];        // offset 0xFC, size 0x18
    u8 flag_114;            // offset 0x114, size 0x1
    u8 pad_115[3];          // offset 0x115, size 0x3
};

struct RPBowBallHistoryEntry {
    // total size: 0x118
    RPBowBallHistoryEntry();
    ~RPBowBallHistoryEntry();

    u32 unk_0;              // offset 0x0, size 0x4
    f32 currentState[38];   // offset 0x4, size 0x98
    f32 previousState[19];  // offset 0x9C, size 0x4C
    u32 index20A;           // offset 0xE8, size 0x4
    u32 throwCount;         // offset 0xEC, size 0x4
    nw4r::math::VEC3 vec1;  // offset 0xF0, size 0xC
    nw4r::math::VEC3 vec2;  // offset 0xFC, size 0xC
    nw4r::math::VEC3 vec3;  // offset 0x108, size 0xC
    u8 flag_114;            // offset 0x114, size 0x1
    u8 pad_115[3];          // offset 0x115, size 0x3
};

struct ThrowPosState_A {
    // total size: 0x20
    ThrowPosState_A();
    ~ThrowPosState_A();

    u32 field_00;  // offset 0x0, size 0x4
    f32 field_04;  // offset 0x4, size 0x4
    f32 field_08;  // offset 0x8, size 0x4
    f32 field_0C;  // offset 0xC, size 0x4
    f32 field_10;  // offset 0x10, size 0x4
    f32 field_14;  // offset 0x14, size 0x4
    f32 field_18;  // offset 0x18, size 0x4
    f32 field_1C;  // offset 0x1C, size 0x4
};

struct ThrowPosState_B {
    // total size: 0x20
    ThrowPosState_B();

    u32 field_00;           // offset 0x0, size 0x4
    u8 flag_04;             // offset 0x4, size 0x1
    u8 pad_5[3];            // offset 0x5, size 0x3
    nw4r::math::VEC3 vec1;  // offset 0x8, size 0xC
    nw4r::math::VEC3 vec2;  // offset 0x14, size 0xC
};

class RPBowDebugRecord {
public:
    // total size: 0x2C
    u32 unk00;                            // offset 0x0, size 0x4
    ThrowPosState_A* pArray20A;           // offset 0x4, size 0x4
    u32 maxCount;                         // offset 0x8, size 0x4
    RPBowBallHistoryEntry* pEntries;      // offset 0xC, size 0x4
    u32 currentIndex;                     // offset 0x10, size 0x4
    RPBowBallHistoryEntry* pActiveEntry;  // offset 0x14, size 0x4
    u32 maxCount8;                        // offset 0x18, size 0x4
    u32 index20A;                         // offset 0x1C, size 0x4
    u32 limit20B;                         // offset 0x20, size 0x4
    u32 index20B;                         // offset 0x24, size 0x4
    ThrowPosState_B* pArray20B;           // offset 0x28, size 0x4

    bool isActiveEntryNull();
    void allocate(u32 count);
    void reset();
    void recordState(BallPhysicsState* pSrc);
    void setVectors(nw4r::math::VEC3* pVec1, nw4r::math::VEC3* pVec2, nw4r::math::VEC3* pVec3);
    void addThrowPosStateA(ThrowPosState_A* pSrcArr, int count);
    void addThrowPosStateB(u8 val1, nw4r::math::VEC3* pVec1, nw4r::math::VEC3* pVec2);
};

//! @}

#endif
