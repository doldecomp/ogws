#ifndef RP_SPORTS_BOW_SCORE_MANAGER_H
#define RP_SPORTS_BOW_SCORE_MANAGER_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowPinStatus.h>

struct ControllerWrapperManager;

//! @addtogroup rp_bow
//! @{

struct BowlingRoundData {
    // total size: 0x4C
    u8 throws[3];          // offset 0x0, size 0x3
    u8 pad_0x03[0x1];      // offset 0x3, size 0x1
    int roundScore;        // offset 0x4, size 0x4
    u8 field_0x08;         // offset 0x8, size 0x1
    u8 pad_0x9[0x3];       // offset 0x9, size 0x3
    u8 pad_0x0C[0x4];      // offset 0xC, size 0x4
    PinStatus bonuses[3];  // offset 0x10, size 0x3C
};

class RPBowScoreManager {
public:
    // total size: 0xDC0

    virtual int getMaxIter();      // offset 0x8 vtable call
    virtual int getPlayerIndex();  // offset 0xC vtable call

    void* unkPtr_0x4;                      // offset 0x4, size 0x4
    int currentRound;                      // offset 0x8, size 0x4
    int currentRoundThrow;                 // offset 0xC, size 0x4
    int field_0x10;                        // offset 0x10, size 0x4
    int field_0x14;                        // offset 0x14, size 0x4
    int field_0x18;                        // offset 0x18, size 0x4
    u8 wasStrike;                          // offset 0x1C, size 0x1
    u8 wasSpare;                           // offset 0x1D, size 0x1
    u8 pad_0x1E[0x2];                      // offset 0x1E, size 0x2
    int recentPinsKnocked;                 // offset 0x20, size 0x4
    u8 field_0x24;                         // offset 0x24, size 0x1
    u8 pad_0x25[0x3];                      // offset 0x25, size 0x3
    ControllerWrapperManager* cwm;         // offset 0x28, size 0x4
    u8 pad_0x2C[0x4];                      // offset 0x2C, size 0x4
    int consecutiveStrikes;                // offset 0x30, size 0x4
    int field_0x34;                        // offset 0x34, size 0x4
    PinStatus prevBonuses1[2];             // offset 0x38, size 0x28
    float unkFloat_0x60;                   // offset 0x60, size 0x4
    float unkFloat_0x64;                   // offset 0x64, size 0x4
    float unkFloat_0x68;                   // offset 0x68, size 0x4
    float unkFloat_0x6C;                   // offset 0x6C, size 0x4
    float unkFloat_0x70;                   // offset 0x70, size 0x4
    PinStatus prevBonuses2[3];             // offset 0x74, size 0x3C
    BowlingRoundData playerFrames[4][11];  // offset 0xB0, size 0xD10

    void fn_8032B3AC();
    float calcNewSkill(u32 playerIdx, float currentSkill);
    void fn_8032AE9C();
    float fn_8032AE54();
};

//! @}

#endif
