#ifndef RP_SPORTS_BOW_SEQUENCE_STANDARD_H
#define RP_SPORTS_BOW_SEQUENCE_STANDARD_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowPinStatus.h>

struct ControllerWrapper;
struct ControllerWrapperManager;
class RPBowCamera;
class RPBowChallengeDataManager;
struct RPBowGameModeState;
class RPBowLane;
class RPBowLaneManager;
class RPBowNPCManager;
class RPBowObjManager;
class RPBowPlayer;
class RPBowScoreManager;
struct UnkModeVal5;

//! @addtogroup rp_bow
//! @{

enum BowlingGameStates {
    BOWLING_GAME_STATE_START_GAME_CAMERA_DEMO = 0,  // Initial camera demo at the start of the game
    BOWLING_GAME_STATE_PLAYER_SCORE_VIEW = 1,       // Displaying player scores
    BOWLING_GAME_STATE_MAIN_BOWLING_VIEW = 2,       // Active bowling gameplay (adjusting shot, throwing)
    BOWLING_GAME_STATE_FAILED_BOWL_MESSAGE = 3,     // "Failed to bowl properly" error message
    BOWLING_GAME_STATE_REPLAY = 4,                  // Ball rolling replay
    BOWLING_GAME_STATE_END_GAME_CAMERA_DEMO = 5,    // Final camera demo at the end of the game
    BOWLING_GAME_STATE_UNUSED_6 = 6,                // Unused
    BOWLING_GAME_STATE_SKILL_LEVEL_SCREEN = 7,      // Skill level screen
    BOWLING_GAME_STATE_UNUSED_8 = 8,                // Unused
    BOWLING_GAME_STATE_GAME_FINISHED = 9,           // Game finished screen
};

struct SwingHistoryBuffer {
    // total size: 0x1B8. Confirmed by fn_8031EBC8 in tu5
    float unkFloats_0x0[96];    // offset 0x0, size 0x180
    int field_0x180;            // offset 0x180, size 0x4
    int field_0x184;            // offset 0x184, size 0x4
    int field_0x188;            // offset 0x188, size 0x4
    int unkCounter_0x18C;       // offset 0x18C, size 0x4
    int unkCounterLimit_0x190;  // offset 0x190, size 0x4
    void* unkPtr_0x198;         // offset 0x194, size 0x4
    int field_0x198;            // offset 0x198, size 0x4
    int field_0x19C;            // offset 0x19C, size 0x4
    int field_0x1A0;            // offset 0x1A0, size 0x4
    float unkFloats_0x1A4[5];   // offset 0x1A4, size 0x14

    SwingHistoryBuffer(int param);
};

