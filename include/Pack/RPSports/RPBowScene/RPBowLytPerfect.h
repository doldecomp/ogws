#ifndef RP_SPORTS_BOW_LYT_PERFECT_H
#define RP_SPORTS_BOW_LYT_PERFECT_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

class RPBowLytPerfect {
public:
    // total size: 0x24
    u8 pad_0x00[0x4];             // offset 0x0, size 0x4
    u8 mIsVisible;                // offset 0x4, size 0x1
    u8 pad_0x05[0x3];             // offset 0x5, size 0x3
    u32 mDrawGroup;               // offset 0x8, size 0x4
    RPSysLayout* mpLayout;        // offset 0xC, size 0x4
    RPSysEffect* mpHubukiEffect;  // offset 0x10, size 0x4
    s32 mState;                   // offset 0x14, size 0x4
    RPSysLytAnmObj* mpAnmIn;      // offset 0x18, size 0x4
    RPSysLytAnmObj* mpAnmOut;     // offset 0x1C, size 0x4
    nw4r::lyt::Pane* mpRootPane;  // offset 0x20, size 0x4

    void init(RPSysLytResAccessor* pAccessor, RPSysMessage* pMessage);
    void reset();
    void calc();
    void draw();
};

//! @}

#endif
