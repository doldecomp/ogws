#ifndef RP_SPORTS_BOW_LYT_BASE_H
#define RP_SPORTS_BOW_LYT_BASE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

struct DummyLayoutBase {
    // total size: 0xC
    virtual void dummy();

    u8 mUnk4;         // offset 0x4, size 0x1
    u8 pad_0x5[0x3];  // offset 0x5, size 0x3
    u8 pad_0x8[0x4];  // offset 0x8, size 0x4
};

struct SceneContext;

class RPBowLytBase {
public:
    virtual void vf_08();
    virtual void init(RPSysLytResAccessor* pAccessor, RPSysMessage* pMessage) = 0;
    virtual void reset() = 0;
    virtual void calc(SceneContext* pContext) = 0;
    virtual void draw() = 0;
    virtual void vf_1C();
    virtual void vf_20();
    virtual void setVisible(bool visible);
    virtual bool isFinished() const = 0;
    virtual bool vf_2C() const;

    u8 mIsVisible;     // offset 0x4, size 0x1
    u32 mDrawGroup;    // offset 0x8, size 0x4
};

//! @}

#endif
