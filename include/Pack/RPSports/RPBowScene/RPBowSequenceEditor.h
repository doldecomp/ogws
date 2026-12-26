#ifndef RP_SPORTS_BOW_SEQUENCE_EDITOR_H
#define RP_SPORTS_BOW_SEQUENCE_EDITOR_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

struct CameraProjection;
class RPBowCamera;
class RPBowCameraData;
class RPBowLane;
class RPBowObjManager;
class RPBowPlayer;

//! @addtogroup rp_bow
//! @{

struct UnkBowlingObj1 {
    // total size: 0x29DC
    u8 pad_0x0[0x4];                // offset 0x0, size 0x4
    u32* unk_0x4;                   // offset 0x4, size 0x4
    nw4r::math::VEC3* vecArray1;    // offset 0x8, size 0x4
    u8 pad_0xC[0x8];                // offset 0xC, size 0x8
    u32 someIndex;                  // offset 0x14, size 0x4
    u8 pad_0x18[0x1FFC];            // offset 0x18, size 0x1FFC
    u32 i_2014;                     // offset 0x2014, size 0x4
    u8 pad_0x2018[0x68];            // offset 0x2018, size 0x68
    f32 f_2080;                     // offset 0x2080, size 0x4
    f32 f_2084;                     // offset 0x2084, size 0x4
    s32 i_2088;                     // offset 0x2088, size 0x4
    f32 f_208C;                     // offset 0x208C, size 0x4
    f32 f_2090;                     // offset 0x2090, size 0x4
    u8 pad_0x2094[0xC];             // offset 0x2094, size 0xC
    f32 f_20A0;                     // offset 0x20A0, size 0x4
    f32 f_20A4;                     // offset 0x20A4, size 0x4
    u8 pad_0x20A8[0x34];            // offset 0x20A8, size 0x34
    int field_0x20DC;               // offset 0x20DC, size 0x4
    int field_0x20E0;               // offset 0x20E0, size 0x4
    u8 pad_0x20E4[0x868];           // offset 0x20E4, size 0x868
    s32 i_294C;                     // offset 0x294C, size 0x4
    u8 pad_0x2950[0x4];             // offset 0x2950, size 0x4
    nw4r::math::VEC3 vec_2954[11];  // offset 0x2954, size 0x84
    u8 flag_0x29D8;                 // offset 0x29D8, size 0x1
    u8 pad29DC[0x3];                // offset 0x29D9, size 0x3
};

struct RPBowSequenceEditor : public IRPSysHostIOSocket {
    virtual ~RPBowSequenceEditor();

    void* unkPtr_0x4;                         // offset 0x4, size 0x4
    RPBowObjManager* objectManager;   // offset 0x8, size 0x4
    RPBowCameraData* cameraController;  // offset 0xC, size 0x4
    CameraProjection* cameraProjection;       // offset 0x10, size 0x4
    RPBowCamera* cameraTransform;    // offset 0x14, size 0x4
    RPBowPlayer* laneData;            // offset 0x18, size 0x4
    RPBowLane* laneContext;                 // offset 0x1C, size 0x4
    int frame;                                // offset 0x20, size 0x4

    void fn_8034C8D4(RPBowObjManager* objectManager, RPBowCameraData* camController, RPBowCamera* cameraTransform, CameraProjection* cameraProjection, RPBowPlayer* laneData, RPBowLane* laneContext);
    void fn_8034C6B0(int param1, int param2, u8* param3, int param4, int frame);
    void fn_8034C6AC();
    void fn_8034C230();
    void fn_8034C1AC(u32 state, int p3);
};

//! @}

#endif
