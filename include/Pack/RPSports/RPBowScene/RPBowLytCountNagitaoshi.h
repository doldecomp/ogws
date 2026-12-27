#ifndef RP_SPORTS_BOW_LYT_COUNT_NAGITAOSHI_H
#define RP_SPORTS_BOW_LYT_COUNT_NAGITAOSHI_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBowScene/RPBowLytBase.h>

//! @addtogroup rp_bow
//! @{

struct PowerThrowsRoundPane {
    // total size: 0x1C
    RPSysLytAnmObj* anmObjs[4];  // offset 0x0, size 0x10
    s32 activeIdx;               // offset 0x10, size 0x4
    nw4r::lyt::Pane* pane1;      // offset 0x14, size 0x4
    nw4r::lyt::Pane* pane2;      // offset 0x18, size 0x4
};

class RPBowLytCountNagitaoshi : public RPBowLytBase {
public:
    RPSysLayout* mpLayout;               // offset 0xC, size 0x4
    s32 mAnimationState;                 // offset 0x10, size 0x4
    nw4r::lyt::Pane* mpRootPane;         // offset 0x14, size 0x4
    PowerThrowsRoundPane mAnmPanes[10];  // offset 0x18, size 0x118
    RPSysLytTextBox* mpTextBoxes[2][2];  // offset 0x130, size 0x10
    RPSysMessage* mpMessage;             // offset 0x140, size 0x4

    virtual void init(RPSysLytResAccessor* acc, RPSysMessage* msg);
    virtual void reset();
    virtual void calc(SceneContext* pContext);
    virtual void draw();
    virtual bool isFinished() const;

private:
    void updateScore(SceneContext* pContext);
    void updateTransition(SceneContext* pContext);
};

//! @}

#endif
