#ifndef RP_SPORTS_BOW_LYT_TEXT_H
#define RP_SPORTS_BOW_LYT_TEXT_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

struct SceneContext;
class RPSportsLytAButton;

//! @addtogroup rp_bow
//! @{

class RPBowGuidanceLayout {
public:
    // total size: 0x24
    void* vtable;                 // offset 0x0, size 0x4
    bool unk04;                   // offset 0x4, size 0x1
    u8 pad_0x5[0x3];              // offset 0x5, size 0x3
    u8 pad_0x8[0x4];              // offset 0x8, size 0x4
    RPSysLayout* mpLayout;        // offset 0xC, size 0x4
    s32 mAnimationState;          // offset 0x10, size 0x4
    RPSysLytAnmObj* mpAnm1;       // offset 0x14, size 0x4
    RPSysLytAnmObj* mpAnm2;       // offset 0x18, size 0x4
    RPSysMessage* mpMessage;      // offset 0x1C, size 0x4
    RPSysLytTextBox* mpTextBox1;  // offset 0x20, size 0x4
    nw4r::lyt::Pane* mpPane1;     // offset 0x24, size 0x4
    u8 mFlag28;                   // offset 0x28, size 0x1
    u8 pad_29[0x3];               // offset 0x29, size 0x3

    void init(RPSysLytResAccessor* acc, RPSysMessage* msg);
    void reset();
    void draw();
    bool isFinished() const;
};

class RPBowEventTextLayout {
public:
    // total size: 0x24
    void* vtable;                        // offset 0x0, size 0x4
    bool unk04;                          // offset 0x4, size 0x1
    u8 pad_0x5[0x3];                     // offset 0x5, size 0x3
    u8 pad_0x8[0x4];                     // offset 0x8, size 0x4
    RPSysLayout* mpLayout;               // offset 0xC, size 0x4
    RPSysLytTextBox* mpTextBoxes[2][2];  // offset 0x10, size 0x10
    RPSysMessage* mpMessage;             // offset 0x20, size 0x4
    RPSysLytAnmObj* mpAnm1;              // offset 0x24, size 0x4
    RPSysLytAnmObj* mpAnm2;              // offset 0x28, size 0x4
    s32 mAnimationState;                 // offset 0x2C, size 0x4
    nw4r::lyt::Pane* mpPane1;            // offset 0x30, size 0x4
    nw4r::lyt::Pane* mpPane2;            // offset 0x34, size 0x4
    RPSysLytTextBox* mpTextBox5;         // offset 0x38, size 0x4
    RPSysLytTextBox* mpTextBox6;         // offset 0x3C, size 0x4
    RPSysLytAnmObj* mpAnm3;              // offset 0x40, size 0x4
    nw4r::lyt::Pane* mpPane3;            // offset 0x44, size 0x4
    s32 mField48;                        // offset 0x48, size 0x4

    void init(RPSysLytResAccessor* acc, RPSysMessage* msg);
    void reset();
    void update(SceneContext* pContext);
    void draw();
    bool isFinished() const;
};

class RPBowTrainingStageLayout {
public:
    // total size: 0x24
    void* vtable;                 // offset 0x0, size 0x4
    bool unk04;                   // offset 0x4, size 0x1
    u8 pad_0x5[0x3];              // offset 0x5, size 0x3
    u8 pad_0x8[0x4];              // offset 0x8, size 0x4
    RPSysLayout* mpLayout;        // offset 0xC, size 0x4
    s32 mAnimationState;          // offset 0x10, size 0x4
    RPSysLytTextBox* mpTextBox1;  // offset 0x14, size 0x4
    RPSysLytTextBox* mpTextBox2;  // offset 0x18, size 0x4
    RPSysMessage* mpMessage;      // offset 0x1C, size 0x4

    void init(RPSysLytResAccessor* acc, RPSysMessage* msg);
    void reset();
    void update(SceneContext* pContext);
    void draw();
    bool isFinished() const;
};

