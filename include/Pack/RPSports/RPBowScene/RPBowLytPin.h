#ifndef RP_SPORTS_BOW_LYT_PIN_H
#define RP_SPORTS_BOW_LYT_PIN_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowLytBase.h>

struct SceneContext;

//! @addtogroup rp_bow
//! @{

class RPBowLytPin : public DummyLayoutBase, public IRPSysHostIOSocket {
public:
    virtual ~RPBowLytPin();

    RPSysLayout* mpLayout;            // offset 0x10, size 0x4
    s32 mAnimationState;              // offset 0x14, size 0x4
    nw4r::lyt::Pane* mpRootPane;      // offset 0x18, size 0x4
    nw4r::lyt::Pane* mpPinPanes[10];  // offset 0x1C, size 0x28

    void init(RPSysLytResAccessor* acc);
    void reset();
    void update(SceneContext* pContext);
    void draw();
    bool isFinished() const;
};

//! @}

#endif
