#ifndef RP_SPORTS_TNS_CAMERA_BASE_H
#define RP_SPORTS_TNS_CAMERA_BASE_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTnsActorBase.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Base class for Tennis scene cameras
 */
class RPTnsCameraBase : public RP_DEBUG_STUB_2 {
public:
    RPTnsCameraBase();
    virtual ~RPTnsCameraBase() {} // at 0x8

    virtual void OnReset();     // at 0xC
    virtual void VF_0x10() {}   // at 0x10
    virtual void VF_0x14() {}   // at 0x14
    virtual void VF_0x18() {}   // at 0x18
    virtual void OnCalculate(); // at 0x1C
    virtual void GetCameraParams(nw4r::math::VEC3* pPos,
                                 RPTnsActorBase::Mtx33* pRot,
                                 f32* pFov) { // at 0x20
        *pPos = mPos;
        *pRot = mRot;
        *pFov = mFov;
    }

    void Reset();
    void Calculate();
    void GetYawPitch(f32* pPitch, f32* pYaw);
    void CalcDirAngles(const nw4r::math::VEC3* pDir,
                       const RPTnsActorBase::Mtx33* pBasis, f32* pPitch,
                       f32* pYaw);

protected:
    s32 unk4;                     // at 0x4
    nw4r::math::VEC3 mPos;        // at 0x8
    RPTnsActorBase::Mtx33 mRot;   // at 0x14
    f32 mFov;                     // at 0x38
    f32 unk3C;                    // at 0x3C
    nw4r::math::VEC3* mpTarget;   // at 0x40
    nw4r::math::VEC3 unk44;       // at 0x44
    nw4r::math::VEC3 unk50;       // at 0x50
    f32 unk5C;                    // at 0x5C
};

//! @}

#endif
