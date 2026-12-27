#ifndef RP_SPORTS_BOW_OBJ_MANAGER_H
#define RP_SPORTS_BOW_OBJ_MANAGER_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

struct CameraProjection;
class RPBowObjBase;
class RPBowAudience;
class RPBowBallModel;
class RPBowCamera;
class RPBowField;
class RPBowNPCBall;
class RPBowNPCPlayer;
class RPBowPinModel;
class RPBowPinsetter;
class RPBowPlayer;
class RPBowThrowLine;
class RPBowWaitPlayer;

//! @addtogroup rp_bow
//! @{

struct Obj208Data {
    // total size: 0x84
    u8 pad_0x00[0x4];      // offset 0x0, size 0x4
    u8 pad_0x04[0x4];      // offset 0x4, size 0x4
    u8 pad_0x08[0x4];      // offset 0x8, size 0x4
    u8 pad_0x0C[0x4];      // offset 0xC, size 0x4
    void* unkPtr_0x10;     // offset 0x10, size 0x4
    void* unkPtr_0x14;     // offset 0x14, size 0x4
    u8 pad_0x18[0x4];      // offset 0x18, size 0x4
    u8 pad_0x1C[0x4];      // offset 0x1C, size 0x4
    u8 pad_0x20[0x4];      // offset 0x20, size 0x4
    u8 pad_0x24[0x4];      // offset 0x24, size 0x4
    u8 pad_0x28[0x4];      // offset 0x28, size 0x4
    u8 pad_0x2C[0x4];      // offset 0x2C, size 0x4
    u8 pad_0x30[0x4];      // offset 0x30, size 0x4
    u8 pad_0x34[0x4];      // offset 0x34, size 0x4
    u8 pad_0x38[0x4];      // offset 0x38, size 0x4
    void* unkPtr_0x3C;     // offset 0x3C, size 0x4
    u8 pad_0x40[0x4];      // offset 0x40, size 0x4
    u8 pad_0x44[0x4];      // offset 0x44, size 0x4
    u8 pad_0x48[0x4];      // offset 0x48, size 0x4
    u8 pad_0x4C[0x4];      // offset 0x4C, size 0x4
    float field_0x50;      // offset 0x50, size 0x4
    float field_0x54;      // offset 0x54, size 0x4
    float field_0x58;      // offset 0x58, size 0x4
    u8 pad_0x5C[0x4];      // offset 0x5C, size 0x4
    u8 pad_0x60[0x4];      // offset 0x60, size 0x4
    u8 pad_0x64[0x4];      // offset 0x64, size 0x4
    float field_0x68;      // offset 0x68, size 0x4
    u8 pad_0x6C[0x4];      // offset 0x6C, size 0x4
    u8 pad_0x70[0x4];      // offset 0x70, size 0x4
    u8 pad_0x74[0x4];      // offset 0x74, size 0x4
    nw4r::math::VEC3 vec;  // offset 0x78, size 0xC
};

struct SceneEntities {
    // total size: 0x1E0
    RPBowField* alleyModels;           // offset 0x0, size 0x4
    RPBowPlayer* laneData;                 // offset 0x4, size 0x4
    RPBowThrowLine* trajectoryGuide;         // offset 0x8, size 0x4
    void* primaryProp;                             // offset 0xC, size 0x4
    RPBowPinModel* pinManagers[7];        // offset 0x10, size 0x1C
    RPBowBallModel* balls[7];                     // offset 0x2C, size 0x1C
    RPBowNPCPlayer* npcs[18];                     // offset 0x48, size 0x48
    RPBowWaitPlayer* playerLaneNpcs[4];         // offset 0x90, size 0x10
    RPBowPinsetter* setters[7];               // offset 0xA0, size 0x1C
    void* environmentProps[64];                    // offset 0xBC, size 0x100
    RPBowNPCBall* ballReturns[4];           // offset 0x1BC, size 0x10
    RPBowAudience* backgroundNpcs[4];  // offset 0x1CC, size 0x10
    void* unkPtr_0x1DC;                            // offset 0x1DC, size 0x4
};

class RPBowObjManager {
public:
    enum { OBJECT_COUNT = 120 };

    // total size: 0x218
    void* vtable; // offset 0x0, size 0x4
    union {
        SceneEntities entities;              // offset 0x4, size 0x1E0
        RPBowObjBase* objects[OBJECT_COUNT]; // offset 0x4, size 0x1E0
    };
    u8 bDrawLane;                     // offset 0x1E4, size 0x1
    u8 pad_0x1E5;                     // offset 0x1E5, size 0x1
    u8 bDrawNpcs;                     // offset 0x1E6, size 0x1
    u8 bDrawBalls;                    // offset 0x1E7, size 0x1
    u8 bDrawProps;                    // offset 0x1E8, size 0x1
    u8 bDrawPinSetters;               // offset 0x1E9, size 0x1
    u8 bDrawEnv;                      // offset 0x1EA, size 0x1
    u8 bDrawBallReturns;              // offset 0x1EB, size 0x1
    nw4r::math::MTX34* renderMatrix;  // offset 0x1EC, size 0x4
    u8 isAlternateMode;               // offset 0x1F0, size 0x1
    u8 bDrawPropsActive;              // offset 0x1F1, size 0x1
    u8 bDrawGroupA;                   // offset 0x1F2, size 0x1
    u8 bDrawGroupB;                   // offset 0x1F3, size 0x1
    u8 bDrawGroupC;                   // offset 0x1F4, size 0x1
    u8 pad_0x1F5[0x3];                // offset 0x1F5, size 0x3
    void* pRenderViewA;               // offset 0x1F8, size 0x4
    void* pRenderViewB;               // offset 0x1FC, size 0x4
    void* unkPtr_0x200;               // offset 0x200, size 0x4
    u8 pad_0x204[0x4];                // offset 0x204, size 0x4
    Obj208Data* cameraData;           // offset 0x208, size 0x4
    void* pPanController;             // offset 0x20C, size 0x4
    float panBoundary;                // offset 0x210, size 0x4
    float panScale;                   // offset 0x214, size 0x4

    void setAlternateMode(bool flag);
    void setLaneGroupVisibility(int laneIdx, u8 isVisible);
    void resetAllEntities();
    nw4r::math::MTX34* processCamera(CameraProjection* proj, RPBowCamera* transform);
    void renderEntities(CameraProjection* proj, RPBowCamera* transform);
    void updateAllEntities();
    void updateRenderModeAlpha(u32 mode, float fVal);
};

//! @}

#endif
