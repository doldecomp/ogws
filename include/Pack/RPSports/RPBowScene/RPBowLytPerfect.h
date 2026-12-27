#ifndef RP_SPORTS_BOW_LYT_PERFECT_H
#define RP_SPORTS_BOW_LYT_PERFECT_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBowScene/RPBowLytBase.h>

//! @addtogroup rp_bow
//! @{

class RPBowLytPerfect : public RPBowLytBase {
public:
    // total size: 0x24
    RPSysLayout* mpLayout;        // offset 0xC, size 0x4
    RPSysEffect* mpHubukiEffect;  // offset 0x10, size 0x4
    s32 mState;                   // offset 0x14, size 0x4
    RPSysLytAnmObj* mpAnmIn;      // offset 0x18, size 0x4
    RPSysLytAnmObj* mpAnmOut;     // offset 0x1C, size 0x4
    nw4r::lyt::Pane* mpRootPane;  // offset 0x20, size 0x4

    virtual void init(RPSysLytResAccessor* pAccessor, RPSysMessage* pMessage);
    virtual void reset();
    virtual void calc(SceneContext* pContext);
    virtual void draw();
    virtual bool isFinished() const;
};

//! @}

#endif
