#ifndef RP_SPORTS_BOW_GATE_H
#define RP_SPORTS_BOW_GATE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowObjBase.h>
#include <Pack/RPSports/RPBowScene/RPBowModelPair.h>

//! @addtogroup rp_bow
//! @{

class RPBowGate : public RPBowObjBase {
public:
    // total size: 0xB4
    virtual ~RPBowGate();                 // at 0x8
    virtual void resetScene();            // at 0xC
    virtual void draw(void* pCullingCtx); // at 0x10
    virtual void update();                // at 0x14

    RPGrpModelPair models[3];       // offset 0x4, size 0x18
    nw4r::math::MTX34 blurMtxs[3];  // offset 0x1C, size 0x90
    bool isActive;                  // offset 0xAC, size 0x1
    u8 pad1[3];                     // offset 0xAD, size 0x3
    f32 speed;                      // offset 0xB0, size 0x4

    void setBlurModels(RPGrpModel* pReal1, RPGrpModel* pReal2, RPGrpModel* pReal3, RPGrpModel* pRefl1, RPGrpModel* pRefl2, RPGrpModel* pRefl3);
    void updateBlurTransform(const nw4r::math::MTX34* pBaseMtx, f32 speed);
};

//! @}

#endif
