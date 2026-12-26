#ifndef RP_SPORTS_BOW_PLAYER_H
#define RP_SPORTS_BOW_PLAYER_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

struct SubNpcLaneData {
    // total size: 0x5C
    u32 mState;       // offset 0x0, size 0x4
    int mTimer;       // offset 0x4, size 0x4
    float field_0x8;  // offset 0x8, size 0x4
    u8 pad_0xC[0x4];  // offset 0xC, size 0x4
    float mScale;     // offset 0x10, size 0x4
    float mOffsetZ;   // offset 0x14, size 0x4
    float mRotY;      // offset 0x18, size 0x4
    float mOffsetX;   // offset 0x1C, size 0x4
    float field_0x20; // offset 0x20, size 0x4
    float field_0x24; // offset 0x24, size 0x4
    float field_0x28; // offset 0x28, size 0x4
    u8 pad_0x2C[0x4]; // offset 0x2C, size 0x4
    u8 pad_0x30[0x4]; // offset 0x30, size 0x4
    float field_0x34; // offset 0x34, size 0x4
    u8 pad_0x38[0x4]; // offset 0x38, size 0x4
    u8 pad_0x3C[0x4]; // offset 0x3C, size 0x4
    float field_0x40; // offset 0x40, size 0x4
    u8 pad_0x44[0x4]; // offset 0x44, size 0x4
    float field_0x48; // offset 0x48, size 0x4
    u8 pad_0x4C[0x4]; // offset 0x4C, size 0x4
    u8 pad_0x50[0x4]; // offset 0x50, size 0x4
    u8 flag_0x54;     // offset 0x54, size 0x1
    u8 flag_0x55;     // offset 0x55, size 0x1
    u8 flag_0x56;     // offset 0x56, size 0x1
    u8 flag_0x57;     // offset 0x57, size 0x1
    int field_0x58;   // offset 0x58, size 0x4
};

struct KokeshiGroupPair {
    // total size: 0x8
    RPSysKokeshi* realKokeshi;       // offset 0x0, size 0x4
    RPSysKokeshi* reflectionKokeshi; // offset 0x4, size 0x4
};

class RPBowPlayer : public IRPSysHostIOSocket {
public:
    // total size: 0x130
    virtual ~RPBowPlayer();
    virtual void VF_0x08();    // vtable index 2 (offset 0x8)
    virtual void VF_0x0C(int); // vtable index 3 (offset 0xC)

    void* unkPtr_0x04;           // offset 0x4, size 0x4
    u32 mCurrentGroup;           // offset 0x8, size 0x4
    float field_0x0C;            // offset 0xC, size 0x4
    float field_0x10;            // offset 0x10, size 0x4
    float field_0x14;            // offset 0x14, size 0x4
    float field_0x18;            // offset 0x18, size 0x4
    float field_0x1C;            // offset 0x1C, size 0x4
    float field_0x20;            // offset 0x20, size 0x4
    float field_0x24;            // offset 0x24, size 0x4
    float field_0x28;            // offset 0x28, size 0x4
    float mWaitTime;             // offset 0x2C, size 0x4
    SubNpcLaneData mSubData;     // offset 0x30, size 0x5C
    KokeshiGroupPair mGroups[4]; // offset 0x8C, size 0x20
    u16 mAnimIdA;                // offset 0xAC, size 0x2
    u16 mAnimIdB;                // offset 0xAE, size 0x2
    float mAnimFrameA;           // offset 0xB0, size 0x4
    float mAnimFrameB;           // offset 0xB4, size 0x4
    u16 mPrevAnimIdA;            // offset 0xB8, size 0x2
    u16 mPrevAnimIdB;            // offset 0xBA, size 0x2
    float mPrevAnimFrameA;       // offset 0xBC, size 0x4
    float mPrevAnimFrameB;       // offset 0xC0, size 0x4
    float mAnimWeightA;          // offset 0xC4, size 0x4
    float mAnimWeightB;          // offset 0xC8, size 0x4
    float field_0xCC;            // offset 0xCC, size 0x4
    float field_0xD0;            // offset 0xD0, size 0x4
    u16 field_0xD4;              // offset 0xD4, size 0x2
    u16 field_0xD6;              // offset 0xD6, size 0x2
    u16 field_0xD8;              // offset 0xD8, size 0x2
    u8 pad_0xDA[0x2];            // offset 0xDA, size 0x2
    nw4r::math::VEC3 mSpawnPos;  // offset 0xDC, size 0xC
    float field_0xE8;            // offset 0xE8, size 0x4
    float field_0xEC;            // offset 0xEC, size 0x4
    u8 mFlags[0x4];              // offset 0xF0, size 0x4
    void* unkPtr_0xF4;           // offset 0xF4, size 0x4
    float field_0xF8;            // offset 0xF8, size 0x4
    float field_0xFC;            // offset 0xFC, size 0x4
    float field_0x100;           // offset 0x100, size 0x4
    float field_0x104;           // offset 0x104, size 0x4
    float field_0x108;           // offset 0x108, size 0x4
    float field_0x10C;           // offset 0x10C, size 0x4
    float field_0x110;           // offset 0x110, size 0x4
    float field_0x114;           // offset 0x114, size 0x4
    RPGrpModel* mpExtraModel;    // offset 0x118, size 0x4
    float field_0x11C;           // offset 0x11C, size 0x4
    void* mpModelDataArray[0x4]; // offset 0x120, size 0x10

    void initialize();
    void registerGroups(int index, RPSysKokeshi* realKokeshi,
                        RPSysKokeshi* reflectionKokeshi);
    void setModelData(s16 arg1, s16 arg2, s16 arg3, RPGrpModel* model);
    void setAnimation(u16 indexA, u16 indexB);
    void reset(int arg1, int arg2);
    void startThrow();
    void setVisibility(bool enable);
    void setDrawGroup(u8 drawGroup);
};

//! @}

#endif
