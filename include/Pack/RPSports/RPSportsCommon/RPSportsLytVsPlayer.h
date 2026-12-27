#ifndef RP_SPORTS_LYT_VS_PLAYER_H
#define RP_SPORTS_LYT_VS_PLAYER_H
#include <Pack/RPKernel.h>

class RPSportsLytVsPlayer {
public:
    RPSportsLytVsPlayer();
    void LoadResource(EGG::Archive* archive, RPSysMessage* message);
    void Reset();
    void Calculate();
    void Draw();
    void Start();
    bool IsFinished() const;
    void SetCpuPlayer(s32 index);

private:
    enum State { Idle, Starting, Waiting, Finished };
    void UpdateLEDs(s32 player, int base, bool enabled) DECOMP_DONT_INLINE;
    void SetNames(f32 opponentLevel) DECOMP_DONT_INLINE;
    f32 SetLevels() DECOMP_DONT_INLINE;

    RPSysMessage* mpMessage;
    RPSysLayout* mpLayout;
    RPSysLytAnmObj* mpIn;
    RPSysLytAnmObj* mpOn;
    RPSysLytAnmObj* mpOff;
    RPSysLytAnmObj* mpP2;
    RPSysLytAnmObj* mpCpu;
    nw4r::lyt::Pane* mpPanes[16]; // at 0x1C
    u8 unk5C[8];
    int mState; // at 0x64
    s32 mCpuIndex;
    f32 mFrame;
    f32 mHoldFrames;
    bool mVisible;
};

#endif
