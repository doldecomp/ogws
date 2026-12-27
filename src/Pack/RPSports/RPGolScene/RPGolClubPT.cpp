#include <Pack/RPSports/RPGolScene/RPGolClubPT.h>
#include <Pack/RPSports/RPGolScene/RPGolMathTrig.h>

using namespace nw4r::math;
using namespace RPGolMathTrig;

extern "C" void fn_802AA6B0(f32*);
extern "C" f32 fn_8029683C(f32, f32, f32);
extern const f32 lbl_804C4640;
extern const f32 lbl_804C4390;

f32 RPGolClubPT::sScale[17];

RPGolClubPT::RPGolClubPT() : RPGolClub(3) {
    sScale[0] = 1.0f;
    sScale[1] = 1.0f;
    sScale[2] = 1.0f;
    sScale[3] = 1.0f;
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

void RPGolClubPT::VF_0xC(const VEC2* direction, f32 power, int,
                          VEC3* velocity, f32* spin) {
    f32 value = ApplyCurve(0.63f, power);
    CalcShot(direction, velocity, spin, value, 0.004f, 0.41f, 0.0f, 0.0f);
}

void RPGolClubPT::VF_0x10(f32* result, f32) {
    *result = 0.0f;
}

int RPGolClubPT::VF_0x28() { return 20; }
int RPGolClubPT::VF_0x2C() { return 20; }
f32 RPGolClubPT::VF_0x30() { return 5.5f; }
f32 RPGolClubPT::VF_0x34() { return 0.0f; }

f32 RPGolClubPT::VF_0x14(f32, f32) { return 0.0f; }

f32 RPGolClubPT::VF_0x18(f32 power, u16 surface) {
    f32 lo = lbl_804C4640;
    f32 scale = sScale[surface];
    power *= scale;
    f32 split = ApplyCurve(0.42f, (0.15f - lo) / (1.0f - lo));
    f32 start = lbl_804C4640;
    f32 boundary = (1.0f - start) * split + start;
    f32 value;
    if (power > 0.15f) {
        value = ApplyCurve(0.42f, (power - lbl_804C4640) / (1.0f - lbl_804C4640));
        f32 base = lbl_804C4640;
        value = (1.0f - base) * value + base;
    } else {
        value = ApplyCurve(lbl_804C4390, (power - lbl_804C4640) / (0.15f - lbl_804C4640));
        f32 base = lbl_804C4640;
        split = boundary - base;
        value = split * value + base;
    }
    if (surface == 2) {
        return fn_8029683C(value, lbl_804C4640, 1.0f);
    }
    if (surface == 3) {
        return fn_8029683C(value, lbl_804C4640, 1.0f);
    }
    value = value < lbl_804C4640 ? lbl_804C4640 : value;
    return value;
}

f32 RPGolClubPT::VF_0x1C(f32 power, u16 surface) {
    f32 minimum = lbl_804C4640;
    f32 mapped = ApplyCurve(0.42f, (0.15f - minimum) / (1.0f - minimum));
    f32 base = lbl_804C4640;
    f32 split = (1.0f - base) * mapped + base;
    f32 value;
    if (power > split) {
        f32 minimum = lbl_804C4640;
        f32 mapped = InvertCurve(0.42f, (power - minimum) / (1.0f - minimum));
        f32 base = lbl_804C4640;
        value = (1.0f - base) * mapped + base;
    } else {
        f32 minimum = lbl_804C4640;
        f32 mapped = InvertCurve(lbl_804C4390, (power - minimum) / (split - minimum));
        f32 base = lbl_804C4640;
        value = (0.15f - base) * mapped + base;
    }
    return value / sScale[surface];
}

f32 RPGolClubPT::VF_0x38() { return 0.15f; }

f32 RPGolClubPT::VF_0x20(f32 power, u16 surface) {
    return 2.0f * VF_0x18(power, surface);
}

f32 RPGolClubPT::VF_0x24(f32 power, u16 surface) {
    return 1.5f * VF_0x18(power, surface);
}

f32 RPGolClubPT::VF_0x3C() {
    u16 surface = lbl_804BF8D0->settings->surface;
    if (surface == 2) {
        return 0.01f;
    }
    if (surface == 3) {
        return 0.01f;
    }
    return 1.0f;
}
