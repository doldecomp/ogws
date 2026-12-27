#ifndef RP_SPORTS_LYT_REPLAY_H
#define RP_SPORTS_LYT_REPLAY_H
#include <Pack/RPKernel.h>

class RPSportsLytReplay {
public:
    RPSportsLytReplay();
    void LoadResource(EGG::Archive* archive, RPSysMessage* message);
    void Reset();
    void Calc();
    void Draw();
    void Show();
    void Hide();

private:
    RPSysLayout* mpLayout;
    RPSysLytAnmObj* mpBlink;
    bool mVisible;
};

#endif
