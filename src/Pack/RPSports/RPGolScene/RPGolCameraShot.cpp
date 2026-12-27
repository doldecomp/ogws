#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraShot.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolMath.h>
#include <Pack/RPSports/RPGolScene/RPGolUtlMtx.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/archive/rp_Gol_sound.h>

using nw4r::math::VEC2;
using nw4r::math::VEC3;

struct GolfDemoContext;
class RPGolKCol;
extern GolfDemoContext* lbl_804BF868;
extern RPGolKCol* lbl_804BF908;
extern const f32 lbl_804C4110;

extern "C" void fn_80292678(GolfDemoContext*, RPGolCameraBase*);
extern "C" void fn_80290CFC(GolfDemoContext*);
extern "C" const Vec* fn_80292294(GolfDemoContext*);
extern "C" VEC3 fn_80296E30(const VEC3&, const VEC3&);
extern "C" bool fn_8029D3AC();
extern "C" void fn_802A3DE4(RPGolKCol*, const VEC2*, VEC3*, void*, void*, void*);

f32 lbl_804BF8B8 = lbl_804C4110;
f32 lbl_804BF8BC = lbl_804C4110;

RPGolCameraShot::~RPGolCameraShot() {}

RPGolCameraShot::RPGolCameraShot() {
    mType = 1;
}

static inline void AimAtCup(VEC2& aim, const Vec& pos) {
    const Vec* cup = fn_80292294(lbl_804BF868);
    VEC3 delta = fn_80296E30(*reinterpret_cast<const VEC3*>(cup),
                             reinterpret_cast<const VEC3&>(pos));
    fn_802A37C8(&aim, &delta);
}

static inline bool ShouldAimAtCup() {
    bool aimAtCup = false;
    int mode = lbl_804BF8C4->mode;
    if (mode == 3 || mode == 6) {
        aimAtCup = true;
    }
    return aimAtCup;
}

void RPGolCameraShot::VF_0x14() {
    mFlag = false;
    mWeight = 1.0f;
    mAlternate = false;
    if (ShouldAimAtCup()) {
        AimAtCup(mDirection, lbl_804BF8D0->settings->position);
    } else {
        mDirection = lbl_804BF8D0->settings->aim;
    }
    UpdateShot(true);
    lbl_804BF870->ResetTreeOpacity();
    fn_80292678(lbl_804BF868, this);
    fn_80290CFC(lbl_804BF868);
}

void RPGolCameraShot::VF_0x18(const RPGolCameraBase&) {
    VF_0x14();
}

void RPGolCameraShot::Update() {
    UpdateShot(false);
}

static inline bool IsNearGreen(const ClubSettings* player) {
    bool nearGreen = false;
    u32 offset = player->surface + static_cast<u16>(-6);
    if (static_cast<u16>(offset) <= 5 && ((1u << offset) & 0x31)) {
        nearGreen = true;
    }
    return nearGreen;
}

static inline f32 Remap(f32 value, f32 start, f32 end, f32 low, f32 high) {
    end -= start;
    if (0.0f == end) {
        return low;
    }
    return low + (high - low) * (value - start) / end;
}

static inline void AdjustAim(VEC2& direction, f32 limit) {
    ClubSettings* player = lbl_804BF8D0->settings;
    const VEC2& aim = player->aim;

    AimAtCup(direction, player->position);
    f32 angle = RPGolMath::SignedAngle(direction, aim);
    if (angle > limit) {
        RPGolMath::Rotate(aim, direction,
                          Remap(angle, limit, 3.141592654f, -limit, 0.0f));
    } else if (angle < -limit) {
        RPGolMath::Rotate(aim, direction,
                          Remap(angle, -limit, -3.141592654f, limit, 0.0f));
    }
}

static inline f32 Lerp(f32 low, f32 high, f32 t) {
    return low + t * (high - low);
}

void RPGolCameraShot::UpdateShot(bool initial) {
    ClubSettings* player = lbl_804BF8D0->settings;
    if (mAlternate) {
        UpdateAlternate();
        return;
    }
    if (mFlag) {
        f32 weight = mWeight - 0.05f;
        mWeight = weight < 0.0f ? 0.0f : weight;
    } else {
        f32 weight = 0.05f + mWeight;
        mWeight = weight > 1.0f ? 1.0f : weight;
    }

    if (IsNearGreen(player)) {
        AdjustAim(mDirection, 0.17453292f);
    } else {
        mDirection = player->aim;
    }
    VEC2 back;
    back = mDirection;
    back.x = -back.x;
    back.y = -back.y;
    f32 pitch = Lerp(0.0f, 14.0f, mWeight);
    reinterpret_cast<RPGolUtlMtx*>(mpRotation)->SetPitch(back, 0.017453292f * pitch);
    f32 height = Lerp(6.0f, 20.0f, mWeight);
    f32 distance = Lerp(20.0f, 33.0f, mWeight);
    *reinterpret_cast<VEC3*>(mpPosition) = reinterpret_cast<const VEC3&>(player->position);
    mpPosition[0] += back.x * distance;
    mpPosition[1] += height;
    mpPosition[2] += back.y * distance;
    if (!initial) {
        mFov = Lerp(lbl_804BF8B8, lbl_804BF8BC, mWeight);
    }
}