struct BowlingSwing {
    // total size: 0xDC
    u8 field_0x0;             // offset 0x0, size 0x1
    u8 field_0x1;             // offset 0x1, size 0x1
    u8 field_0x2;             // offset 0x2, size 0x1
    u8 field_0x3;             // offset 0x3, size 0x1
    int field_0x4;            // offset 0x4, size 0x4
    u8 pad_0x8[0x4];          // offset 0x8, size 0x4
    int field_0xC;            // offset 0xC, size 0x4
    int counter_0x10;         // offset 0x10, size 0x4
    float field_0x14;         // offset 0x14, size 0x4
    float field_0x18;         // offset 0x18, size 0x4
    float field_0x1C;         // offset 0x1C, size 0x4
    float field_0x20;         // offset 0x20, size 0x4
    float field_0x24;         // offset 0x24, size 0x4
    float field_0x28;         // offset 0x28, size 0x4
    u8 field_0x2C;            // offset 0x2C, size 0x1
    u8 pad_0x2D[0x3];         // offset 0x2D, size 0x3
    float field_0x30;         // offset 0x30, size 0x4
    u8 pad_0x34[0x4];         // offset 0x34, size 0x4
    int counter_0x38;         // offset 0x38, size 0x4
    float field_0x3C;         // offset 0x3C, size 0x4
    float field_0x40;         // offset 0x40, size 0x4
    float field_0x44;         // offset 0x44, size 0x4
    float field_0x48;         // offset 0x48, size 0x4
    float field_0x4C;         // offset 0x4C, size 0x4
    int int_0x50;             // offset 0x50, size 0x4
    u8 isSwinging;            // offset 0x54, size 0x1
    u8 pad_0x55[0x3];         // offset 0x55, size 0x3
    int field_0x58;           // offset 0x58, size 0x4
    int field_0x5C;           // offset 0x5C, size 0x4
    float field_0x60;         // offset 0x60, size 0x4
    int field_0x64;           // offset 0x64, size 0x4
    int field_0x68;           // offset 0x68, size 0x4
    int field_0x6C;           // offset 0x6C, size 0x4
    u8 pad_0x70[0x14];        // offset 0x70, size 0x14
    float field_0x84;         // offset 0x84, size 0x4
    float field_0x88;         // offset 0x88, size 0x4
    int counter_0x8C;         // offset 0x8C, size 0x4
    float field_0x90;         // offset 0x90, size 0x4
    float field_0x94;         // offset 0x94, size 0x4
    float field_0x98;         // offset 0x98, size 0x4
    float field_0x9C;         // offset 0x9C, size 0x4
    float field_0xA0;         // offset 0xA0, size 0x4
    int counter_0xA4;         // offset 0xA4, size 0x4
    int counter_0xA4_Result;  // offset 0xA8, size 0x4
    u8 pad_0xAC[0x4];         // offset 0xAC, size 0x4
    int counter_0xB0;         // offset 0xB0, size 0x4
    float field_0xB4;         // offset 0xB4, size 0x4
    float field_0xB8;         // offset 0xB8, size 0x4
    float field_0xBC;         // offset 0xBC, size 0x4
    float field_0xC0;         // offset 0xC0, size 0x4
    float field_0xC4;         // offset 0xC4, size 0x4
    float field_0xC8;         // offset 0xC8, size 0x4
    u8 pad_0xCC[0x4];         // offset 0xCC, size 0x4
    float field_0xD0;         // offset 0xD0, size 0x4
    float field_0xD4;         // offset 0xD4, size 0x4
    float field_0xD8;         // offset 0xD8, size 0x4
};

struct BowlingSwingContext {
    // total size: 0x14C
    void* vtable;                      // offset 0x0, size 0x4
    void* unkPtr_0x4;                  // offset 0x4, size 0x4
    SwingHistoryBuffer* swingHistory;  // offset 0x8, size 0x4
    u8 byte_0x0C;                      // offset 0xC, size 0x1
    u8 pad_0xD[0x03];                  // offset 0xD, size 0x3
    BowlingSwing swing;                // offset 0x10, size 0xDC
    float field_0xEC;                  // offset 0xEC, size 0x4
    float field_0xF0;                  // offset 0xF0, size 0x4
    float field_0xF4;                  // offset 0xF4, size 0x4
    float field_0xF8;                  // offset 0xF8, size 0x4
    int field_0xFC;                    // offset 0xFC, size 0x4
    float field_0x100;                 // offset 0x100, size 0x4
    float field_0x104;                 // offset 0x104, size 0x4
    int field_0x108;                   // offset 0x108, size 0x4
    int field_0x10C;                   // offset 0x10C, size 0x4
    int field_0x110;                   // offset 0x110, size 0x4
    bool byte_0x114;                   // offset 0x114, size 0x1
    u8 pad_0x115[3];                   // offset 0x115, size 0x3
    float field_0x118;                 // offset 0x118, size 0x4
    int int_0x11C;                     // offset 0x11C, size 0x4
    int int_0x120;                     // offset 0x120, size 0x4
    int pad_0x124;                     // offset 0x124, size 0x4
    int field_0x128;                   // offset 0x128, size 0x4
    float field_0x12C;                 // offset 0x12C, size 0x4
    int field_0x130;                   // offset 0x130, size 0x4
    float field_0x134;                 // offset 0x134, size 0x4
    float field_0x138;                 // offset 0x138, size 0x4
    int field_0x13C;                   // offset 0x13C, size 0x4
    float field_0x140;                 // offset 0x140, size 0x4
    float field_0x144;                 // offset 0x144, size 0x4
    int field_0x148;                   // offset 0x148, size 0x4
};

