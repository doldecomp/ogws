#ifndef RP_SPORTS_BOW_CAMERA_H
#define RP_SPORTS_BOW_CAMERA_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

class RPBowCameraData;

//! @addtogroup rp_bow
//! @{

struct CameraProjection {
    // total size: 0x1C
    int field_0x00;    // offset 0x0, size 0x4
    int field_0x04;    // offset 0x4, size 0x4
    float resWidth;    // offset 0x8, size 0x4 - Camera resolution width: 832.0
    float resHeight;   // offset 0xC, size 0x4 - Camera resolution height: 456.0
    float fov;         // offset 0x10, size 0x4
    float tanFov;      // offset 0x14, size 0x4
    float field_0x18;  // offset 0x18, size 0x4
};

struct CameraTransformSub {
    // total size: 0xDC. Confirmed by fn_8031C078 in tu4.
    nw4r::math::VEC3 vec0;        // offset 0x0, size 0xC
    nw4r::math::VEC3 target;      // offset 0xC, size 0xC
    u8 pad_0x18[0x10];            // offset 0x18, size 0x10
    float offsetX;                // offset 0x28, size 0x4
    u8 pad_0x2C[0xC];             // offset 0x2C, size 0xC
    float unk_0x38;               // offset 0x38, size 0x4
    u8 pad_0x3C[0x5C];            // offset 0x3C, size 0x5C
    float unk_0x98;               // offset 0x98, size 0x4
    u8 pad_0x9C[0x1C];            // offset 0x9C, size 0x1C
    int curveInterpolationFrame;  // offset 0xB8, size 0x4
    u8 pad_0xBC[0x4];             // offset 0xBC, size 0x4
    float unk_0xC0;               // offset 0xC0, size 0x4
    u8 pad_0xC4[0x10];            // offset 0xC4, size 0x10
    float unk_0xD4;               // offset 0xD4, size 0x4
    bool unk_0xD8;                // offset 0xD8, size 0x1
    u8 pad_0xD9[0x3];             // offset 0xD9, size 0x3
};

enum BowlingCameraStates {
    BOWLING_CAMERA_STATE_NULL = -1,                          // Null
    BOWLING_CAMERA_STATE_NORMAL_INITIAL_DEMO = 0,            // Initial camera demo at the start of the game
    BOWLING_CAMERA_STATE_NORMAL_PLAYER_SCORES = 1,           // Displaying player scores
    BOWLING_CAMERA_STATE_TRAINING_RECORD = 2,                // Displaying player's training mode record
    BOWLING_CAMERA_STATE_ADJUSTING_SHOT = 3,                 // Active bowling gameplay - adjusting shot
    BOWLING_CAMERA_STATE_THROWING = 4,                       // Active bowling gameplay - throwing
    BOWLING_CAMERA_STATE_FAILED_TO_BOWL_ERROR = 5,           // "Failed to bowl properly" error message
    BOWLING_CAMERA_STATE_UNKNOWN_6 = 6,                      // Unknown
    BOWLING_CAMERA_STATE_LANE_TRANSITION = 7,                // Camera shot transitioning to the next lane
    BOWLING_CAMERA_STATE_POWER_THROWS_PIN_TRANSITION = 8,    // Camera shot showing how many pins need to be hit
    BOWLING_CAMERA_STATE_NORMAL_FINAL_DEMO = 9,              // Final camera demo at the end of the game
    BOWLING_CAMERA_STATE_NORMAL_REPLAY = 10,                 // Replay
    BOWLING_CAMERA_STATE_NORMAL_STRIKE_SPLIT_REPLAY_1 = 11,  // Strike/Split Replay 1
    BOWLING_CAMERA_STATE_NORMAL_STRIKE_SPLIT_REPLAY_2 = 12,  // Strike/Split Replay 2
    BOWLING_CAMERA_STATE_POWER_THROWS_REPLAY = 13,           // Replay
    BOWLING_CAMERA_STATE_POWER_THROWS_STRIKE_REPLAY_1 = 14,  // Strike Replay 1
    BOWLING_CAMERA_STATE_POWER_THROWS_STRIKE_REPLAY_2 = 15,  // Strike Replay 2
    BOWLING_CAMERA_STATE_SPIN_CONTROL_REPLAY = 16,           // Replay
    BOWLING_CAMERA_STATE_PICKING_UP_SPARES_REPLAY = 17       // Replay
};

