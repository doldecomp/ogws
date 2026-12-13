#ifndef RP_SPORTS_TNS_ACTOR_BASE_H
#define RP_SPORTS_TNS_ACTOR_BASE_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Base class for Tennis physics actors (players, ball, etc.)
 */
class RPTnsActorBase : public RP_DEBUG_STUB_2 {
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
    RPTnsActorBase();
    virtual ~RPTnsActorBase() {} // at 0x8

    virtual void OnReset(); // at 0xC
    virtual void VF_0x10() {}
    virtual void VF_0x14() {}
    virtual void VF_0x18() {}
    virtual void VF_0x1C() {}
    virtual void VF_0x20() {}
    virtual void VF_0x24() {}
    virtual void VF_0x28(s32) {}
    virtual void VF_0x2C() {}
    virtual void VF_0x30() {}
    virtual void VF_0x34() {}
    virtual void VF_0x38() {}
    virtual void VF_0x3C() {}
    virtual BOOL VF_0x40() {
        return FALSE;
    }
    virtual void VF_0x44() {}

    void Reset();

protected:
    s32 unk4;               // at 0x4
    nw4r::math::VEC3 mPos;  // at 0x8
    nw4r::math::VEC3 mVel;  // at 0x14
    Mtx33 mRot;             // at 0x20
    f32 unk44;              // at 0x44
    f32 unk48;              // at 0x48
};

//! @}

#endif
