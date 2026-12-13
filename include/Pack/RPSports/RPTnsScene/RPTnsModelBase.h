#ifndef RP_SPORTS_TNS_MODEL_BASE_H
#define RP_SPORTS_TNS_MODEL_BASE_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Base class for Tennis scene 3D models/props
 */
class RPTnsModelBase : public RP_DEBUG_STUB_2 {
public:
    RPTnsModelBase();
    virtual ~RPTnsModelBase() {} // at 0x8

    virtual void OnReset();                                    // at 0xC
    virtual void OnCreate() {}                                 // at 0x10
    virtual void VF_0x14() {}                                  // at 0x14
    virtual void VF_0x18() {}                                  // at 0x18
    virtual void VF_0x1C() {}                                  // at 0x1C
    virtual void VF_0x20() {}                                  // at 0x20
    virtual void VF_0x24() {}                                  // at 0x24
    virtual void VF_0x28() {}                                  // at 0x28
    virtual void VF_0x2C() {}                                  // at 0x2C
    virtual void VF_0x30() {}                                  // at 0x30
    virtual void VF_0x34(s32, s32) {}                          // at 0x34
    virtual void VF_0x38(s32, s32, s32, s32, f32) {}           // at 0x38
    virtual void OnActivate() {}                               // at 0x3C
    virtual void OnDeactivate() {}                             // at 0x40

    void Reset();

    BOOL isActive() const {
        return mIsActive;
    }

    void setActive(BOOL active) {
        mIsActive = active;
    }

protected:
    BOOL mIsActive; // at 0x4
};

//! @}

#endif
