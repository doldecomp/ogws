#ifndef RP_SPORTS_BOW_PHYSICS_H
#define RP_SPORTS_BOW_PHYSICS_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

struct PhysicsBodyState {
    // total size: 0xF4

    nw4r::math::VEC3 position;           // offset 0x0, size 0xC
    nw4r::math::VEC3 linearVelocity;     // offset 0xC, size 0xC
    nw4r::math::VEC3 previousPosition;   // offset 0x18, size 0xC

    nw4r::math::VEC3 minPositionDelta;   // offset 0x24, size 0xC
    nw4r::math::VEC3 maxPositionDelta;   // offset 0x30, size 0xC

    nw4r::math::VEC3 minVelocityDelta;   // offset 0x3C, size 0xC
    nw4r::math::VEC3 maxVelocityDelta;   // offset 0x48, size 0xC

    f32 linearDamping;                   // offset 0x54, size 0x4

    nw4r::math::VEC3 basisX;             // offset 0x58, size 0xC
    nw4r::math::VEC3 basisY;             // offset 0x64, size 0xC
    nw4r::math::VEC3 basisZ;             // offset 0x70, size 0xC

    nw4r::math::VEC3 angularVelXY;       // offset 0x7C, size 0xC
    nw4r::math::VEC3 angularVelYZ;       // offset 0x88, size 0xC
    nw4r::math::VEC3 angularVelZX;       // offset 0x94, size 0xC

    nw4r::math::VEC3 minAngularDeltaXY;  // offset 0xA0, size 0xC
    nw4r::math::VEC3 maxAngularDeltaXY;  // offset 0xAC, size 0xC

    nw4r::math::VEC3 minAngularDeltaYZ;  // offset 0xB8, size 0xC
    nw4r::math::VEC3 maxAngularDeltaYZ;  // offset 0xC4, size 0xC

    nw4r::math::VEC3 minAngularDeltaZX;  // offset 0xD0, size 0xC
    nw4r::math::VEC3 maxAngularDeltaZX;  // offset 0xDC, size 0xC

    f32 angularDamping;                  // offset 0xE8, size 0x4
    f32 angularResponseScale;            // offset 0xEC, size 0x4
    f32 interactionRadius;               // offset 0xF0, size 0x4
};

struct PhysicsBody {
    // total size: 0xFC

    void setLinearDamping(f32 value) DECOMP_DONT_INLINE;
    void setAngularDamping(f32 value) DECOMP_DONT_INLINE;
    void setInteractionRadius(f32 value) DECOMP_DONT_INLINE;
    void setAngularResponseScale(f32 value) DECOMP_DONT_INLINE;
    void initialize(f32 radius, f32 response, f32 linearDamping,
                    f32 angularDamping);
    void buildContactRotation(nw4r::math::VEC3& rX, nw4r::math::VEC3& rY,
                              nw4r::math::VEC3& rZ, const nw4r::math::VEC3& rArm,
                              const nw4r::math::VEC3& rDelta);
    void applyImpulse(const nw4r::math::VEC3& rPoint,
                      const nw4r::math::VEC3& rImpulse, bool linear,
                      bool angular, f32 response);
    void accumulateRotation(const nw4r::math::VEC3& rArm,
                            const nw4r::math::VEC3& rDelta);
    void accumulateVelocity(const nw4r::math::VEC3& rDelta) DECOMP_DONT_INLINE;
    void accumulatePosition(const nw4r::math::VEC3& rDelta);
    void orthonormalize();
    void applyDeltas();

    virtual void integrate(); // at 0x8
    virtual void reset() {    // at 0xC
        state.position = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.linearVelocity = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.basisX = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.basisY = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.basisZ = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.angularVelXY = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.angularVelYZ = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.angularVelZX = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.minPositionDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.maxPositionDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.minVelocityDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.maxVelocityDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.minAngularDeltaXY = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.maxAngularDeltaXY = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.minAngularDeltaYZ = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.maxAngularDeltaYZ = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.minAngularDeltaZX = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.maxAngularDeltaZX = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
        state.previousPosition = state.position;
    }