struct BowlerState {
    // total size: 0x2C
    float field_0x0;           // offset 0x0, size 0x4
    float playerLaneRotation;  // offset 0x4, size 0x4
    float playerLanePosition;  // offset 0x8, size 0x4
    int playInRotationMode;    // offset 0xC, size 0x4
    u8 field_0x10;             // offset 0x10, size 0x1
    u8 field_0x11;             // offset 0x11, size 0x1
    u8 field_0x12;             // offset 0x12, size 0x1
    u8 field_0x13;             // offset 0x13, size 0x1
    u8 field_0x14;             // offset 0x14, size 0x1
    u8 field_0x15;             // offset 0x15, size 0x1
    u8 field_0x16;             // offset 0x16, size 0x1
    u8 field_0x17;             // offset 0x17, size 0x1
    float field_0x18;          // offset 0x18, size 0x4
    int field_0x1C;            // offset 0x1C, size 0x4
    int unkLaneSideToggle;     // offset 0x20, size 0x4 - Determines whether the ball will have left or right spin based off playerLaneRotation and playerLanePosition.
    u8 pad_0x24[0x4];          // offset 0x24, size 0x4
    int unkCounter_0x28;       // offset 0x28, size 0x4
    u8 pad_0x2C[0x4];          // offset 0x2C, size 0x4
};

struct BowlerContext {
    // total size: 0x528
    void* vtable;                       // offset 0x0, size 0x4
    float field_0x04;                   // offset 0x4, size 0x4
    float field_0x08;                   // offset 0x8, size 0x4
    float field_0x0C;                   // offset 0xC, size 0x4
    u8 pad_0x10[0x488];                 // offset 0x10, size 0x488
    u8 field_0x498;                     // offset 0x498, size 0x1
    u8 pad_0x499[0x13];                 // offset 0x499, size 0x13
    int field_0x4AC;                    // offset 0x4AC, size 0x4
    u8 pad_0x4B0[0x4];                  // offset 0x4B0, size 0x4
    float releaseAngleDeg_Neg_LerpMin;  // offset 0x4B4, size 0x4
    float releaseAngleDeg_Neg_LerpMax;  // offset 0x4B8, size 0x4
    float ballPowerFactor_Neg_Min;      // offset 0x4BC, size 0x4
    float ballPowerFactor_Neg_Max;      // offset 0x4C0, size 0x4
    float releaseAngleDeg_Pos_LerpMin;  // offset 0x4C4, size 0x4
    float releaseAngleDeg_Pos_LerpMax;  // offset 0x4C8, size 0x4
    float ballPowerFactor_Pos_Min;      // offset 0x4CC, size 0x4
    float ballPowerFactor_Pos_Max;      // offset 0x4D0, size 0x4
    u8 pad_0x4D4[0x14];                 // offset 0x4D4, size 0x14
    BowlerState bowlerState;            // offset 0x4E8, size 0x30
    BowlingSwingContext* swingCtx;      // offset 0x518, size 0x4
    RPBowLane* laneContext;           // offset 0x51C, size 0x4
    RPBowPlayer* laneData;      // offset 0x520, size 0x4
    ControllerWrapper* controller;      // offset 0x524, size 0x4
};

struct unkFrameScore {
    // total size: 0x4c
    PinStatus firstThrowPins;   // 0x00, size: 0x14
    PinStatus secondThrowPins;  // 0x14, size: 0x14
    u8 padding[0x24];           // 0x28 -> 0x4c
};

struct unkPlayerScore {
    // total size: 0x344
    unkFrameScore frames[11];  // 11 frames * 0x4c = 0x344
};

