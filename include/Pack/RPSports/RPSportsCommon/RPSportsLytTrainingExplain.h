#ifndef RP_SPORTS_LYT_TRAINING_EXPLAIN_H
#define RP_SPORTS_LYT_TRAINING_EXPLAIN_H
#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlLytFrameCursor.h>

class RPSportsLayoutButtonMgr;
class RPSportsLytMenuFrame;
class RPUtlLytButton;

class RPSportsLytTrainingExplain {
public:
    virtual void Configure();
    virtual void Load(EGG::Archive*, EGG::Archive*);
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();
    virtual void Exit();

    void SetPosition(nw4r::math::VEC2 position);
    void Show(int index);
    bool IsConfirmed() const;
    bool IsCancelled() const;
    void Hide();
    void CheckInput();

private:
    enum State { Hidden = 3, Cancelled, Active, Confirmed };
    enum Input { Idle, Ready, Closing, Opening, Accepting };

    int mState;
    int mHover;
    u8 unkC[0x18];
    nw4r::lyt::Pane* mpPreview;
    u8 unk28[0xc];
    RPSysLytAnmObj* mpPreviewAnimation;
    RPSysLytTextBox* mpText[3];
    int unk44;
    int mSelection;
    int mInput;
    int unk50;
    RPSportsLayoutButtonMgr* mpButtons;
    RPUtlLytButton* mpOk;
    int mTimer;
    u8 unk60[0x14];
    bool mPointing;
    bool mUnk75;
    u8 unk76[6];
    nw4r::lyt::Pane* mpRoot;
    nw4r::math::VEC2 mPointer;
    int unk88;
    RPSysLayout* mpLayout;

public:
    RPSportsLytMenuFrame* frame;
    u32 unk94;
    RPUtlLytFrameCursor cursor;

private:
    RPSysLytResAccessor* mpAccessor;
    RPSysMessage* mpCommon;
    RPSysMessage* mpSports;
};

#endif
