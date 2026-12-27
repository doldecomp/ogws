#ifndef RP_SPORTS_ALPHA_CTRL_H
#define RP_SPORTS_ALPHA_CTRL_H
#include <Pack/types_pack.h>

class RPSportsAlphaCtrl {
public:
    enum Mode {
        Mode_None,
        Mode_FadeOut,
        Mode_FadeIn,
        Mode_Blink
    };

    RPSportsAlphaCtrl();
    u8 Update();
    void SetFadeInFrames(int frames);
    void SetMode(Mode mode);

private:
    int mFadeOutFrames; // at 0x0
    int mFadeInFrames;  // at 0x4
    int mBlinkFrames;   // at 0x8
    u8 mFadeOutEnabled; // at 0xC
    u8 mFadeInEnabled;  // at 0xD
    u8 mBlinkEnabled;   // at 0xE
    Mode mMode;         // at 0x10
    int mRemaining;     // at 0x14
};

#endif
