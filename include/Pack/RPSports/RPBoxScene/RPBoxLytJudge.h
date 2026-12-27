#ifndef RP_BOX_LYT_JUDGE_H
#define RP_BOX_LYT_JUDGE_H
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPSports/RPBoxScene/RPBoxLayoutManager.h>
class RPBoxLayout : public RP_DEBUG_STUB_1 {
public:
    virtual void Create() = 0;
    virtual void VF_0x10() = 0;
    virtual void LoadResource(const char*) = 0;
    virtual void Reset() = 0;
    virtual void Draw() = 0;
    virtual void Calculate() = 0;
    virtual void Finish() = 0;
};

class RPBoxLytJudge : public RPBoxLayout {
public:
    virtual ~RPBoxLytJudge();
    virtual void Create();
    virtual void VF_0x10();
    virtual void LoadResource(const char*);
    virtual void Reset();
    virtual void Draw();
    virtual void Calculate();
    virtual void Finish();
    inline void DisplayScore(int winner, int score);

    void Begin();
    void Show(const RPBoxLayoutArg& arg);
    void Hide();
    void SetPair(int left, int right);
    void SetWinner(int left, int right);

    RPSysLayout* layout;
    RPSysLytAnmObj** anm;
    nw4r::lyt::Pane** panes;
    RPSysLytTextBox** text;
    int unk14;
    int length;
    wchar_t buffer[64];
    RPBoxLayoutArg mArg;
    bool visible;
    u16 index;
    int timer, score1, score2, mState;
    bool flag;
};
#endif
