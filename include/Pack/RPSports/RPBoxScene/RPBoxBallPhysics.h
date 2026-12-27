#ifndef RP_BOX_BALL_PHYSICS_H
#define RP_BOX_BALL_PHYSICS_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

struct BoxBallPhysics {
    f32 Mass() const { return mass; }
    void Gravity(f32 g) { vertical -= g * Mass(); }
    f32 mass;
    u8 pad[0x34 - 4];
    f32 inverseMass;
    u8 pad38[0x68 - 0x38];
    nw4r::math::VEC3 position;
    u8 pad74[0x8C - 0x74];
    f32 lateral;
    f32 vertical;
    f32 depth;
    u8 pad98[0xE4 - 0x98];
    virtual ~BoxBallPhysics();
    virtual void Reset();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void GetMatrix(nw4r::math::MTX34* out);
};

#endif
