#ifndef RP_SPORTS_BOW_LYT_MOVE_EXPLAIN_H
#define RP_SPORTS_BOW_LYT_MOVE_EXPLAIN_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowLytBase.h>

struct SceneContext;

//! @addtogroup rp_bow
//! @{

class RPBowLytMoveExplain : public RPBowLytBase, public IRPSysHostIOSocket {
public:
    virtual ~RPBowLytMoveExplain();

    RPSysLayout* mpLayout;              // offset 0x10, size 0x4
    s32 mState;                         // offset 0x14, size 0x4
    nw4r::lyt::Pane* mpRootPane;        // offset 0x18, size 0x4
    RPSysLytAnmObj* mpBlinkAnm;         // offset 0x1C, size 0x4
    nw4r::lyt::Pane* mpPlusButton00;    // offset 0x20, size 0x4
    RPSysLytTextBox* mpPlusText00;      // offset 0x24, size 0x4
    RPSysLytTextBox* mpPlusText01;      // offset 0x28, size 0x4
    RPSysLytTextBox* mpAText00;         // offset 0x2C, size 0x4
    RPSysLytTextBox* mpAText01;         // offset 0x30, size 0x4
    RPSysMessage* mpMessage;            // offset 0x34, size 0x4
    u32 mUnk38;                         // offset 0x38, size 0x4
    u32 mUnk3C;                         // offset 0x3C, size 0x4
    u32 mUnk40;                         // offset 0x40, size 0x4
    s32 mUnk44;                         // offset 0x44, size 0x4
    RPSysLytAnmObj* mpChangeAnm[2];     // offset 0x48, size 0x8
    nw4r::lyt::Pane* mpChangePanes[2];  // offset 0x50, size 0x8
    RPSysLytAnmObj* mpOnOffAnm[2][2];  // offset 0x58, size 0x10
    nw4r::lyt::Pane* mpOnOffPanes[2];   // offset 0x68, size 0x8
    s32 mUnk70;                         // offset 0x70, size 0x4

    virtual void init(RPSysLytResAccessor* pAcc, RPSysMessage* pMsg);
    virtual void reset();
    virtual void calc(SceneContext* pContext);
    virtual void draw();
    virtual bool isFinished() const;

private:
    void startButtons();
};

//! @}

#endif
