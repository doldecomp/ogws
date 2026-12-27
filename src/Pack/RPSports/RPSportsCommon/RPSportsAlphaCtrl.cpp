#include <Pack/RPSports/RPSportsCommon/RPSportsAlphaCtrl.h>

RPSportsAlphaCtrl::RPSportsAlphaCtrl() {
    mMode = Mode_None;
    mRemaining = 0;
    mFadeOutEnabled = false;
    mFadeInEnabled = false;
    mBlinkEnabled = false;
}

u8 RPSportsAlphaCtrl::Update() {
    if (mMode == Mode_Blink && mBlinkEnabled == 1) {
        u8 alpha = 255;
        if (mRemaining > 0) {
            int half = mBlinkFrames / 2;
            f32 offset = mRemaining - half;
            int distance = offset > 0.0f ? offset : -offset;
            alpha = alpha * (f32(distance) / half);
            --mRemaining;
        }
        return alpha;
    }

    if (mMode == Mode_FadeOut && mFadeOutEnabled == 1) {
        u8 alpha = 255;
        if (mRemaining > 0) {
            alpha = alpha * (f32(mRemaining) / mFadeOutFrames);
            --mRemaining;
        } else {
            mMode = Mode_None;
            mRemaining = 0;
        }
        return alpha;
    }

    if (mMode == Mode_FadeIn && mFadeInEnabled == 1) {
        u8 alpha = 255;
        if (mRemaining > 0) {
            --mRemaining;
            alpha = 255.0f - alpha * (f32(mRemaining) / mFadeInFrames);
        } else {
            mMode = Mode_None;
            mRemaining = 0;
        }
        return alpha;
    }

    return 255;
}

void RPSportsAlphaCtrl::SetFadeInFrames(int frames) {
    mFadeInFrames = frames;
    mFadeInEnabled = true;
}

void RPSportsAlphaCtrl::SetMode(Mode mode) {
    if (mode == Mode_None) {
        mMode = Mode_None;
        mRemaining = 0;
    } else if (mode == Mode_FadeOut) {
        mMode = Mode_FadeOut;
        mRemaining = mFadeOutFrames;
    } else if (mode == Mode_FadeIn) {
        mMode = Mode_FadeIn;
        mRemaining = mFadeInFrames;
    } else if (mode == Mode_Blink) {
        mMode = Mode_Blink;
        mRemaining = mBlinkFrames;
    }
}
