#include <Pack/RPSports/RPBoxScene/RPBoxCtrlCpu.h>
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>
#include <Pack/RPSports/RPBoxScene/RPBoxCameraBase.h>
#include <Pack/RPSports/RPBoxScene/RPBoxPosture.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <cmath>

using namespace nw4r::math;

extern "C" {
extern const s8 lbl_804C4E08[];
extern u32 lbl_803C1900[];
extern const BoxCpuProfile lbl_80391F98[];
extern const BoxCpuParameters lbl_8039200C[];
void fn_802FFB2C(BoxCpuOpponent*);
BoxCpuOpponent* fn_802FFC18(BoxCpuOpponent*);
}

static RPBoxCurve sSmooth(0.0f, 0.0f);

RPBoxCtrlCpu::~RPBoxCtrlCpu() {}
BoxCpuMovement::~BoxCpuMovement() {}
BoxCpuAttack::~BoxCpuAttack() {}

inline BoxCpuData::BoxCpuData(BoxCpuInput* owner) : input(owner), opponent(NULL) {
    hands[0] = NULL;
    table = lbl_803C1900;
    next = 255;
    phase = last = previous = 255;
    frame = oldFrame = 0.0f;
    count = 0;
    delay = 0.0f;
}

RPBoxCtrlCpu::RPBoxCtrlCpu(BoxCpuInput* owner) : BoxCpuData(owner) {
    if (owner->player->player == 2) {
        BoxCpuOpponent* p = new BoxCpuOpponent;
        if (p)
            p = fn_802FFC18(p);
        opponent = p;
    }
    hands[0] = owner->hand[0];
    hands[1] = owner->hand[1];
}

void RPBoxCtrlCpu::Reset() {
    move.Clear();
    attack.Clear();
    if (opponent)
        fn_802FFB2C(opponent);
    rank = 0;
    strength = 0.0f;
    ResetInput();
}

void RPBoxCtrlCpu::ResetInput() {
    active = false;
    unkA4 = 0.0f;
    unk9C = 0.0f;
    unkA0 = 0.0f;
    ready = false;
    positions[2] = targets[0] = targets[1] = targets[2] =
        controls[0] = controls[1] = controls[2] = RPUtlDohMath::VEC2_ZERO;
    positions[0] = RPUtlDohMath::VEC2_ZERO;
    positions[1] = RPUtlDohMath::VEC2_ZERO;
    for (int i = 0; i < 2; ++i) {
        velocity[i] = RPUtlDohMath::VEC2_ZERO;
        offset[i] = RPUtlDohMath::VEC2_ZERO;
        motion[i] = RPUtlDohMath::VEC2_ZERO;
        direction[i] = RPUtlDohMath::VEC2_ZERO;
        limit[i] = RPUtlDohMath::VEC2_ZERO;
    }
    u32 left = (input->player->mask >> 6) & 1;
    int side = (left ^ 1) != 0;
    rate = 0.005f;
    timer = 0.0f;
    progress = 0.0f;
    hand = otherHand = side;
    weight = 0.0f;
    UpdateProfile();
}

void RPBoxCtrlCpu::SetMode3() { opponent->mode = 3; }
void RPBoxCtrlCpu::SetMode0() { opponent->mode = 0; }

static inline f32 Fraction(f32 value, f32 start, f32 end) {
    if (value <= start)
        return 0.0f;
    if (value >= end)
        return 1.0f;
    return (value - start) / (end - start);
}

void RPBoxCtrlCpu::UpdateProfile() {
    parameters = lbl_8039200C[rank];
    f32 x, mid, low;
    low = 0.1f;
    x = strength;
    mid = 1.0f / 3.0f;
    f32 high = 2.0f / 3.0f;
    if (x < low)
        profile.Interpolate(lbl_80391F98[0], lbl_80391F98[1], Fraction(x, 0.0f, low));
    else if (x < mid)
        profile.Interpolate(lbl_80391F98[1], lbl_80391F98[2], Fraction(x, low, mid));
    else if (x < high)
        profile.Interpolate(lbl_80391F98[2], lbl_80391F98[3], Fraction(x, mid, high));
    else if (x < 1.0f)
        profile.Interpolate(lbl_80391F98[3], lbl_80391F98[4], Fraction(x, high, 1.0f));
    else
        profile.Interpolate(lbl_80391F98[5], lbl_80391F98[5], 0.0f);
}

static inline f32 Sign(f32 x) { return x > 0.0f ? 1.0f : -1.0f; }

