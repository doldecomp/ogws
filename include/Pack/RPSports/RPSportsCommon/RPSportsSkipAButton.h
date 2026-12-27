#ifndef RP_SPORTS_COMMON_SKIP_A_BUTTON_H
#define RP_SPORTS_COMMON_SKIP_A_BUTTON_H
#include <Pack/RPSports/RPSportsCommon/RPSportsLytAButton.h>

class RPSportsSkipAButton {
public:
    enum SoundMode { PressedRemotes, AllEnabledRemotes };

    void LoadResource(EGG::Archive* pArchive);
    void Reset();
    void Calculate();
    void Draw();
    void Start(nw4r::lyt::Pane* pParent, f32 x, f32 y, SoundMode mode);
    bool IsFinished() const;
    bool IsIdle() const;
    void DisableAllPlayers();
    void EnablePlayer(s32 player);
    void SetVisible(bool visible);

private:
    enum Status { Idle, FadeIn, Display, FadeOut };

    SoundMode mSoundMode;         // at 0x0
    RPSportsLytAButton* mpButton; // at 0x4
    Status mStatus;               // at 0x8
    bool mEnabled[4];             // at 0xC
};

#endif