struct unkGameState_8032E2C4 {
    u8 pad00[0x8];
    s32 currentFrame;           // 0x08
    s32 currentThrow;           // 0x0C (0 = None, 1 = First, 2 = Second)
    u32 currentPlayer;          // 0x10
    u8 pad14[0x4];
    s32 targetFrame;            // 0x18
    u8 pad1C[0x58];             // Padding to reach 0x74

    unkPlayerScore players[4];  // 0x74, Array of players
};

struct RPBowSequenceStandard {
    // total size: 0x78
    void* vtable;                               // offset 0x0, size 0x4
    RPBowGameModeState* gameModeState;          // offset 0x4, size 0x4
    RPBowObjManager* objectManager;     // offset 0x8, size 0x4
    RPBowPlayer* laneData;              // offset 0xC, size 0x4
    RPBowCamera* cameraTransform;      // offset 0x10, size 0x4
    RPBowScoreManager* bowlingScoreManager;     // offset 0x14, size 0x4
    BowlerContext* bowlerContext;               // offset 0x18, size 0x4
    RPBowLaneManager* globalLaneManager;  // offset 0x1C, size 0x4
    BowlingSwingContext* swing;                 // offset 0x20, size 0x4

    // ManagerContext is used in all modes except for Spin Control
    union {
        RPBowNPCManager* managerContext;    // offset 0x24, size 0x4
        RPBowChallengeDataManager* obstacleData;     // offset 0x24, size 0x4
    };
    ControllerWrapper* controllerWrapper;       // offset 0x28, size 0x4
    UnkModeVal5* unkModeVal5;                   // offset 0x2C, size 0x4
    void* unkPtr_0x30;                          // offset 0x30, size 0x4
    void* unkPtr_0x34;                          // offset 0x34, size 0x4
    u8 pad_0x38[0x4];                           // offset 0x38, size 0x4
    BowlingGameStates bowlingGameState;         // offset 0x3C, size 0x4
    int sceneFrameCounter;                      // offset 0x40, size 0x4
    int field_0x44;                             // offset 0x44, size 0x4
    int replayFrameCounter;                     // offset 0x48, size 0x4
    u8 field_0x4C;                              // offset 0x4C, size 0x1
    u8 pad_0x4D[0x03];                          // offset 0x4D, size 0x3
    ControllerWrapperManager* cwm;              // offset 0x50, size 0x4
    u8 field_0x54;                              // offset 0x54, size 0x1
    u8 pad_0x55[0x03];                          // offset 0x55, size 0x3
    float playerLanePosition;                   // offset 0x58, size 0x4
    float playerLaneRotation;                   // offset 0x5C, size 0x4
    int inputIdleTimer;                         // offset 0x60, size 0x4
    u8 pad_0x64[0x4];                           // offset 0x64, size 0x4
    u8 pad_0x68[0x4];                           // offset 0x68, size 0x4
    int field_0x6C;                             // offset 0x6C, size 0x4
    u8 field_0x70;                              // offset 0x70, size 0x1
    u8 field_0x71;                              // offset 0x71, size 0x1
    u8 isScoreViewHidden;                       // offset 0x72, size 0x1
    u8 pad_0x73;                                // offset 0x73, size 0x1
    int field_0x74;                             // offset 0x74, size 0x4

    void initializeBowlingGameCtx(int arg1, int arg2, ControllerWrapperManager* cwm, u8 arg4, int, int arg5);
    void fn_8032EFF8();
    bool updateGameState();
    void executeGameModeUpdateTick(u32 majorState, int minorState);
    void startGameCameraDemoProc();
    void playerScoreViewProc();
    int getNumRemainingPins(PinStatus* param_1);
    int getNumDownedPins(PinStatus* param_1);
    bool fn_8032E2C4(unkGameState_8032E2C4* ptr);
    void mainBowlingViewProc();
    void failedBowlMessageProc();
    void replayProc();
    void endGameProc();
    void setScoreViewAndCullNpcs(int isScoreViewHidden);
    void unusedState8Proc();

};

//! @}

#endif
