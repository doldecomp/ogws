#ifndef RP_SPORTS_BOW_CHALLENGE_DATA_MANAGER_H
#define RP_SPORTS_BOW_CHALLENGE_DATA_MANAGER_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowPhysics.h>

//! @addtogroup rp_bow
//! @{

struct PinHitState {
    // total size: 0x8
    f32 hitTimer;  // offset 0x0, size 0x4
    f32 unk_04;    // offset 0x4, size 0x4
};

struct ObstacleDef {
    // total size: 0x10
    f32 scale;    // offset 0x0, size 0x4
    f32 unk_04;   // offset 0x4, size 0x4
    f32 offsetX;  // offset 0x8, size 0x4
    f32 offsetZ;  // offset 0xC, size 0x4
};

struct ObstacleSet {
    // total size: 0x150
    ObstacleDef obstacles[16];  // offset 0x0, size 0x100
    PinHitState pins[10];       // offset 0x100, size 0x50
};

struct CollisionTriangleState {
    // total size: 0x58
    nw4r::math::VEC3 vec0;    // offset 0x0, size 0xC
    nw4r::math::VEC3 vec1;    // offset 0xC, size 0xC
    nw4r::math::VEC3 vec2;    // offset 0x18, size 0xC

    nw4r::math::VEC3 cross0;  // offset 0x24, size 0xC
    nw4r::math::VEC3 cross1;  // offset 0x30, size 0xC
    nw4r::math::VEC3 cross2;  // offset 0x3C, size 0xC
    nw4r::math::VEC3 cross3;  // offset 0x48, size 0xC

    f32 edgeBias;             // offset 0x54, size 0x4
};

struct ObstacleInstance {
    // total size: 0x524
    u8 active;                             // offset 0x0, size 0x1
    CollisionTriangleState triangles[12];  // offset 0x4, size 0x420
    PhysicsBody body;                      // offset 0x424, size 0xFC
    f32 baseScale;                         // offset 0x520, size 0x4
};

struct ObstacleDataHeader {
    u8 unk_00[0x28];
    u32 offset_28;
    u32 setsOffset;
    u32 setCount;
    u8 unk_34[0x10];
};

class RPBowChallengeDataManager {
public:
    // total size: 0x18
    ObstacleInstance* obstacles;       // offset 0x0, size 0x4
    ObstacleInstance* savedObstacles;  // offset 0x4, size 0x4
    ObstacleDataHeader* header;       // offset 0x8, size 0x4
    void* unkPtr_0xC;                 // offset 0xC, size 0x4
    ObstacleSet* dataPtr;             // offset 0x10, size 0x4
    u8 unk_14;                        // offset 0x14, size 0x1

    void initialize(ObstacleDataHeader* pData);
    void saveObstacles();
    void restoreObstacles();
    u32 getDataSize();
    u32 checkObstacleCollision(u32 obstacleSetIdx, nw4r::math::VEC3* ball);
    u32 checkObstaclePassed(u32 obstacleSetIdx, nw4r::math::VEC3* ball);
    void resetLaneObstacles(u32 obstacleSetIdx, u32 isRightSide, f32 spawnZ);
    void updateObstacleCollisionBounds();
};

//! @}

#endif
