#ifndef RP_SPORTS_LYT_PLAYER_INTRO_H
#define RP_SPORTS_LYT_PLAYER_INTRO_H
#include <Pack/RPKernel.h>

class RPSportsLytPlayerIntro;
extern "C" void fn_801FBEB4(RPSportsLytPlayerIntro*);
extern "C" bool fn_801FBE84(RPSportsLytPlayerIntro*);

class RPSportsLytPlayerIntro {
public:
    RPSportsLytPlayerIntro();
    void LoadResource(EGG::Archive* archive, RPSysMessage* message);
    void Reset();
    void Calculate();
    void Draw();
    bool IsClosing() const;
    friend void fn_801FBEB4(RPSportsLytPlayerIntro*);
    friend bool fn_801FBE84(RPSportsLytPlayerIntro*);

private:
    enum State { Idle, Start, Entering, Waiting, Closing, Finished };
    void SetBestScore() DECOMP_DONT_INLINE;
    void UpdateLEDs() DECOMP_DONT_INLINE;
    void SetMedal() DECOMP_DONT_INLINE;

    RPSysMessage* mpMessage;
    RPSysLayout* mpLayout;
    RPSysLytAnmObj* mpIn;
    RPSysLytAnmObj* mpOut;
    RPSysLytAnmObj* mpUnk10;
    RPSysLytAnmObj* mpOn;
    RPSysLytAnmObj* mpOff;
    nw4r::lyt::Pane* mpPanes[11];
    u8 unk48[8];
    RPSysEffect* mpEffects[3];
    int mState;
    f32 mFrame;
    bool mVisible;
    bool mNotified;
};

#endif