static inline void SetSamples(VEC2* samples, const VEC2& pos, const VEC2& axis,
                              f32 lo, f32 midLo, f32 midHi, f32 hi) {
    samples[0].x = pos.x;
    samples[0].y = pos.y;
    samples[1].x = pos.x + axis.x * lo;
    samples[1].y = pos.y + axis.y * lo;
    samples[2].x = pos.x + axis.x * midLo;
    samples[2].y = pos.y + axis.y * midLo;
    samples[3].x = pos.x + axis.x * midHi;
    samples[3].y = pos.y + axis.y * midHi;
    samples[4].x = pos.x + axis.x * hi;
    samples[4].y = pos.y + axis.y * hi;
}

void RPGolCameraShot::UpdateAlternate() {
    ClubSettings* player = lbl_804BF8D0->settings;
    mDirection = player->aim;
    VEC2 back;
    back = mDirection;
    back.x = -back.x;
    back.y = -back.y;
    f32 pitch, yaw, side, height, distance;
    if (fn_8029D3AC()) {
        pitch = 0.5f;
        yaw = -180.0f;
        side = 5.0f;
        height = 4.7f;
        distance = 23.0f;
    } else if (IsNearGreen(lbl_804BF8D0->settings)) {
        pitch = -10.0f;
        yaw = -170.0f;
        side = 0.5f;
        height = 3.5f;
        distance = 22.0f;
    } else {
        pitch = -8.0f;
        yaw = -180.0f;
        side = 3.5f;
        height = 4.0f;
        distance = 22.0f;
    }
    if (player->useModelA) {
        side = -side;
    }
    yaw = 0.017453292f * yaw;
    if (lbl_804BF8D0->settings->useModelA) {
        yaw = -yaw;
    }
    RPGolMath::Rotate(back, yaw, false);
    reinterpret_cast<RPGolUtlMtx*>(mpRotation)->SetPitch(back, 0.017453292f * pitch);
    *reinterpret_cast<VEC3*>(mpPosition) = reinterpret_cast<const VEC3&>(player->position);
    f32 x = mpRotation[0][0] * side + mpRotation[2][0] * distance;
    mpPosition[0] = mpPosition[0] + x;
    mpPosition[1] += height;
    f32 z = mpRotation[0][2] * side + mpRotation[2][2] * distance;
    f32* p = mpPosition;
    p[2] = p[2] + z;

    VEC2 axis;
    VEC2 pos;
    fn_802A39E0(&axis.x, mpRotation[0]);
    fn_802A39E0(&pos.x, mpPosition);
    VEC2 samples[5];
    SetSamples(samples, pos, axis, -10.0f, -5.0f, 5.0f, 10.0f);
    f32 base = mpPosition[1];
    for (int i = 0; i < 5; ++i) {
        VEC3 ground;
        fn_802A3DE4(lbl_804BF908, &samples[i], &ground, NULL, NULL, NULL);
        f32 minHeight = ground.y + height;
        if (minHeight > mpPosition[1]) {
            mpPosition[1] = minHeight;
        }
    }
    if (mpPosition[1] > base) {
        mpRotation[2][1] += (mpPosition[1] - base) / distance;
        reinterpret_cast<RPGolUtlMtx*>(mpRotation)->BuildAxes();
    }
}

// The original uses the unsigned-int sound overload. The available remote
// wrapper currently dispatches to the u32 overload.
void RPGolCameraShot::ToggleZoom() {
    if (mFlag) {
        RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
            SE_TR_CameraHiku, 1 << lbl_804BF8D0->settings->controller);
        RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
            SE_TR_CameraHiku_TVSP, 1 << lbl_804BF8D0->settings->controller);
    } else {
        RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
            SE_TR_CameraYoru, 1 << lbl_804BF8D0->settings->controller);
        RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
            SE_TR_CameraYoru_TVSP, 1 << lbl_804BF8D0->settings->controller);
    }
    mFlag = !mFlag;
}

bool RPGolCameraShot::IsAlternate() const {
    return mAlternate;
}
