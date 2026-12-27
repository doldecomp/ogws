#ifndef RP_SPORTS_BOW_LANE_H
#define RP_SPORTS_BOW_LANE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowPinStatus.h>

struct BowlingPhysicsData;
struct PhysicsBody;
struct PhysicsBodyState;
struct PinManager;
struct PinPhysicsBody;
class RPBowDebugRecord;
class RPBowPinsetter;

//! @addtogroup rp_bow
//! @{

struct BvhEntryHeader {
    // total size: 0x40
    u32 pEntry;    // offset 0x0, size 0x4
    u32 child[4];  // offset 0x4, size 0x10
    f32 field_14;  // offset 0x14, size 0x4
    u32 field_18;  // offset 0x18, size 0x4
    u32 field_1C;  // offset 0x1C, size 0x4
    u32 field_20;  // offset 0x20, size 0x4
    u32 field_24;  // offset 0x24, size 0x4
    u32 field_28;  // offset 0x28, size 0x4
    u32 field_2C;  // offset 0x2C, size 0x4
    u32 field_30;  // offset 0x30, size 0x4
    u32 field_34;  // offset 0x34, size 0x4
    u32 field_38;  // offset 0x38, size 0x4
    f32 field_3C;  // offset 0x3C, size 0x4

    BvhEntryHeader() {
        pEntry = 0;
    }
};

struct LaneBvhData {
    // total size: 0x18
    float field_0x0;        // offset 0x0, size 0x4
    float field_0x4;        // offset 0x4, size 0x4
    float field_0x8;        // offset 0x8, size 0x4
    float field_0xC;        // offset 0xC, size 0x4
    float field_0x10;       // offset 0x10, size 0x4
    float field_0x14;       // offset 0x14, size 0x4
    BvhEntryHeader* pObj1;  // offset 0x18, size 0x4
    BvhEntryHeader* pObj2;  // offset 0x1C, size 0x4
};

struct BallPhysicsSettings {
    // total size: 0x20
    u32 field_0x00; // offset 0x0, size 0x4
    f32 field_0x04; // offset 0x4, size 0x4
    f32 field_0x08; // offset 0x8, size 0x4
    f32 radius;     // offset 0xC, size 0x4
    f32 field_0x10; // offset 0x10, size 0x4
    f32 field_0x14; // offset 0x14, size 0x4
    f32 field_0x18; // offset 0x18, size 0x4
    f32 field_0x1C; // offset 0x1C, size 0x4

    BallPhysicsSettings& operator=(const BallPhysicsSettings& rOther)
        DECOMP_DONT_INLINE;
};

struct ThrowContext {
    // total size: 0x108
    int throwState;             // offset 0x0, size 0x4
    nw4r::math::MTX34 ballMtx;  // offset 0x4, size 0x30
    u8 pad_0x34[0x24];          // offset 0x34, size 0x24
    u8 field_0x58;              // offset 0x58, size 0x1
    u8 pad_0x59[0x3];           // offset 0x59, size 0x3
    u8 pad_0x5C[0x4];           // offset 0x5C, size 0x4
    float field_0x60;           // offset 0x60, size 0x4
    u8 pad_0x64[0x18];          // offset 0x64, size 0x18
    float field_0x7C;           // offset 0x7C, size 0x4
    BallPhysicsSettings ballSettings; // offset 0x80, size 0x20
    u8 flag_0xA0;               // offset 0xA0, size 0x1
    u8 pad_0xA1[0x3];           // offset 0xA1, size 0x3
    float field_0xA4;           // offset 0xA4, size 0x4
    u8 flag_0xA8;               // offset 0xA8, size 0x1
    u8 flag_0xA9;               // offset 0xA9, size 0x1
    u8 isGutterBall;            // offset 0xAA, size 0x1
    u8 flag_0xAB;               // offset 0xAB, size 0x1
    u8 pad_0xAC[0x8];           // offset 0xAC, size 0x8
    u8 flag_0xB4;               // offset 0xB4, size 0x1
    u8 pad_0xB5[0x3];           // offset 0xB5, size 0x3
    u8 pad_0xB8[0x8];           // offset 0xB8, size 0x8
    int animationMode;          // offset 0xC0, size 0x4
    u8 pad_0xC4[0x8];           // offset 0xC4, size 0x8
    int field_0xCC;             // offset 0xCC, size 0x4
    u8 pad_0xD0[0x4];           // offset 0xD0, size 0x4
    nw4r::math::VEC3 vec_0xD4;  // offset 0xD4, size 0xC
    u8 pad_0xE0[0x24];          // offset 0xE0, size 0x24
    int field_0x104;            // offset 0x104, size 0x4
};

