#ifndef RP_SPORTS_BOW_LYT_COUNT_NAGITAOSHI_H
#define RP_SPORTS_BOW_LYT_COUNT_NAGITAOSHI_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

struct SceneContext;

//! @addtogroup rp_bow
//! @{

struct PowerThrowsRoundPane {
    // total size: 0x1C
    RPSysLytAnmObj* anmObjs[4];  // offset 0x0, size 0x10
    s32 activeIdx;               // offset 0x10, size 0x4
    nw4r::lyt::Pane* pane1;      // offset 0x14, size 0x4
    nw4r::lyt::Pane* pane2;      // offset 0x18, size 0x4
};

class RPBowLytCountNagitaoshi {
public:
    u8 pad_0[0x4];                       // offset 0x0, size 0x4
    bool unk04;                          // offset 0x4, size 0x1
    u8 pad_5[0x7];                       // offset 0x5, size 0x7
    RPSysLayout* mpLayout;               // offset 0xC, size 0x4
    s32 mAnimationState;                 // offset 0x10, size 0x4
    nw4r::lyt::Pane* mpRootPane;         // offset 0x14, size 0x4
    PowerThrowsRoundPane mAnmPanes[10];  // offset 0x18, size 0x118
    RPSysLytTextBox* mpTextBoxes[2][2];  // offset 0x130, size 0x10
    RPSysMessage* mpMessage;             // offset 0x140, size 0x4

    void init(RPSysLytResAccessor* acc, RPSysMessage* msg);
    void reset();
    void update(SceneContext* pContext);
    void draw();
    bool isFinished() const;
};

//! @}

#endif
