#ifndef RP_SPORTS_BOW_BALL_MODEL_H
#define RP_SPORTS_BOW_BALL_MODEL_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowObjBase.h>
#include <Pack/RPSports/RPBowScene/RPBowModelPair.h>

//! @addtogroup rp_bow
//! @{

class RPBowBallModel : public RPBowObjBase {
public:
    // total size: 0x88
    virtual ~RPBowBallModel();     // at 0x8
    virtual void resetScene();     // at 0xC
    virtual void draw(void* pCtx); // at 0x10
    virtual void update();         // at 0x14

    RPGrpModelPair models[8];            // offset 0x4, size 0x40
    nw4r::math::MTX34 mtx;               // offset 0x44, size 0x30
    f32 field_0x74;                      // offset 0x74, size 0x4
    u32 index;                           // offset 0x78, size 0x4
    f32 alpha;                           // offset 0x7C, size 0x4
    RPGrpShadowTexture* pShadowTexture;  // offset 0x80, size 0x4
    BOOL disableShadow;                  // offset 0x84, size 0x4

    void fn_8032ADF4(void);
    void setModelSet(u32 index, RPGrpModel* modelA, RPGrpModel* modelB);
};

//! @}

#endif