struct PinSetterAnimation {
    // total size: 0x10
    int sequenceFrameCount;  // offset 0x0, size 0x4
    float animOffsetZ;       // offset 0x4, size 0x4
    float animRotationY;     // offset 0x8, size 0x4
    u8 isNewRack;            // offset 0xC, size 0x1
    u8 pad_2025;             // offset 0xD, size 0x1
    u8 pad_2026;             // offset 0xE, size 0x1
    u8 pad_2027;             // offset 0xF, size 0x1
};

// TODO: this is some kind of class defined in RPUtility, RPKernel or RPSportsCommon, not in Bowling.
struct UnknownField18 {
    // first 0x8 bytes of vtable taken by rtti or something like that.
    virtual void pad_0x8();
    virtual void pad_0xC();
    virtual void pad_0x10();
    virtual void pad_0x14();
    virtual void pad_0x18();
    virtual void pad_0x1C();
    virtual void pad_0x20();
    virtual void pad_0x24();
    virtual void pad_0x28();
    virtual void pad_0x2C();
    virtual void pad_0x30();
    virtual EGG::Vector3f* vfunc_0x34();
    virtual void vfunc_0x38(EGG::Vector3f*);
    virtual void pad_0x3C();
    virtual void vfunc_0x40(EGG::Vector3f*);
    virtual void pad_0x44();
    virtual void pad_0x48();
    virtual void pad_0x4C();
    virtual void vfunc_0x50(EGG::Vector3f*);
    virtual void pad_0x54();
    virtual void vfunc_0x58(EGG::Vector3f*);
    virtual void pad_0x5C();
    virtual void vfunc_0x60(EGG::Vector3f*);

    void setBallSettings(const BallPhysicsSettings& rSettings)
        DECOMP_DONT_INLINE;

    u8 pad_0x04[0x5C];                // offset 0x4, size 0x5C
    BallPhysicsSettings ballSettings; // offset 0x60, size 0x20
};

struct UnknownLaneContextStruct5 {
    // total size: 0x114
    u8 pad_0x00[0x14];  // offset 0x0, size 0x14
    float field_0x14;   // offset 0x14, size 0x4
    u8 pad_0x18[0x74];  // offset 0x18, size 0x74
    float field_0x8C;   // offset 0x8C, size 0x4
    float field_0x90;   // offset 0x90, size 0x4
    u8 pad_0x94[0x7C];  // offset 0x94, size 0x7C
    float field_0x110;  // offset 0x110, size 0x4
};

struct LaneContextSubClassA {
    // total size: 0xE8
    f32 unkFloats[58];  // offset 0x0, size 0xE8

    LaneContextSubClassA();   // fn_80315560
    ~LaneContextSubClassA();  // fn_80315520
};

struct LaneContextSubClassB {
    // total size: 0x108
    ThrowContext ThrowContext;  // offset 0x0, size 0x108

    LaneContextSubClassB();     // fn_80315504
    ~LaneContextSubClassB();    // fn_803154C4
};

class RPBowLane : public IRPSysHostIOSocket {
public:
    // total size: 0x2080. confirmed by RPBowLaneManager::InitializeLaneContexts.
    // first virtual functions are taken up by rtti and IRPSysHostIOSocket's virtual functions.
    virtual float VF_0x14(); // at 0x14
    virtual void applyPhysicsSettings(); // at 0x18
    virtual void VF_0x1C(); // at 0x1C
    virtual void VF_0x20(); // at 0x20
    virtual void VF_0x24(); // at 0x24
    virtual void fn_8033C3B0(PinPhysicsBody* r4, UnknownLaneContextStruct5* r5,
                             ThrowContext* r6, void* r7, void* r8, void* r9,
                             float f1); // at 0x28
    virtual void resolveBallOverlap(
        PinPhysicsBody* pPin, BowlingPhysicsData* pData, ThrowContext* pThrow,
        const nw4r::math::MTX34* pTransform, const nw4r::math::MTX34* pPrevious,
        const nw4r::math::MTX34* pInverse); // at 0x2C
    virtual void VF_0x30();                 // at 0x30
    virtual void updatePinHeight(PinPhysicsBody* pPin,
                                 const BowlingPhysicsData* pData); // at 0x34
    virtual void VF_0x38();                                        // at 0x38
    virtual void VF_0x3C();                                        // at 0x3C
    virtual bool isPinDown(PinPhysicsBody* pPin,
                           const BowlingPhysicsData* pData,
                           const nw4r::math::MTX34& rTransform); // at 0x40

