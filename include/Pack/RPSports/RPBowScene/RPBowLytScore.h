#ifndef RP_SPORTS_BOW_LYT_SCORE_H
#define RP_SPORTS_BOW_LYT_SCORE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowLytBase.h>

//! @addtogroup rp_bow
//! @{

struct PlayerFrame {
    // total size: 0x40
    RPSysLayout* layout;            // offset 0x0, size 0x4
    nw4r::lyt::Pane* scoreBG;       // offset 0x4, size 0x4
    nw4r::lyt::Pane* rootPane;      // offset 0x8, size 0x4
    f32 rootX;                      // offset 0xC, size 0x4
    f32 rootY;                      // offset 0x10, size 0x4
    nw4r::lyt::TextBox* throwT[3];  // offset 0x14, size 0xC
    nw4r::lyt::TextBox* totalT;     // offset 0x20, size 0x4
    nw4r::lyt::Pane* strikeP[3];    // offset 0x24, size 0xC
    nw4r::lyt::Pane* spareP[3];     // offset 0x30, size 0xC
    u8 alpha;                       // offset 0x3C, size 0x1
    u8 pad3D[3];                    // offset 0x3D, size 0x3
};

class RPBowLytScore : public DummyLayoutBase, public IRPSysHostIOSocket {
public:
    // total size: 0xBD0
    virtual ~RPBowLytScore();

    RPSysLayout* mpLayout;               // offset 0x10, size 0x4
    PlayerFrame mFrames[4][11];          // offset 0x14, size 0xB00

    nw4r::lyt::Pane* mpFrameBGP[11];     // offset 0xB14, size 0x2C
    nw4r::lyt::TextBox* mpFrameT[11];    // offset 0xB40, size 0x2C
    nw4r::lyt::Picture* mpPlayerBGP[4];  // offset 0xB6C, size 0x10

    u32 unkB7C;                          // offset 0xB7C, size 0x4
    RPSysKokeshiIcon* mpIcons[4];        // offset 0xB80, size 0x10
    nw4r::lyt::Pane* mpPlayerIconP[4];   // offset 0xB90, size 0x10

    u32 unkBA0;                          // offset 0xBA0, size 0x4
    u32 unkBA4;                          // offset 0xBA4, size 0x4
    u32 unkBA8;                          // offset 0xBA8, size 0x4

    nw4r::math::VEC3 mScoreRoot;         // offset 0xBAC, size 0xC

    nw4r::lyt::Pane* mpScoreRootP;       // offset 0xBB8, size 0x4
    nw4r::lyt::Pane* mpRootPane;         // offset 0xBBC, size 0x4

    f32 unkBC0;                          // offset 0xBC0, size 0x4
    f32 unkBC4;                          // offset 0xBC4, size 0x4

    u32 unkBC8;                          // offset 0xBC8, size 0x4
    u32 unkBCC;                          // offset 0xBCC, size 0x4

    void init(RPSysLytResAccessor* acc, u32 unk);
    void initIcons();
    void reset();
};

//! @}

#endif