/*
struct RPGrpCamera {
    // total size: 0x174
    nw4r::math::MTX34 mViewMtx;         // offset 0x0, size 0x30
    nw4r::math::MTX34 mWorldMtx;        // offset 0x30, size 0x30
    nw4r::math::MTX34 mAnmViewMtx;      // offset 0x60, size 0x30
    nw4r::math::MTX34 mDirectWorldMtx;  // offset 0x90, size 0x30
    nw4r::math::VEC3 mPosition;         // offset 0xC0, size 0xC
    nw4r::math::VEC3 mTarget;           // offset 0xCC, size 0xC
    nw4r::math::VEC3 mRotation;         // offset 0xD8, size 0xC
    f32 mDistance;                      // offset 0xE4, size 0x4
    nw4r::math::VEC3 mRight;            // offset 0xE8, size 0xC
    nw4r::math::VEC3 mUp;               // offset 0xF4, size 0xC
    nw4r::math::VEC3 mForward;          // offset 0x100, size 0xC
    ECameraType mCameraType;            // offset 0x10C, size 0x4
    u16 mFlags;                         // offset 0x110, size 0x2
    nw4r::math::MTX34 mWorldMtxOld;     // offset 0x114, size 0x30
    nw4r::math::MTX34 mSavedViewMtx;    // offset 0x144, size 0x30
};

*/
class RPBowCamera : public RPGrpCamera {
public:
    // total size: 0x348
    CameraProjection* projection;             // offset 0x178, size 0x4
    CameraTransformSub ctSub;                 // offset 0x17C, size 0xDC
    float unk_0x258;                          // offset 0x258, size 0x4
    float unk_0x25C;                          // offset 0x25C, size 0x4
    float unk_0x260;                          // offset 0x260, size 0x4
    float unk_0x264;                          // offset 0x264, size 0x4
    float unk_0x268;                          // offset 0x268, size 0x4
    float unk_0x26C;                          // offset 0x26C, size 0x4
    float unk_0x270;                          // offset 0x270, size 0x4
    float unk_0x274;                          // offset 0x274, size 0x4
    float unk_0x278;                          // offset 0x278, size 0x4
    float unk_0x27C;                          // offset 0x27C, size 0x4
    float unk_0x280;                          // offset 0x280, size 0x4
    float unk_0x284;                          // offset 0x284, size 0x4
    float unk_0x288;                          // offset 0x288, size 0x4
    float unk_0x28C;                          // offset 0x28C, size 0x4
    float unk_0x290;                          // offset 0x290, size 0x4
    float unk_0x294;                          // offset 0x294, size 0x4
    float unk_0x298;                          // offset 0x298, size 0x4
    float unk_0x29C;                          // offset 0x29C, size 0x4
    float unk_0x2A0;                          // offset 0x2A0, size 0x4
    float unk_0x2A4;                          // offset 0x2A4, size 0x4
    float unk_0x2A8;                          // offset 0x2A8, size 0x4
    float unk_0x2AC;                          // offset 0x2AC, size 0x4
    float unk_0x2B0;                          // offset 0x2B0, size 0x4
    float unk_0x2B4;                          // offset 0x2B4, size 0x4
    float unk_0x2B8;                          // offset 0x2B8, size 0x4
    float unk_0x2BC;                          // offset 0x2BC, size 0x4
    float unk_0x2C0;                          // offset 0x2C0, size 0x4
    float unk_0x2C4;                          // offset 0x2C4, size 0x4
    float unk_0x2C8;                          // offset 0x2C8, size 0x4
    float unk_0x2CC;                          // offset 0x2CC, size 0x4
    float unk_0x2D0;                          // offset 0x2D0, size 0x4
    float fovStart;                           // offset 0x2D4, size 0x4
    float unk_0x2D8;                          // offset 0x2D8, size 0x4
    float unk_0x2DC;                          // offset 0x2DC, size 0x4
    float unk_0x2E0;                          // offset 0x2E0, size 0x4
    float unk_0x2E4;                          // offset 0x2E4, size 0x4
    float unk_0x2E8;                          // offset 0x2E8, size 0x4
    float targetY;                            // offset 0x2EC, size 0x4
    float unk_0x2F0;                          // offset 0x2F0, size 0x4
    float unk_0x2F4;                          // offset 0x2F4, size 0x4
    float posY;                               // offset 0x2F8, size 0x4
    float unk_0x2FC;                          // offset 0x2FC, size 0x4
    float fovEnd;                             // offset 0x300, size 0x4
    float posZ;                               // offset 0x304, size 0x4
    float unk_0x308;                          // offset 0x308, size 0x4
    float unk_0x30C;                          // offset 0x30C, size 0x4
    float unk_0x310;                          // offset 0x310, size 0x4
    int unk_0x314;                            // offset 0x314, size 0x4
    float unk_0x318;                          // offset 0x318, size 0x4
    float unk_0x31C;                          // offset 0x31C, size 0x4
    float unk_0x320;                          // offset 0x320, size 0x4
    float unk_0x324;                          // offset 0x324, size 0x4
    BowlingCameraStates state;                // offset 0x328, size 0x4
    int counter;                              // offset 0x32C, size 0x4
    RPBowCameraData* cameraController;  // offset 0x330, size 0x4
    bool animFinished;                        // offset 0x334, size 0x1
    u8 pad_0x335[0x3];                        // offset 0x335, size 0x3
    int powerThrowStage;                      // offset 0x338, size 0x4
    int trainingLaneIndex;                    // offset 0x33C, size 0x4
    bool transitionStyle;                     // offset 0x340, size 0x1
    u8 pad_0x341[0x3];                        // offset 0x341, size 0x3
    int initialDemoType;                      // offset 0x344, size 0x4

    void initCameraTransformConstants(CameraProjection* proj, RPBowCameraData* ctrl);
    void resetCameraTransform();
    void applyCameraAnimation();
    void cameraProc();
    float fn_8031B3C0();
    float fn_8031B388();
    void useCamera(int);
    void useSpinControlReplayCamera();
    void useReplayCamera(int type);
};

//! @}

#endif