    PinManager* pPinManager;               // offset 0x4, size 0x4
    LaneBvhData* pLaneBvhData;             // offset 0x8, size 0x4
    RPBowPinsetter* pPinSetter;                 // offset 0xC, size 0x4
    RPBowDebugRecord* ballHistory;  // offset 0x10, size 0x4
    int pinCount;                          // offset 0x14, size 0x4
    UnknownField18* unkPtr_0x18;           // offset 0x18, size 0x4
    void* unkPtr_0x1C;                     // offset 0x1C, size 0x4
    LaneContextSubClassA arrayA[15];       // offset 0x20, size 0xD98
    LaneContextSubClassB arrayB[15];       // offset 0xDB8, size 0xF78
    PinPhysicsBody* array_0x1D30[100];     // offset 0x1D30, size 0x190
    int field_1EC0;                        // offset 0x1EC0, size 0x4
    int field_1EC4;                        // offset 0x1EC4, size 0x4
    nw4r::math::VEC3 vec_0x1EC8;           // offset 0x1EC8, size 0xC
    nw4r::math::VEC3 vec_0x1ED4;           // offset 0x1ED4, size 0xC
    int field_1EE0;                        // offset 0x1EE0, size 0x4
    int field_1EE4;                        // offset 0x1EE4, size 0x4
    nw4r::math::VEC3 vec_0x1EE8;           // offset 0x1EE8, size 0xC
    int field_1EF4;                        // offset 0x1EF4, size 0x4
    ThrowContext throwContext;             // offset 0x1EF8, size 0x108
    PinStatus pinStatus;                   // offset 0x2000, size 0x14
    float laneXOffset;                     // offset 0x2014, size 0x4
    PinSetterAnimation setterAnimation;    // offset 0x2018, size 0x10
    u32 field_0x2028;                      // offset 0x2028, size 0x4
    void* unkPtr_0x202C;                   // offset 0x202C, size 0x4
    RPSysEffect* effects[16];              // offset 0x2030, size 0x40
    bool flag_0x2070;                      // offset 0x2070, size 0x1
    bool flag_0x2071;                      // offset 0x2071, size 0x1
    u8 pad_0x2071[0x2];                    // offset 0x2072, size 0x2
    float field_0x2074;                    // offset 0x2074, size 0x4
    bool flag_0x2078;                      // offset 0x2078, size 0x1
    u8 pad_0x2079[0x3];                    // offset 0x2079, size 0x3
    int laneStateTarget;                   // offset 0x207C, size 0x4

    void fn_80327858(int a, int b, float f_val, RPBowPinsetter* pinSetter);
    void fn_80323F30();
    void fn_8032781C();
    void fn_803277B4();
    void fn_80327558();
    void fn_80327330(PinStatus* status);
    void fn_80327218();
    void fn_80325154();
    nw4r::math::VEC3 fn_80325144();
    nw4r::math::VEC3 fn_803250F8();
    nw4r::math::VEC3 fn_803250E8();
    nw4r::math::VEC3 fn_803250D8();
    void fn_80324B50(const nw4r::math::VEC3* v1, const nw4r::math::VEC3* v2);
    void fn_80324B18(const nw4r::math::VEC3* v);
    int fn_80324B10();
    int fn_803248F8();
    void fn_803252FC();
    void fn_80324DD0(nw4r::math::VEC3* vec, u8 flag);
    void fn_80323D0C(BowlingPhysicsData* bowlingPhysicsData, float* out1, float* out2, float val);
    void fn_80323A60(BowlingPhysicsData* bowlingPhysicsData);
    void fn_803256C4(BowlingPhysicsData* bowlingPhysicsData);
    void fn_803381DC();
    void fn_80338724(PhysicsBody* body, PhysicsBodyState* state);
    void fn_803394C0(PinPhysicsBody* r4, UnknownLaneContextStruct5* r5, ThrowContext* r6, void* r7, void* r8, void* r9, float f1);
    void fn_80338720();
    void fn_8033871C();

    void resetPinSetterState(u8 isNewRack);
    void triggerPinSetter(int spawnNewRack);
    int updatePinSetter();
    int isPinSetterActive();
    void fn_803345F0();

    RPBowLane() : IRPSysHostIOSocket() {
        throwContext.ballSettings.field_0x10 = 1.1920929e-07f;
        throwContext.ballSettings.field_0x14 = 1.1920929e-07f;
        throwContext.ballSettings.field_0x18 = 0.0f;
        throwContext.ballSettings.field_0x1C = 0.0f;

        pinStatus.pinBits[0] = pinStatus.pinBits[1] = pinStatus.pinBits[2] = pinStatus.pinBits[3] = -1;
        pinStatus.pinCount = 10;
    }
};

//! @}

#endif