class RPBowPowerThrowsStageLayout {
public:
    // total size: 0x24
    void* vtable;                 // offset 0x0, size 0x4
    bool unk04;                   // offset 0x4, size 0x1
    u8 pad_0x5[0x3];              // offset 0x5, size 0x3
    u8 pad_0x8[0x4];              // offset 0x8, size 0x4
    RPSysLayout* mpLayout;        // offset 0xC, size 0x4
    s32 mAnimationState;          // offset 0x10, size 0x4
    RPSysLytTextBox* mpTextBox1;  // offset 0x14, size 0x4
    RPSysLytTextBox* mpTextBox2;  // offset 0x18, size 0x4
    RPSysLytTextBox* mpTextBox3;  // offset 0x1C, size 0x4
    RPSysLytTextBox* mpTextBox4;  // offset 0x20, size 0x4
    RPSysMessage* mpMessage;      // offset 0x24, size 0x4

    void init(RPSysLytResAccessor* acc, RPSysMessage* msg);
    void reset();
    void update(SceneContext* pContext);
    void draw();
    bool isFinished() const;
};

class RPBowGameOverLayout {
public:
    // total size: 0x24
    void* vtable;                 // offset 0x0, size 0x4
    bool unk04;                   // offset 0x4, size 0x1
    u8 pad_0x5[0x3];              // offset 0x5, size 0x3
    u8 pad_0x8[0x4];              // offset 0x8, size 0x4
    RPSysLayout* mpLayout;        // offset 0xC, size 0x4
    s32 mAnimationState;          // offset 0x10, size 0x4
    RPSysLytAnmObj* mpUnkAnim;    // offset 0x14, size 0x4
    RPSysLytTextBox* mpTextBox1;  // offset 0x18, size 0x4
    RPSysLytTextBox* mpTextBox2;  // offset 0x1C, size 0x4
    RPSysMessage* mpMessage;      // offset 0x20, size 0x4

    void init(RPSysLytResAccessor* acc, RPSysMessage* msg);
    void reset();
    void update();
    void draw();
    bool isFinished() const;
};

class RPBowStrikeLayout {
public:
    // total size: 0x24
    void* vtable;                  // offset 0x0, size 0x4
    bool unk04;                    // offset 0x4, size 0x1
    u8 pad_0x5[0x3];               // offset 0x5, size 0x3
    u8 pad_0x8[0x4];               // offset 0x8, size 0x4
    RPSysLayout* mpLayout;         // offset 0xC, size 0x4
    s32 mAnimationState;           // offset 0x10, size 0x4
    RPSysLytAnmObj* mpStrikeAnim;  // offset 0x14, size 0x4
    RPSysLytTextBox* mpTextBox1;   // offset 0x18, size 0x4
    RPSysLytTextBox* mpTextBox2;   // offset 0x1C, size 0x4
    RPSysMessage* mpMessage;       // offset 0x20, size 0x4

    void init(RPSysLytResAccessor* pAccessor, RPSysMessage* msg);
    void reset();
    void update(SceneContext* pContext);
    void draw();
    bool isFinished() const;
};

class RPBowTutorialLayout {
public:
    // total size: 0x30
    void* vtable;              // offset 0x0, size 0x4
    bool unk04;                // offset 0x4, size 0x1
    u8 pad_0x5[0x3];           // offset 0x5, size 0x3
    u8 pad_0x8[0x4];           // offset 0x8, size 0x4
    RPSysLayout* mpLayout;     // offset 0xC, size 0x4
    s32 mAnimationState;       // offset 0x10, size 0x4
    RPSysLytAnmObj* mpObj1;    // offset 0x14, size 0x4
    RPSysLytAnmObj* mpObj2;    // offset 0x18, size 0x4
    RPSysLytAnmObj* mpObj3;    // offset 0x1C, size 0x4
    RPSysMessage* mpMessage;   // offset 0x20, size 0x4
    nw4r::lyt::Pane* mpPane1;  // offset 0x24, size 0x4
    RPSportsLytAButton* mpTutorialHelper; // offset 0x28, size 0x4
    nw4r::lyt::Pane* mpPane2;  // offset 0x2C, size 0x4

    void init(RPSysLytResAccessor* acc, RPSysMessage* msg);
    void reset();
    void update();
    void draw();
    bool isFinished() const;
};

//! @}

#endif