    PhysicsBodyState state; // offset 0x4, size 0xF4
    u8 flags;               // offset 0xF8, size 0x1
    u8 pad_F9[0x3];         // offset 0xF9, size 0x3
};

struct PinSubVecs {
    // total size: 0x1C
    nw4r::math::VEC3 center;       // offset 0x0, size 0xC
    nw4r::math::VEC3 displacement; // offset 0xC, size 0xC
    f32 radius;                    // offset 0x18, size 0x4
};

struct PinPhysicsBody : public PhysicsBody {
    // total size: 0x2B4
    enum Mode { MODE_FREE = 0, MODE_LIFT = 1, MODE_HOLD = 2, MODE_LOWER = 3 };

    // PhysicsBody                  // offset 0x0, size 0xFC
    nw4r::math::VEC3 homePosition; // offset 0xFC, size 0xC
    nw4r::math::MTX34 transform;   // offset 0x108, size 0x30
    nw4r::math::VEC3 unkVec_0x138; // offset 0x138, size 0xC
    nw4r::math::VEC3 unkVec_0x144; // offset 0x144, size 0xC
    nw4r::math::VEC3 unkVec_0x150; // offset 0x150, size 0xC
    nw4r::math::VEC3 unkVec_0x15C; // offset 0x15C, size 0xC
    f32 height;                    // offset 0x168, size 0x4
    f32 centerHeight;              // offset 0x16C, size 0x4
    PinSubVecs pinVecs[8];         // offset 0x170, size 0xE0
    u8 fallen;                     // offset 0x250, size 0x1
    u8 isActive;                   // offset 0x251, size 0x1
    u8 pad_0x252[0x2];             // offset 0x252, size 0x2
    const f32* pShape;             // offset 0x254, size 0x4
    const f32* pRadii;             // offset 0x258, size 0x4
    const f32* pAltRadii;          // offset 0x25C, size 0x4
    const f32* pSpacing;           // offset 0x260, size 0x4
    int field_0x264;               // offset 0x264, size 0x4
    u8 flag_0x268;                 // offset 0x268, size 0x1
    u8 flag_0x269;                 // offset 0x269, size 0x1
    u8 flag_0x26A;                 // offset 0x26A, size 0x1
    u8 pad_0x26B;                  // offset 0x26B, size 0x1
    int field_0x26C;               // offset 0x26C, size 0x4
    int field_0x270;               // offset 0x270, size 0x4
    int field_0x274;               // offset 0x274, size 0x4
    int field_0x278;               // offset 0x278, size 0x4
    f32 fallenMoveLimit;           // offset 0x27C, size 0x4
    f32 fallenSpinLimit;           // offset 0x280, size 0x4
    f32 standingMoveLimit;         // offset 0x284, size 0x4
    f32 standingSpinLimit;         // offset 0x288, size 0x4
    Mode mode;                     // offset 0x28C, size 0x4
    u8 flag_0x290;                 // offset 0x290, size 0x1
    u8 pad_0x291[0x3];             // offset 0x291, size 0x3
    f32 maxAngularSpeed;           // offset 0x294, size 0x4
    RPSndObject* pSound;           // offset 0x298, size 0x4
    u8 flag_0x29C;                 // offset 0x29C, size 0x1
    u8 pad_0x29D[0x3];             // offset 0x29D, size 0x3
    void* unkPtr_0x2A0;            // offset 0x2A0, size 0x4
    int restCount;                 // offset 0x2A4, size 0x4
    u8 settled;                    // offset 0x2A8, size 0x1
    u8 pad_0x2A9[3];               // offset 0x2A9, size 0x3
    int unkCounter_0x2AC;          // offset 0x2AC, size 0x4
    int enlargedFrames;            // offset 0x2B0, size 0x4

