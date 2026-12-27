#ifndef RP_SPORTS_LYT_BACK_BUTTON_H
#define RP_SPORTS_LYT_BACK_BUTTON_H
#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlLayoutSimpleBase.h>

class RPSportsLytBackButton : public RPUtlLayoutSimpleBase {
public:
    explicit RPSportsLytBackButton(int caption);
    virtual ~RPSportsLytBackButton();
    virtual void LoadResource(EGG::Archive* archive);
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();
    virtual void Exit();

    bool IsIdle() const;
    bool IsInside(const EGG::Vector2f& point);
    bool IsEnabled() const;
    void Show();
    void Focus(int channel);
    void Unfocus();
    void Press();

private:
    static const f32 sStartFrame;
    static const f32 sFrameStep;
    static const f32 sReverseRate;
    enum State {
        Hidden,
        Entering,
        Idle,
        Focused,
        Unfocusing,
        Pressed,
        Leaving
    };
    enum Animation { OutFrame, InFrame, ActiveBack, PushBack, AnimationCount };

    static void GetPanePosition(nw4r::math::VEC2* pos,
                                const nw4r::lyt::Pane* pane) DECOMP_DONT_INLINE;
    void BeginFocus() DECOMP_DONT_INLINE;
    void BeginUnfocus() DECOMP_DONT_INLINE;
    void BeginPress() DECOMP_DONT_INLINE;
    void Play(Animation animation, const char* name, bool reverse = false);

    int mCaption;                          // at 0x8
    State mState;                          // at 0xC
    State mNextState;                      // at 0x10
    RPSysLayout* mpLayout;                 // at 0x14
    RPSysLytAnmObj* mpAnm[AnimationCount]; // at 0x18
    int mChannel;                          // at 0x28
    RPSysMessage* mpMessage;               // at 0x2C
};

#endif
