#include <Pack/RPSports/RPGolScene/RPGolLayoutArg.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsScore.h>

static inline f32 Scale(f32 value, f32 factor) {
    return factor * value;
}

f32 RPGolLayoutArg::GetWindSpeed() const {
    switch (RP_GET_INSTANCE(RPSysProjectLocal)->getRegion()) {
    case RPSysProjectLocal::ERegion_NTSC_J:
        return mWindSpeed;
    case RPSysProjectLocal::ERegion_NTSC_U:
        return static_cast<int>(mWindSpeed) * 2;
    case RPSysProjectLocal::ERegion_PAL:
        return mWindSpeed;
    default:
        return 0.0f;
    }
}

f32 RPGolLayoutArg::GetDistance() const {
    if (!mUseShortDistance) {
        return Scale(mDistance, 0.1093613f);
    }
    switch (RP_GET_INSTANCE(RPSysProjectLocal)->getRegion()) {
    case RPSysProjectLocal::ERegion_NTSC_J:
        return Scale(mDistance, 0.1f);
    case RPSysProjectLocal::ERegion_NTSC_U:
        return RPSportsScore::ConvertMeters(Scale(mDistance, 0.1f));
    case RPSysProjectLocal::ERegion_PAL:
        return Scale(mDistance, 0.1f);
    default:
        return 0.0f;
    }
}

f32 RPGolLayoutArg::GetHeight() const {
    switch (RP_GET_INSTANCE(RPSysProjectLocal)->getRegion()) {
    case RPSysProjectLocal::ERegion_NTSC_J:
        return mHeight;
    case RPSysProjectLocal::ERegion_NTSC_U:
        return RPSportsScore::ConvertMeters(mHeight);
    case RPSysProjectLocal::ERegion_PAL:
        return mHeight;
    default:
        return 0.0f;
    }
}

int RPGolLayoutArg::SetDistance(f32 distance) {
    mDistance = distance;
    if (RP_GET_INSTANCE(RPSysProjectLocal)->getRegion() ==
        RPSysProjectLocal::ERegion_NTSC_U) {
        const f32 feet = RPSportsScore::ConvertMeters(Scale(mDistance, 0.1f));
        return 10.0f * (0.05f + feet);
    }
    return -9999;
}
