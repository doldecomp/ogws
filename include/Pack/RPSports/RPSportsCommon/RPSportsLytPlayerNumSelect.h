#ifndef RP_SPORTS_LYT_PLAYER_NUM_SELECT_H
#define RP_SPORTS_LYT_PLAYER_NUM_SELECT_H
#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlLayoutSimpleBase.h>

class RPSportsLytPlayerTag;

class RPSportsLytPlayerNumSelect : public RPUtlLayoutSimpleBase {
public:
    RPSportsLytPlayerNumSelect();
    virtual void LoadResource(EGG::Archive* archive);
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();

    void Show();
    int HitTest(const EGG::Vector2f& point);
    bool Focus(int choice);
    void ClearFocus();
    bool Press(int choice, u32 mask);
    void Hide();
    nw4r::lyt::Pane* GetPlayerModelPane(int player);
    void PlayCursor(int choice);
    bool IsCurrent(int value) const {
        return state->IsCurrent(value);
    }
    int GetSelection() const {
        return selection;
    }
    nw4r::lyt::Pane* GetChoicePane(int i) const {
        return panes[i];
    }

private:
    enum State { Hidden, Enter, Ready, Confirm, Leave, Done, StateCount };
    enum Button { Focused, Focusing, Idle, Unfocusing, Pressed, Complete };
    typedef void (RPSportsLytPlayerNumSelect::*Callback)();
    struct StateMachine {
        StateMachine(RPSportsLytPlayerNumSelect* owner, int count)
            DECOMP_DONT_INLINE;
        void Bind(const Callback& enter, const Callback& update, int index)
            DECOMP_DONT_INLINE;
        void Reset(int state) DECOMP_DONT_INLINE;
        void Change(int state) DECOMP_DONT_INLINE;
        void Calc() DECOMP_DONT_INLINE;
        void RunExit() DECOMP_DONT_INLINE;
        void RunUpdate() DECOMP_DONT_INLINE;
        void RunEnter() DECOMP_DONT_INLINE;

        bool IsCurrent(int state) const DECOMP_DONT_INLINE;
        bool IsCurrentOrNext(int state) const DECOMP_DONT_INLINE;

        int current, previous, next, frame;
        bool pending, exiting;
        RPSportsLytPlayerNumSelect* owner;
        Callback *enter, *update, *exit;
        int count;
    };

    void BeginEnter();
    void CalcEnter();
    void BeginReady();
    void CalcReady();
    void BeginConfirm();
    void CalcConfirm();
    void BeginLeave();
    void CalcLeave();
    void BeginFocused();
    void CalcFocused();
    void BeginFocusing();
    void CalcFocusing();
    void BeginIdle();
    void CalcIdle();
    void BeginUnfocusing();
    void CalcUnfocusing();
    void BeginPressed();
    void CalcPressed();
    void ClearButton(int index);
    void ClearOthers(int choice);
    StateMachine* state;
    StateMachine* buttons[2];
    int count;
    int index;
    int selection;
    RPSysLayout* layout;
    RPSysLytAnmObj* frames[2];
    RPSysLytAnmObj* animations[2][2];
    nw4r::lyt::Pane* targets[2];
    nw4r::lyt::Pane* panes[2];
    nw4r::lyt::Pane* positions[4];
    RPSportsLytPlayerTag* tags[4];
    u32 speakerMask;
};
#endif