    PinPhysicsBody();
    virtual void reset() override; // at 0xC

    void fn_8032A81C();

    void updateTransform();
    void resetOrientation();
    void updateRestState();
    void updateSoundPosition();
    void limitSpin(nw4r::math::VEC3& rSpin, f32 limitSq);
    void updateCollisionSpheres(f32 blend);
    void getCollisionSphere(int index, nw4r::math::VEC3* pCenter, f32* pRadius,
                            nw4r::math::VEC3* pDisplacement);
    void setGeometry(const nw4r::math::VEC3& rHome, f32 pinHeight, f32 centerY,
                     const f32* pBase, const f32* pSteps, const f32* pProfile,
                     f32 spinLimit, const f32* pAlternate);
};

// Rack index order for PinManager's pPinBodies
//  [6] [7] [8] [9]
//    [3] [4] [5]
//      [1] [2]
//        [0]
struct PinManager {
    PinPhysicsBody* pPinBodies[10];  // offset 0x0, size 0x28
};

struct BowlingPhysicsData {
    // total size: 0x2D0
    u8 flag_00;          // offset 0x0, size 0x1
    u8 flag_01;          // offset 0x1, size 0x1
    u8 flag_02;          // offset 0x2, size 0x1
    u8 flag_03;          // offset 0x3, size 0x1
    u8 flag_04;          // offset 0x4, size 0x1
    u8 flag_05;          // offset 0x5, size 0x1
    u8 flag_06;          // offset 0x6, size 0x1
    u8 flag_07;          // offset 0x7, size 0x1
    f32 field_08;        // offset 0x8, size 0x4
    f32 field_0C;        // offset 0xC, size 0x4
    f32 field_10;        // offset 0x10, size 0x4
    f32 laneWidth;       // offset 0x14, size 0x4
    f32 field_18;        // offset 0x18, size 0x4
    f32 field_1C;        // offset 0x1C, size 0x4
    f32 field_20;        // offset 0x20, size 0x4
    f32 field_24;        // offset 0x24, size 0x4
    f32 field_28;        // offset 0x28, size 0x4
    f32 field_2C;        // offset 0x2C, size 0x4
    f32 field_30;        // offset 0x30, size 0x4
    f32 field_34;        // offset 0x34, size 0x4
    f32 field_38;        // offset 0x38, size 0x4
    f32 field_3C;        // offset 0x3C, size 0x4
    f32 field_40;        // offset 0x40, size 0x4
    f32 field_44;        // offset 0x44, size 0x4
    f32 field_48;        // offset 0x48, size 0x4
    f32 field_4C;        // offset 0x4C, size 0x4
    f32 field_50;        // offset 0x50, size 0x4
    f32 field_54;        // offset 0x54, size 0x4
    f32 field_58;        // offset 0x58, size 0x4
    f32 field_5C;        // offset 0x5C, size 0x4
    f32 field_60;        // offset 0x60, size 0x4
    f32 field_64;        // offset 0x64, size 0x4
    f32 field_68;        // offset 0x68, size 0x4
    f32 field_6C;        // offset 0x6C, size 0x4
    f32 pinGravity;      // offset 0x70, size 0x4
    f32 pinLinearDamping; // offset 0x74, size 0x4
    f32 pinAngularDamping; // offset 0x78, size 0x4
    f32 pinInteractionRadius; // offset 0x7C, size 0x4
    f32 pinAngularResponseScale; // offset 0x80, size 0x4
    f32 field_84;        // offset 0x84, size 0x4
    f32 field_88;        // offset 0x88, size 0x4
    f32 field_8C;        // offset 0x8C, size 0x4
    f32 pinCenterHeight; // offset 0x90, size 0x4
    f32 field_94;        // offset 0x94, size 0x4
    f32 field_98;        // offset 0x98, size 0x4
    f32 field_9C;        // offset 0x9C, size 0x4
    f32 field_A0;        // offset 0xA0, size 0x4
    f32 field_A4;        // offset 0xA4, size 0x4
    f32 field_A8;        // offset 0xA8, size 0x4
    f32 field_AC;        // offset 0xAC, size 0x4
    f32 field_B0;        // offset 0xB0, size 0x4
    f32 field_B4;        // offset 0xB4, size 0x4
    f32 field_B8;        // offset 0xB8, size 0x4
    f32 field_BC;        // offset 0xBC, size 0x4
    f32 field_C0;        // offset 0xC0, size 0x4
    f32 field_C4;        // offset 0xC4, size 0x4
    f32 field_C8;        // offset 0xC8, size 0x4
    f32 field_CC;        // offset 0xCC, size 0x4
    f32 field_D0;        // offset 0xD0, size 0x4
    f32 field_D4;        // offset 0xD4, size 0x4
    f32 field_D8;        // offset 0xD8, size 0x4
    f32 field_DC;        // offset 0xDC, size 0x4
    f32 field_E0;        // offset 0xE0, size 0x4
    f32 field_E4;        // offset 0xE4, size 0x4
    f32 field_E8;        // offset 0xE8, size 0x4
    f32 field_EC;        // offset 0xEC, size 0x4
    f32 field_F0;        // offset 0xF0, size 0x4
    f32 field_F4;        // offset 0xF4, size 0x4
    f32 field_F8;        // offset 0xF8, size 0x4
    f32 field_FC;        // offset 0xFC, size 0x4
    f32 field_100;       // offset 0x100, size 0x4
    f32 overlapResponse; // offset 0x104, size 0x4
    f32 field_108;       // offset 0x108, size 0x4
    f32 field_10C;       // offset 0x10C, size 0x4
    f32 ballRadius;      // offset 0x110, size 0x4
    f32 field_114;       // offset 0x114, size 0x4
    f32 field_118;       // offset 0x118, size 0x4
    f32 field_11C;       // offset 0x11C, size 0x4
    f32 field_120;       // offset 0x120, size 0x4
    f32 field_124;       // offset 0x124, size 0x4
    f32 field_128;       // offset 0x128, size 0x4
    f32 field_12C;       // offset 0x12C, size 0x4
    f32 field_130;       // offset 0x130, size 0x4
    f32 field_134;       // offset 0x134, size 0x4
    f32 field_138;       // offset 0x138, size 0x4
    f32 field_13C;       // offset 0x13C, size 0x4
    f32 field_140;       // offset 0x140, size 0x4
    f32 field_144;       // offset 0x144, size 0x4
    f32 field_148;       // offset 0x148, size 0x4
    f32 field_14C;       // offset 0x14C, size 0x4
    f32 field_150;       // offset 0x150, size 0x4
    f32 field_154;       // offset 0x154, size 0x4
    f32 field_158;       // offset 0x158, size 0x4
    f32 field_15C;       // offset 0x15C, size 0x4
    f32 field_160;       // offset 0x160, size 0x4
    f32 field_164;       // offset 0x164, size 0x4
    f32 field_168;       // offset 0x168, size 0x4
    f32 field_16C;       // offset 0x16C, size 0x4
    f32 field_170;       // offset 0x170, size 0x4
    f32 field_174;       // offset 0x174, size 0x4
    f32 field_178;       // offset 0x178, size 0x4
    f32 field_17C;       // offset 0x17C, size 0x4
    f32 field_180;       // offset 0x180, size 0x4
    f32 field_184;       // offset 0x184, size 0x4
    f32 field_188;       // offset 0x188, size 0x4
    f32 field_18C;       // offset 0x18C, size 0x4
    f32 field_190;       // offset 0x190, size 0x4
    f32 field_194;       // offset 0x194, size 0x4
    f32 field_198;       // offset 0x198, size 0x4
    f32 field_19C;       // offset 0x19C, size 0x4
    f32 field_1A0;       // offset 0x1A0, size 0x4
    f32 field_1A4;       // offset 0x1A4, size 0x4
    f32 field_1A8;       // offset 0x1A8, size 0x4
    f32 field_1AC;       // offset 0x1AC, size 0x4
    f32 field_1B0;       // offset 0x1B0, size 0x4
    f32 field_1B4;       // offset 0x1B4, size 0x4
    f32 field_1B8;       // offset 0x1B8, size 0x4
    f32 field_1BC;       // offset 0x1BC, size 0x4
    f32 field_1C0;       // offset 0x1C0, size 0x4
    f32 field_1C4;       // offset 0x1C4, size 0x4
    f32 field_1C8;       // offset 0x1C8, size 0x4
    f32 field_1CC;       // offset 0x1CC, size 0x4
    f32 field_1D0;       // offset 0x1D0, size 0x4
    f32 field_1D4;       // offset 0x1D4, size 0x4
    f32 field_1D8;       // offset 0x1D8, size 0x4
    f32 field_1DC;       // offset 0x1DC, size 0x4
    f32 field_1E0;       // offset 0x1E0, size 0x4
    f32 field_1E4;       // offset 0x1E4, size 0x4
    f32 field_1E8;       // offset 0x1E8, size 0x4
    f32 field_1EC;       // offset 0x1EC, size 0x4
    f32 field_1F0;       // offset 0x1F0, size 0x4
    f32 field_1F4;       // offset 0x1F4, size 0x4
    f32 field_1F8;       // offset 0x1F8, size 0x4
    f32 field_1FC;       // offset 0x1FC, size 0x4
    f32 field_200;       // offset 0x200, size 0x4
    f32 field_204;       // offset 0x204, size 0x4
    f32 field_208;       // offset 0x208, size 0x4
    f32 field_20C;       // offset 0x20C, size 0x4
    f32 field_210;       // offset 0x210, size 0x4
    f32 field_214;       // offset 0x214, size 0x4
    f32 field_218;       // offset 0x218, size 0x4
    f32 field_21C;       // offset 0x21C, size 0x4
    f32 field_220;       // offset 0x220, size 0x4
    f32 field_224;       // offset 0x224, size 0x4
    f32 field_228;       // offset 0x228, size 0x4
    f32 field_22C;       // offset 0x22C, size 0x4
    f32 field_230;       // offset 0x230, size 0x4
    f32 field_234;       // offset 0x234, size 0x4
    f32 field_238;       // offset 0x238, size 0x4
    f32 field_23C;       // offset 0x23C, size 0x4
    f32 field_240;       // offset 0x240, size 0x4
    u8 field_244;        // offset 0x244, size 0x1
    u8 field_245;        // offset 0x245, size 0x1
    u8 field_246;        // offset 0x246, size 0x1
    u8 field_247;        // offset 0x247, size 0x1
    f32 field_248;       // offset 0x248, size 0x4
    f32 field_24C;       // offset 0x24C, size 0x4
    f32 field_250;       // offset 0x250, size 0x4
    f32 field_254;       // offset 0x254, size 0x4
    f32 field_258;       // offset 0x258, size 0x4
    f32 field_25C;       // offset 0x25C, size 0x4
    f32 field_260;       // offset 0x260, size 0x4
    f32 field_264;       // offset 0x264, size 0x4
    f32 field_268;       // offset 0x268, size 0x4
    f32 floats[20];      // offset 0x26C, size 0x50
    f32 field_2BC;       // offset 0x2BC, size 0x4
    f32 field_2C0;       // offset 0x2C0, size 0x4
    f32 field_2C4;       // offset 0x2C4, size 0x4
    f32 field_2C8;       // offset 0x2C8, size 0x4
    f32 field_2CC;       // offset 0x2CC, size 0x4
};

extern BowlingPhysicsData gBowlingPhysicsData;

//! @}

#endif
