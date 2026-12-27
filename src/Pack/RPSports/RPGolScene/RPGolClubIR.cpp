#include <Pack/RPSports/RPGolScene/RPGolClubIR.h>
#include <Pack/RPSports/RPGolScene/RPGolMathTrig.h>

using namespace nw4r::math;
using namespace RPGolMathTrig;

extern "C" void fn_802AA6B0(f32*);
extern "C" f32 fn_8029683C(f32, f32, f32);
extern const f32 lbl_804C4644;
extern const f32 lbl_804C4390;
extern const f32 lbl_804C44A8;
extern const f32 lbl_804C44AC;
extern f32 lbl_804BE880;

f32 RPGolClubIR::sScale[17];

RPGolClubIR::RPGolClubIR() : RPGolClub(1) {
    sScale[0] = 1.0f;
    sScale[1] = 1.0f;
    sScale[2] = 0.8f;
    sScale[3] = 0.6f;
    sScale[4] = 1.0f;
    sScale[5] = 1.0f;
    sScale[6] = 1.0f;
    sScale[7] = 1.0f;
    sScale[8] = 1.0f;
    sScale[9] = 1.0f;
    sScale[10] = 1.0f;
    sScale[11] = 1.0f;
    sScale[12] = 1.0f;
    sScale[13] = 1.0f;
    sScale[14] = 1.0f;
    sScale[15] = 1.0f;
    sScale[16] = 1.0f;
    fn_802AA6B0(sScale);
}

void RPGolClubIR::VF_0xC(const VEC2* direction, f32 power, int,
                          VEC3* velocity, f32* spin) {
    f32 value = ApplyCurve(0.656f, power > 1.0f ? 1.0f : power);
    CalcShot(direction, velocity, spin, value, 0.02f, 2.3f, 25.0f, 0.5f);
}

void RPGolClubIR::VF_0x10(f32* result, f32 power) {
    *result = 0.6f * power;
}

int RPGolClubIR::VF_0x28() { return 160; }
int RPGolClubIR::VF_0x2C() { return 146; }
f32 RPGolClubIR::VF_0x30() { return 8.7f; }
f32 RPGolClubIR::VF_0x34() { return 3.0f; }

static inline f32 Interpolate(f32 x, f32 a, f32 b, f32 low, f32 high) {
    f32 width = b - a;
    if (0.0f == width) {
        return low;
    }
    return low + (high - low) * (x - a) / width;
}

f32 RPGolClubIR::VF_0x14(f32 start, f32 end) {
    f32 delta = (end > lbl_804C44AC ? lbl_804C44AC : end) - start;
    if (delta <= 0.0f) {
        return 0.0f;
    }

    f32 value = 0.2f;
    if (delta < lbl_804C44A8) {
        value = Interpolate(delta, 0.0f, lbl_804C44A8, 0.2f, 1.0f);
    } else {
        value = Interpolate(delta, lbl_804C44A8, 1.0f, 1.0f, lbl_804BE880);
    }
    return value < 0.2f ? 0.2f : value;
}

f32 RPGolClubIR::VF_0x18(f32 power, u16 surface) {
    f32 x = power * sScale[surface];
    f32 split = ApplyCurve(0.55f, (0.2f - lbl_804C4644) / (1.0f - lbl_804C4644));
    f32 base = lbl_804C4644;
    split = (1.0f - base) * split + base;
    f32 value;
    if (x > 0.2f) {
        value = ApplyCurve(0.55f, (x - lbl_804C4644) / (1.0f - lbl_804C4644));
        f32 base = lbl_804C4644;
        value = (1.0f - base) * value + base;
    } else {
        value = ApplyCurve(lbl_804C4390, (x - lbl_804C4644) / (0.2f - lbl_804C4644));
        f32 base = lbl_804C4644;
        value = (split - base) * value + base;
    }
    if (surface == 2) {
        return fn_8029683C(value, lbl_804C4644, 1.0f);
    }
    if (surface == 3) {
        return fn_8029683C(value, lbl_804C4644, 0.75f);
    }
    value = value < lbl_804C4644 ? lbl_804C4644 : value;
    return value;
}

f32 RPGolClubIR::VF_0x1C(f32 power, u16 surface) {
    f32 minimum = lbl_804C4644;
    f32 mapped = ApplyCurve(0.55f, (0.2f - minimum) / (1.0f - minimum));
    f32 base = lbl_804C4644;
    f32 split = (1.0f - base) * mapped + base;
    f32 value;
    if (power > split) {
        f32 minimum = lbl_804C4644;
        f32 mapped = InvertCurve(0.55f, (power - minimum) / (1.0f - minimum));
        f32 base = lbl_804C4644;
        value = (1.0f - base) * mapped + base;
    } else {
        f32 minimum = lbl_804C4644;
        f32 mapped = InvertCurve(lbl_804C4390, (power - minimum) / (split - minimum));
        f32 base = lbl_804C4644;
        value = (0.2f - base) * mapped + base;
    }
    return value / sScale[surface];
}

f32 RPGolClubIR::VF_0x38() { return 0.041f; }

f32 RPGolClubIR::VF_0x20(f32 power, u16 surface) {
    return 2.3f * VF_0x18(power, surface);
}

f32 RPGolClubIR::VF_0x24(f32 power, u16 surface) {
    return 1.8f * VF_0x18(power, surface);
}

f32 RPGolClubIR::VF_0x3C() {
    u16 surface = lbl_804BF8D0->settings->surface;
    if (surface == 2) {
        return 0.5f;
    }
    if (surface == 3) {
        return 0.25f;
    }
    return 1.0f;
}
