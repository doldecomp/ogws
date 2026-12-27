#ifndef RP_SPORTS_BOW_PIN_MODEL_NAGITAOSHI_H
#define RP_SPORTS_BOW_PIN_MODEL_NAGITAOSHI_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowObjBase.h>

//! @addtogroup rp_bow
//! @{

class RPBowPinModelNagitaoshi : public RPBowObjBase, public IRPGrpModelCallback {
public:
    virtual ~RPBowPinModelNagitaoshi();
    virtual void resetScene();
    virtual void draw(void* pCtx);
    virtual void update();
    virtual void EditWorldMtx(RPGrpModel* pOther);

    RPGrpModel* mpModels[2];           // offset 0x8, size 0x8
    nw4r::math::MTX34 mMatrices[91][2]; // offset 0x10, real and reflected pin transforms

    RPBowPinModelNagitaoshi();
    void setModels(RPGrpModel* pRealModel, RPGrpModel* pReflectionModel);
    void transformMatrix(int pinIndex, const nw4r::math::MTX34* pMtx, f32 yOffset);
    void clearMatrices(int startIndex);
};

//! @}

#endif
