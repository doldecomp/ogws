#ifndef RP_SPORTS_BOW_PIN_MODEL_H
#define RP_SPORTS_BOW_PIN_MODEL_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

class RPBowPinModel : public RP_DEBUG_STUB_1, public IRPGrpModelCallback {
public:
    // total size: 0x3D8
    virtual ~RPBowPinModel();

    RPGrpModel* mModels[2];               // offset 0x8, size 0x8
    nw4r::math::MTX34 mMatrices[10][2];   // offset 0x10, size 0x3C0
    RPGrpShadowTexture* mpShadowTexture;  // offset 0x3D0, size 0x4
    u32 mUseShadows;                      // offset 0x3D4, size 0x4

    void initializeModels(RPGrpModel* realModel, RPGrpModel* reflectionModel);
    void fn_8034F440();
    void calc();
    void fn_8034F164();
    void copyMatricesToModel(RPGrpModel* pModel);
    void calculatePinTransforms(int index, f32 yOffset, nw4r::math::MTX34* pMtxA, nw4r::math::MTX34* pMtxB, nw4r::math::MTX34* pMtxC);
    void hideExcessPins(int count);
};

//! @}

#endif