void RPBoxCtrlCpu::MoveHorizontal(int speed, f32 target, int mode) {
    if (__fabsf((f32)speed) > 255.0f)
        speed = 255.0f * Sign(speed);
    f32 current = input->player->posture->mOffset.x;
    if (speed >= 0) {
        f32 x = __fabsf(target);
        f32 low = 0.2f * (1.0f - x) + 1.2f * x;
        f32 ratio = low * (1.0f - speed / 255.0f) + 1.2f * (speed / 255.0f);
        if (ratio > 1.0f) ratio = 1.0f;
        f32 delta = ratio * (target - current);
        if (delta < -1.0f) delta = -1.0f;
        else if (delta > 1.0f) delta = 1.0f;
        positions[2].x = delta;
        positions[1].x = current + delta;
    } else {
        f32 x = __fabsf((f32)speed) / 255.0f;
        f32 step = 0.3f * (1.0f - x) + 0.5f * x;
        f32 diff = targets[1].x - target;
        if (__fabsf(diff) < 2.0f * step) {
            f32 next = target + step * Sign(diff);
            while (next > 1.0f) next -= 2.0f;
            while (next < -1.0f) next += 2.0f;
            targets[1].x = next;
        }
        MoveHorizontal(-speed, targets[1].x, mode);
    }
}

void RPBoxCtrlCpu::MoveVertical(int speed, f32 target, int mode) {
    if (__fabsf((f32)speed) > 255.0f)
        speed = 255.0f * Sign(speed);
    f32 current = 2.0f * -input->player->posture->mOffset.z;
    if (speed >= 0) {
        f32 ratio = 0.2f * (1.0f - speed / 255.0f) + 1.2f * (speed / 255.0f);
        if (ratio > 1.0f) ratio = 1.0f;
        f32 delta = ratio * (target - current);
        if (delta < -1.0f) delta = -1.0f;
        else if (delta > 1.0f) delta = 1.0f;
        positions[2].y = delta;
        f32 y = current - delta;
        if (y < -0.6f) y = -0.6f;
        positions[1].y = y;
        positions[2].y = ratio;
    } else {
        f32 x = __fabsf((f32)speed) / 255.0f;
        f32 step = 0.3f * (1.0f - x) + 0.5f * x;
        if (__fabsf(targets[1].y - target) < 2.0f * step)
            targets[1].y = step * -Sign(target);
        MoveVertical(-speed, targets[1].y, mode);
    }
}

void RPBoxCtrlCpu::Randomize(f32, f32) {
    for (int i = 0; i < 2; ++i) {
        motion[i].x = 0.0f;
        motion[i].y = 0.0f;
        direction[i].x = Sign(RPUtlRandom::getF32() - 0.5f);
        direction[i].y = Sign(RPUtlRandom::getF32() - 0.5f);
    }
}

struct CpuAmplitude { f32 x, y; };
static const CpuAmplitude sBoth = {0.2f, 0.8f};
static const CpuAmplitude sRaise = {0.1f, 0.8f};
static const CpuAmplitude sCircle = {0.6f, 0.5f};

static inline f32 RaiseAmount(f32 t) {
    return SinFIdx(40.7436638f * (3.1415927f *
        SinFIdx(40.7436638f * (0.5f * (3.1415927f * t)))));
}

void RPBoxCtrlCpu::RaiseBoth(f32, f32 t) {
    f32 value = RaiseAmount(t);
    for (int i = 0; i < 2; ++i) {
        motion[i].x = lbl_804C4E08[i] * (value * sBoth.x);
        motion[i].y = value * sBoth.y;
        direction[i].x = 1.0f;
        direction[i].y = 1.0f;
    }
}

void RPBoxCtrlCpu::Circle(f32, f32 t) {
    f32 value = CosFIdx(40.7436638f * (2.0f * (3.1415927f * t)));
    motion[otherHand].x = lbl_804C4E08[otherHand] * (sCircle.x * value);
    motion[otherHand].y = sCircle.y * SinFIdx(40.7436638f * (2.0f * (3.1415927f * t)));
}

void RPBoxCtrlCpu::RaiseHand(f32, f32 t) {
    f32 value = RaiseAmount(t);
    motion[otherHand].x = lbl_804C4E08[otherHand] * (value * sRaise.x);
    motion[otherHand].y = value * sRaise.y;
    direction[otherHand].y = 1.0f;
}

void BoxCpuProfile::Interpolate(const BoxCpuProfile& a, const BoxCpuProfile& b, f32 t) {
    for (int i = 0; i < 5; ++i)
        values[i] = a.values[i] * (1.0f - t) + b.values[i] * t;
    for (int i = 5; i < 10; ++i)
        values[i] = a.values[i] * (1.0f - t) + b.values[i] * t;
    for (int i = 10; i < 16; ++i)
        values[i] = a.values[i] * (1.0f - t) + b.values[i] * t;
    for (int i = 16; i < 19; ++i)
        values[i] = a.values[i] * (1.0f - t) + b.values[i] * t;
}
