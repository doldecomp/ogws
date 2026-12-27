#ifndef RP_SPORTS_LYT_PLAYER_TAG_H
#define RP_SPORTS_LYT_PLAYER_TAG_H
#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlLayoutSimpleBase.h>

class RPSportsLytPlayerTag : public RPUtlLayoutSimpleBase {
public:
    RPSportsLytPlayerTag(int player);
    virtual void LoadResource(EGG::Archive* archive);
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();

    void SetVisible(bool visible);
    nw4r::lyt::Pane* GetModelPane() const { return mpModel; }
    void SetPosition(f32 x, f32 y) { mPosition.x = x; mPosition.y = y; }

private:
    enum State { Hidden, Visible, StateCount };
    typedef void (RPSportsLytPlayerTag::*Callback)();
    struct StateMachine {
        StateMachine(RPSportsLytPlayerTag* owner, int count) DECOMP_DONT_INLINE;
        void Bind(const Callback& enter, const Callback& update, int index) DECOMP_DONT_INLINE;
        void Reset(int state) DECOMP_DONT_INLINE;
        void Change(int state) DECOMP_DONT_INLINE;
        void Calc() DECOMP_DONT_INLINE;
        void RunExit() DECOMP_DONT_INLINE;
        void RunUpdate() DECOMP_DONT_INLINE;
        void RunEnter() DECOMP_DONT_INLINE;

        bool IsCurrent(int state) const DECOMP_DONT_INLINE;

        int current, previous, next, frame;
        bool pending, exiting;
        RPSportsLytPlayerTag* owner;
        Callback *enter, *update, *exit;
        int count;
    };

    void BeginVisible();
    void CalcVisible();

    StateMachine* mpState;
    EGG::Vector2f mPosition;
    int mPlayer;
    RPSysLayout* mpLayout;
    RPSysLytAnmObj* mpAnm[4];
    nw4r::lyt::Pane* mpName;
    nw4r::lyt::Pane* mpModel;
};

#endif
