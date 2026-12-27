#include <Pack/RPSports/RPBoxScene/RPBoxSlowManager.h>

struct SlowPreset {
    f32 speed;
    u16 enter;
    u16 hold;
    u16 exit;
};

static const SlowPreset sPresets[] = {
    {0.02f, 6, 500, 6}, {0.05f, 3, 25, 8}, {0.5f, 6, 20, 6},
    {0.05f, 6, 80, 6},  {0.1f, 0, 30, 1},  {0.1f, 6, 20, 6},
};

struct BoxState {
    u8 pad[0x1C];
    int mode;
};

struct BoxContext {
    u8 pad[0xB0];
    BoxState* state;
};

extern BoxContext* lbl_804BF958;
extern int lbl_804BDC28;
extern f32 lbl_804BDC2C;
extern f32 lbl_804BDC30;
extern f32 lbl_804BDC34;

RPBoxSlowManager::RPBoxSlowManager() {}

#pragma push
#pragma dont_inline on
void RPBoxSlowManager::SetSteps(int steps) {
    lbl_804BDC28 = steps;
    lbl_804BDC2C = 1.0f / steps;
}
#pragma pop

void RPBoxSlowManager::Init() {
    mSpeed = 1.0f;
    SetSteps(8);
    Start(1.0f, 0, 0, 0);
}

#pragma push
#pragma dont_inline on
void RPBoxSlowManager::SetSpeed(f32 speed) {
    lbl_804BDC30 = speed;
    lbl_804BDC34 = speed > 1e-22f ? 1.0f / lbl_804BDC30 : 1e22f;
}
#pragma pop

static inline f32 Blend(f32 start, f32 target, f32 ratio) {
    return start * (1.0f - ratio) + target * ratio;
}

void RPBoxSlowManager::Update() {
    if (lbl_804BF958->state->mode == 1) {
        return;
    }

    f32 ratio = 1.0f;
    switch (mPhase) {
    case Normal:
        mStartSpeed = mTargetSpeed = 1.0f;
        break;
    case Hold:
        if (mHold >= 0 && ++mFrame >= mHold) {
            mFrame = 0;
            mPhase = Exit;
        }
        break;
    case Enter:
        if (mEnter == 0 || ++mFrame >= mEnter) {
            mFrame = 0;
            mPhase = Hold;
        } else {
            ratio = static_cast<f32>(mFrame) / mEnter;
        }
        break;
    case Exit:
        if (mExit == 0 || ++mFrame >= mExit) {
            mFrame = 0;
            mPhase = Normal;
            ratio = 0.0f;
        } else {
            ratio = 1.0f - static_cast<f32>(mFrame) / mExit;
        }
        break;
    }
    mSpeed = Blend(mStartSpeed, mTargetSpeed, ratio);
    SetSpeed(mSpeed);
}

void RPBoxSlowManager::Start(int preset) {
    const f32 speed = sPresets[preset].speed;
    const u16 enter = sPresets[preset].enter;
    const u16 hold = sPresets[preset].hold;
    const u16 exit = sPresets[preset].exit;
    Start(speed, enter, hold, exit);
}

void RPBoxSlowManager::Start(f32 speed, u16 enter, u16 hold, u16 exit) {
    mPhase = Enter;
    mFrame = 0;
    mStartSpeed = mSpeed;
    mTargetSpeed = speed;
    mEnter = enter;
    mHold = hold;
    mExit = exit;
}
