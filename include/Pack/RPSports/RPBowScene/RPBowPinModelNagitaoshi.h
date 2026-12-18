#ifndef RP_SPORTS_BOW_PIN_MODEL_NAGITAOSHI_H
#define RP_SPORTS_BOW_PIN_MODEL_NAGITAOSHI_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

struct PinMatrixPair {
    // total size: 0x60
    nw4r::math::MTX34 realMtx;        // offset 0x0, size 0x30
    nw4r::math::MTX34 reflectionMtx;  // offset 0x30, size 0x30
};

class RPBowPinModelNagitaoshi : public RP_DEBUG_STUB_1, public IRPGrpModelCallback {
public:
    virtual ~RPBowPinModelNagitaoshi();
    virtual void VF_0x0C();                         // at 0xC
    virtual void VF_0x10();                         // at 0x10
    virtual void copyMatrices(RPGrpModel* pOther);  // at 0x14

    RPGrpModel* mpModels[2];         // offset 0x8, size 0x8
    PinMatrixPair mMatrixPairs[91];  // offset 0x10, size 0x2220

    RPBowPinModelNagitaoshi();
    void fn_80340304();
    void setModels(RPGrpModel* pRealModel, RPGrpModel* pReflectionModel);
    void fn_8034021C();
    void updateModels();
    void fn_80340194();
    void transformMatrix(int pinIndex, const nw4r::math::MTX34* pMtx, f32 yOffset);
    void clearMatrices(int startIndex);
};

//! @}

#endif
