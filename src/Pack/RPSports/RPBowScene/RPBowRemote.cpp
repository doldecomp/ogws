#include <Pack/RPSports/RPBowScene/RPBowRemote.h>

extern void* lbl_804BF740;
extern "C" int fn_801F93C4(void*, int);
extern "C" void* fn_801F9390(void*, int);
extern "C" bool fn_801F841C(void*);
extern "C" f32 fn_801F8360(void*, int);

static inline EGG::CoreController* Get(int channel) {
    return EGG::CoreControllerMgr::instance()->getNthController(channel);
}

RPBowRemote::RPBowRemote() {
    mPlayer = 0;
    mChannel = 0;
}

void RPBowRemote::Init(int player) {
    mPlayer = player;
    mEnabled = true;
    mBReady = false;
    if (lbl_804BF740 != NULL) {
        mChannel = fn_801F93C4(lbl_804BF740, player);
    } else {
        mChannel = player;
    }
}

void RPBowRemote::ReadDirections() {
    for (int i = 0; i < 4; ++i) {
        int channel = fn_801F93C4(lbl_804BF740, i);
        mDirections[i] = i;
        if (Get(channel)->down(WPAD_BUTTON_UP)) {
            mDirections[i] = 0;
        }
        if (Get(channel)->down(WPAD_BUTTON_LEFT)) {
            mDirections[i] = 1;
        }
        if (Get(channel)->down(WPAD_BUTTON_DOWN)) {
            mDirections[i] = 2;
        }
        if (Get(channel)->down(WPAD_BUTTON_RIGHT)) {
            mDirections[i] = 3;
        }
        if (fn_801F841C(fn_801F9390(lbl_804BF740, i))) {
            mDirections[i] += 4;
        }
    }
}

void RPBowRemote::RefreshChannel() {
    if (lbl_804BF740 != NULL) {
        mChannel = fn_801F93C4(lbl_804BF740, mPlayer);
    } else {
        mChannel = mPlayer;
    }
}

u32 RPBowRemote::ChannelMask() const {
    if (mChannel == 0) {
        return 1;
    }
    if (mChannel == 1) {
        return 2;
    }
    if (mChannel == 2) {
        return 4;
    }
    return mChannel == 3 ? 8 : 0;
}

bool RPBowRemote::PressedA() const {
    if (!mEnabled) {
        return false;
    }
    return Get(mChannel)->downTrigger(WPAD_BUTTON_A);
}

bool RPBowRemote::ActivePressedA() const {
    return RPSysCoreController::getActiveController()->downTrigger(WPAD_BUTTON_A);
}

f32 RPBowRemote::GetSkillLevel() {
    return fn_801F8360(fn_801F9390(lbl_804BF740, mPlayer), 0);
}

bool RPBowRemote::Confirm() const {
    if (!mEnabled) {
        return false;
    }
    return Get(mChannel)->downTrigger(WPAD_BUTTON_A);
}

void RPBowRemote::WaitForBRelease() {
    mBReady = false;
}

bool RPBowRemote::HeldB() {
    if (!mEnabled) {
        return false;
    }
    if (!mBReady) {
        if (!Get(mChannel)->down(WPAD_BUTTON_B)) {
            mBReady = true;
        }
        return false;
    }
    return Get(mChannel)->down(WPAD_BUTTON_B);
}

bool RPBowRemote::PressedB() const {
    if (!mEnabled) {
        return false;
    }
    return Get(mChannel)->downTrigger(WPAD_BUTTON_B);
}

bool RPBowRemote::PressedOneOrTwo() const {
    if (!mEnabled) {
        return false;
    }
    return Get(mChannel)->downTrigger(WPAD_BUTTON_1) ||
           Get(mChannel)->downTrigger(WPAD_BUTTON_2);
}

bool RPBowRemote::HeldUp() const {
    if (!mEnabled) {
        return false;
    }
    return Get(mChannel)->down(WPAD_BUTTON_UP);
}

bool RPBowRemote::PressedUp() const {
    if (!mEnabled) {
        return false;
    }
    return Get(mChannel)->downTrigger(WPAD_BUTTON_UP);
}

bool RPBowRemote::HeldDown() const {
    if (!mEnabled) {
        return false;
    }
    return Get(mChannel)->down(WPAD_BUTTON_DOWN);
}

bool RPBowRemote::HeldLeft() const {
    if (!mEnabled) {
        return false;
    }
    return Get(mChannel)->down(WPAD_BUTTON_LEFT);
}

bool RPBowRemote::HeldRight() const {
    if (!mEnabled) {
        return false;
    }
    return Get(mChannel)->down(WPAD_BUTTON_RIGHT);
}

void RPBowRemote::SetAccParam(f32 radius, f32 sensitivity) {
    Get(mChannel)->setAccParam(radius, sensitivity);
}

int RPBowRemote::ReadLength() const {
    return Get(mChannel)->getReadLength();
}

EGG::Vector3f RPBowRemote::Acceleration(int sample) const {
    return EGG::Vector3f(Get(mChannel)->getCoreStatus(sample)->acc.x,
                         Get(mChannel)->getCoreStatus(sample)->acc.y,
                         Get(mChannel)->getCoreStatus(sample)->acc.z);
}

void RPBowRemote::Rumble(f32 power, int frames) {
    Get(mChannel)->startPowerFrameRumble(power, frames, false);
}
