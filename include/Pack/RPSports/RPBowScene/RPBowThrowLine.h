#ifndef RP_SPORTS_BOW_THROW_LINE_H
#define RP_SPORTS_BOW_THROW_LINE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

class RPBowThrowLine : public RP_DEBUG_STUB_1 {
public:
    // total size: 0x6C
    virtual ~RPBowThrowLine();  // offset 0x0, size 0x4
    RPGrpModel* mpMainModel;          // offset 0x4, size 0x4
    RPGrpModel* mpUnkModel;           // offset 0x8, size 0x4
    RPGrpModel* mpDotModels[16];      // offset 0xC, size 0x40
    u32 mActiveModelIndex;            // offset 0x4C, size 0x4
    u8 mIsVisible;                    // offset 0x50, size 0x1
    u8 pad51[3];                      // offset 0x51, size 0x3
    f32 mStartX;                      // offset 0x54, size 0x4
    f32 mAngle;                       // offset 0x58, size 0x4
    f32 unk_0x5C;                     // offset 0x5C, size 0x4
    u32 unk_0x60;                     // offset 0x60, size 0x4
    f32 mLimitCenter;                 // offset 0x64, size 0x4
    f32 mLimitWidth;                  // offset 0x68, size 0x4

    void setMainModels(RPGrpModel* pMainModel, RPGrpModel* pUnkModel);
    void setDotModel(u32 index, RPGrpModel* pDotModel);
    void initialize();
    void reset();
    void draw();
};

//! @}

#endif
