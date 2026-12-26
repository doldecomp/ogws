#ifndef RP_SPORTS_BOW_PINSETTER_H
#define RP_SPORTS_BOW_PINSETTER_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

class RPBowPinsetter : public RP_DEBUG_STUB_1 {
public:
    // total size: 0x4C
    virtual ~RPBowPinsetter();

    RPGrpModel* mpModel[2];  // offset 0x4, size 0x8
    nw4r::math::MTX34 mMtx;  // offset 0xC, size 0x30
    int mPrimaryState;       // offset 0x3C, size 0x4
    int mSequencePhase;      // offset 0x40, size 0x4
    float mAngle;            // offset 0x44, size 0x4
    float mFrameTimer;       // offset 0x48, size 0x4

    void fn_80323790();

    void setModels(RPGrpModel* pModel0, RPGrpModel* pModel1);
    void reset();
    void setOffsetXZ(f32 x, f32 z);
    void calc();
};

//! @}

#endif
