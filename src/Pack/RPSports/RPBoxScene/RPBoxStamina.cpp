#include <Pack/RPSports/RPBoxScene/RPBoxStamina.h>

#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>

extern f32 lbl_804BDC30;

RPBoxStamina::RPBoxStamina() {}

void RPBoxStamina::Reset() {
    mState = Normal;
    mStamina = 1.0f;
    mStrength = 1.0f;
    mStrengthSq = 1.0f;
    mDelta = 0.0f;
    mFlags = 0;
}

static inline f32 Blend(f32 target, f32 ratio, f32 start) {
    return start * (1.0f - ratio) + target * ratio;
}

void RPBoxStamina::Update(bool enabled, bool reset) {
    const bool active = (lbl_804BF958->rules->flags & 1) != 0;
    enabled &= active;
    if (enabled) {
        const f32 step = lbl_804BDC30;
        mStamina += mDelta * step;
        if (mStamina < 0.0f) {
            mStamina = 0.0f;
        } else if (mStamina > 1.0f) {
            mStamina = 1.0f;
        }
    }
    if (reset) {
        mState = Normal;
        mStamina = 1.0f;
    }
    f32 target = 1.0f;
    switch (mState) {
    case Normal:
        if (mStamina <= 0.0f && (mFlags & 1)) {
            mState = Exhausted;
        }
        target = mStamina;
        break;
    case Exhausted:
        if (mStamina >= 1.0f) {
            mState = Normal;
        }
        target = 0.0f;
        break;
    }
    mStrength = Blend(target, 0.1f * lbl_804BDC30, mStrength);
    mDelta = 0.0f;
    mFlags = 0;
    mStrengthSq = mStrength * mStrength;
}

void RPBoxStamina::Add(int action, f32 amount) {
    f32 change;
    f32 scale;
    if (amount > 0.0f) {
        scale = amount;
        scale *= 0.1f;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
    } else {
        scale = 1.0f;
    }


    change = 0.0f;
    switch (action) {
    case 0:
        change = -0.0f;
        break;
    case 1:
        change = -0.0f;
        break;
    case 2:
        change = -0.3f;
        break;
    case 3:
        change = -0.0f;
        break;
    case 4:
        change = -0.0f;
        break;
    case 5:
        if (IsDepleted()) {
            mFlags |= 1;
            mDelta = -mStamina;
        } else {
            change = -0.4f;
        }
        break;
    case 6:
        change = -0.0f;
        break;
    case 7:
        change = 0.01f;
        break;
    case 8:
        change = 0.005f;
        break;
    }
    mDelta += change * scale;
}

bool RPBoxStamina::IsDepleted() const {
    return mStamina <= 0.01f;
}
