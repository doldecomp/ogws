#ifndef RP_SPORTS_BOW_CAMERA_DATA_H
#define RP_SPORTS_BOW_CAMERA_DATA_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

struct CameraAnimNode {
    // total size: 0x74
    u8 name[0x20];               // offset 0x0, size 0x20
    u32 animType;                // offset 0x20, size 0x4
    nw4r::math::VEC3 startPos;   // offset 0x24, size 0xC
    nw4r::math::VEC3 endPos;     // offset 0x30, size 0xC
    f32 startPitch;              // offset 0x3C, size 0x4
    f32 startYaw;                // offset 0x40, size 0x4
    f32 endPitch;                // offset 0x44, size 0x4
    f32 endYaw;                  // offset 0x48, size 0x4
    f32 easeStart;               // offset 0x4C, size 0x4
    f32 easeEnd;                 // offset 0x50, size 0x4
    f32 durationFrames;          // offset 0x54, size 0x4
    f32 fov;                     // offset 0x58, size 0x4
    nw4r::math::VEC3 posOffset;  // offset 0x5C, size 0xC
    u8 flags;                    // offset 0x68, size 0x1
    u8 pad_0x69[3];              // offset 0x69, size 0x3
    f32 normalizationFactor;     // offset 0x6C, size 0x4
    u32 nextNodeIdx;             // offset 0x70, size 0x4
};

struct CameraState {
    // total size: 0x2C
    nw4r::math::VEC3 pos;     // offset 0x0, size 0xC
    nw4r::math::VEC3 target;  // offset 0xC, size 0xC
    nw4r::math::VEC3 up;      // offset 0x18, size 0xC
    f32 fov;                  // offset 0x24, size 0x4
    u32 projType;             // offset 0x28, size 0x4
};

struct CameraTimeState {
    // total size: 0xC
    f32 linearTime;    // offset 0x0, size 0x4
    f32 easedTime;     // offset 0x4, size 0x4
    u8 isPaused;       // offset 0x8, size 0x1
    u8 pad_0x9[0x3];   // offset 0x9, size 0x3
};

class RPBowCameraData {
public:
    // total size: 0x17D0
    void* vtable;               // offset 0x0, size 0x4
    CameraState state;          // offset 0x4, size 0x2C
    u32 currentNodeIdx;         // offset 0x30, size 0x4
    CameraAnimNode nodes[52];   // offset 0x34, size 0x1790
    CameraTimeState timeState;  // offset 0x17C4, size 0xC

    void resetCameraController();
    void setCameraAnimationNode(s32 nodeIndex);
    void initCameraAnimations();
    bool isCameraAnimFinished();
    void updateCameraAnimation();
    void calculateCameraPose(CameraState* state, CameraAnimNode* node, f32 easedProgress);
    void debugPrintCameraInfo();

};

//! @}

#endif
