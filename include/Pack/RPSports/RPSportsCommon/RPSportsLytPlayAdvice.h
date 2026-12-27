#ifndef RP_SPORTS_LYT_PLAY_ADVICE_H
#define RP_SPORTS_LYT_PLAY_ADVICE_H
#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlLayoutSimpleBase.h>

class RPSportsLytPlayAdvice : public RPUtlLayoutSimpleBase {
public:
    RPSportsLytPlayAdvice();
    virtual void LoadResource(EGG::Archive* archive);
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();

    void Show(int advice, bool animateOut);
    bool Confirm(u32 speakers);

private:
    friend class RPSportsPlayerNumSelectMgr;
    enum State { Hidden, Enter, ShowButton, Wait, Press, Leave, Done, StateCount };
    enum Animation { In, ButtonIn, Blink, Out, AnimationCount };
    typedef void (RPSportsLytPlayAdvice::*Callback)();
    struct StateMachine {
        StateMachine(RPSportsLytPlayAdvice* owner, int count) DECOMP_DONT_INLINE;
        void Bind(const Callback& enter, const Callback& update, int index) DECOMP_DONT_INLINE;
        void Reset(int state) DECOMP_DONT_INLINE;
        void Change(int state) DECOMP_DONT_INLINE;
        void Calc() DECOMP_DONT_INLINE;
        void RunExit() DECOMP_DONT_INLINE;
        void RunUpdate() DECOMP_DONT_INLINE;
        bool IsCurrent(int state) const DECOMP_DONT_INLINE;
        void RunEnter() DECOMP_DONT_INLINE;

        int current, previous, next, frame;
        bool pending, exiting;
        RPSportsLytPlayAdvice* owner;
        Callback *enter, *update, *exit;
        int count;
    };

    void BeginIn();
    void CalcIn();
    void BeginButtonIn();
    void CalcButtonIn();
    void BeginWait();
    void CalcWait();
    void BeginPress();
    void CalcPress();
    void BeginOut();
    void CalcOut();

    StateMachine* mpState;
    bool mAnimateOut;
    RPSysLayout* mpLayout;
    RPSysLytAnmObj* mpAnm[AnimationCount];
    u32 mSpeakers;
};

#endif
