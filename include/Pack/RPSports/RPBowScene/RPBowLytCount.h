#ifndef RP_SPORTS_BOW_LYT_COUNT_H
#define RP_SPORTS_BOW_LYT_COUNT_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowLytBase.h>

struct SceneContext;

//! @addtogroup rp_bow
//! @{

struct TrainingLifePane {
    // total size: 0x28
    RPSysLytAnmObj* sizes[2];      // offset 0x0, size 0x8
    s32 activeIdx1;                // offset 0x8, size 0x4
    RPSysLytAnmObj* colors[5];     // offset 0xC, size 0x14
    s32 activeIdx2;                // offset 0x20, size 0x4
    nw4r::lyt::Pane* pane;         // offset 0x24, size 0x4
};

class RPBowLytCount : public RPBowLytBase, public IRPSysHostIOSocket {
public:
    virtual ~RPBowLytCount();

    RPSysLayout* mpLayout;          // offset 0x10, size 0x4
    s32 mAnimationState;            // offset 0x14, size 0x4
    nw4r::lyt::Pane* mpRootPane;    // offset 0x18, size 0x4
    TrainingLifePane mAnmPanes[5];  // offset 0x1C, size 0xC8

    virtual void init(RPSysLytResAccessor* acc, RPSysMessage* pMsg);
    virtual void reset();
    virtual void calc(SceneContext* pContext);
    virtual void draw();
    virtual bool isFinished() const;

private:
    void updateTransition(SceneContext* pContext);
};

//! @}

#endif
