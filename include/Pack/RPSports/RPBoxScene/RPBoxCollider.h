#ifndef RP_BOX_COLLIDER_H
#define RP_BOX_COLLIDER_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

struct BoxCollisionInfo {
    u32 flags;
    u16 mask;
    u8 type;
    u16 id;
    void* owner;
};

struct BoxCollisionContact {
    u8 unk0[0x1C];
    const nw4r::math::VEC3* offset;
};

class RPBoxCollider {
protected:
    u8 mFlags;
    u8 mEnabled;
    int mShape;
    Vec mCenter;
    Vec mSize;
    u32 mUnk20;
    Vec mVelocity;
    Vec mAcceleration;
    u32 mUnk3C;
    union {
        BoxCollisionInfo* mpInfo;
        int mInitialIndex;
    };
    f32 mRadius;
    u8 mUnk48[0x14];

public:
    RPBoxCollider() {
        mFlags = 0;
        mEnabled = 1;
        mShape = 0;
        mCenter.x = 0.0f;
        mCenter.y = 0.0f;
        mCenter.z = 0.0f;
        mSize.x = 0.0f;
        mSize.y = 0.0f;
        mSize.z = 0.0f;
        mAcceleration.x = mAcceleration.y = mAcceleration.z = 0.0f;
        mVelocity.x = mVelocity.y = mVelocity.z = 0.0f;
        mpInfo = NULL;
    }
    virtual ~RPBoxCollider() {}
    virtual void Init();
    virtual void ResetMotion();
    virtual void VF_0x14();
    virtual bool VF_0x18();
    virtual void VF_0x1C(RPBoxCollider*, BoxCollisionContact*, f32);

    void SetSphere(f32 radius) {
        mShape = 1;
        mRadius = radius;
        if (!(mFlags & 1)) {
            mSize.x = mSize.y = mSize.z = radius;
        }
    }

    void SetCenter(const Vec& center) {
        mCenter.x = center.x;
        mCenter.y = center.y;
        mCenter.z = center.z;
    }
};

#endif
