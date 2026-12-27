#include <Pack/RPSports/RPGolScene/RPGolMathTrig.h>

#include <nw4r/math.h>

using namespace nw4r::math;

namespace RPGolMathTrig {
static const f32 LOG2_E = 1.44269504f;

// The exponent is chosen so that an input of 0.5 maps to midpoint.
f32 ApplyCurve(f32 midpoint, f32 value) {
    f32 magnitude = value > 0.0f ? value : -value;
    if (magnitude < 0.001f) {
        return 0.0f;
    }
    if (midpoint <= 0.0f) {
        return 0.0f;
    }

    f32 logMagnitude = FLog(magnitude);
    f32 logScale = FLog(1.0f / midpoint);
    f32 result = FExp(LOG2_E * (logScale * logMagnitude));
    return value < 0.0f ? -result : result;
}

f32 InvertCurve(f32 midpoint, f32 value) {
    f32 magnitude = value > 0.0f ? value : -value;
    if (magnitude < 0.001f) {
        return 0.0f;
    }
    if (midpoint <= 0.0f) {
        return 1.0f;
    }
    if (midpoint >= 1.0f) {
        return 0.0f;
    }

    f32 exponent = LOG2_E * FLog(1.0f / midpoint);
    f32 result = FExp(FLog(magnitude) / exponent);
    return value < 0.0f ? -result : result;
}

f32 AcosRad(f32 x) {
    return Atan2Rad(FSqrt(1.0f - x * x), x);
}
}
