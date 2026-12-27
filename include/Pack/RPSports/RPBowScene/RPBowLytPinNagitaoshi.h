#ifndef RP_SPORTS_BOW_LYT_PIN_NAGITAOSHI_H
#define RP_SPORTS_BOW_LYT_PIN_NAGITAOSHI_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowLytBase.h>

struct SceneContext;

//! @addtogroup rp_bow
//! @{

struct StagePane {
    // total size: 0xC
    nw4r::lyt::Pane* lineBG;   // offset 0x0, size 0x4
    nw4r::lyt::Pane* line;     // offset 0x4, size 0x4
    RPSysLytAnmObj* stageAnm;  // offset 0x8, size 0x4
};

class RPBowLytPinNagitaoshi : public RPBowLytBase, public IRPSysHostIOSocket {
public:
    virtual ~RPBowLytPinNagitaoshi();

    RPSysLayout* mpLayout;        // offset 0x10, size 0x4
    s32 mAnimationState;          // offset 0x14, size 0x4
    nw4r::lyt::Pane* mpRootPane;  // offset 0x18, size 0x4
    StagePane mStages[10];        // offset 0x1C, size 0x78
    nw4r::lyt::Pane* mpPins[91];  // offset 0x94, size 0x16C

    virtual void init(RPSysLytResAccessor* acc, RPSysMessage* pMsg);
    virtual void reset();
    virtual void calc(SceneContext* pContext);
    virtual void draw();
    virtual bool isFinished() const;
};

//! @}

#endif
