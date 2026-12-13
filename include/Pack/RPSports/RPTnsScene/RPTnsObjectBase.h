#ifndef RP_SPORTS_TNS_OBJECT_BASE_H
#define RP_SPORTS_TNS_OBJECT_BASE_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Base class for Tennis 3D scene objects (court, net, props, etc.)
 */
class RPTnsObjectBase : public RP_DEBUG_STUB_2 {
public:
    struct Row3 {
        union {
            nw4r::math::_VEC3 v;
            f32 a[3];
        };
    };
    struct Mtx33 {
        Row3 v[3];
        Mtx33& operator=(const Mtx33& rhs) {
            v[0] = rhs.v[0];
            v[1] = rhs.v[1];
            v[2] = rhs.v[2];
            return *this;
        }
    };

public:
    RPTnsObjectBase();
    virtual ~RPTnsObjectBase() {} // at 0x8

    virtual void VF_0x0C() {}
    virtual void VF_0x10() {}
    virtual void VF_0x14() {}
    virtual void VF_0x18() {}
    virtual void VF_0x1C() {}
    virtual void VF_0x20() {}
    virtual void VF_0x24() {}
    virtual void VF_0x28() {}

protected:
    s32 unk4;                // at 0x4
    s32 unk8;                // at 0x8
    nw4r::math::VEC3 mPos;   // at 0xC
    Mtx33 mRot;              // at 0x18
    nw4r::math::VEC3 mScale; // at 0x3C
};

//! @}

#endif
