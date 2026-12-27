#include <Pack/RPSports/RPGolScene/RPGolWind.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolMath.h>
#include <Pack/RPSports/RPGolScene/RPGolMathTrig.h>
#include <Pack/RPSports/RPGolScene/RPGolUtlMtx.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPAudio/archive/rp_Gol_sound.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>

using nw4r::math::VEC2;
using nw4r::math::VEC3;

class RPGolSoundActor : public TRPSndAudioActorBaseWithHandles<5, 5> {
public:
    RPGolSoundActor() : TRPSndAudioActorBaseWithHandles<5, 5>(1) {}
    virtual ~RPGolSoundActor();
    virtual void stopSound(u32, int);
    virtual void stopSound(unsigned int, int);
    virtual void stopSound(const char*, int);
    virtual void stopAllSound(int);
    virtual void setActorVolume(f32, int);
    virtual void update();
    virtual void VF_0x38();
    virtual void VF_0x3C();
    virtual void VF_0x40();
    virtual void VF_0x44();
    virtual void VF_0x48();
    virtual void Play(u32 id);

    void SetRemote(int channel) { remoteFlag = 1 << channel; }
    u32 remoteFlag;
};

struct GolfDemoContext;
extern GolfDemoContext* lbl_804BF868;
extern "C" void fn_80290BAC(GolfDemoContext*, int, f32);
extern "C" void fn_802904BC(RPGolModel*);
extern "C" void fn_802902CC(RPGolModel*);
extern "C" void fn_80290580(RPGolModel*);
extern "C" void fn_802908E8(RPGolModel*, RPGrpHandle, const char*, int, int,
                            int, int, int, int);
extern "C" void fn_80290588(RPGolModel*, RPGrpHandle, int, const char*, int);
extern "C" f32 fn_8029683C(f32, f32, f32);
extern "C" void fn_802B7DF8(RPGolSoundActor*, s8, int);

static const char* sPath = "G3D/glf_wind.brres";
static const char* sGround = "glf_windGround";
static const char* sArrow = "glf_windArrow";

RPGolWind::~RPGolWind() {}

RPGolWind::RPGolWind() {
    mpEffect = new RPSysEffect("Gol_wind", 0, 0);
    mDirection = 0.0f;
    mSpeed = 0.0f;
    mStrength = 0;
    mAngle = 0.0f;
    mpSound = new RPGolSoundActor();
}

void RPGolWind::SetWind(int direction, int speed) {
    f32 angle = 6.283185307f * direction / 8.0f;
    mSpeed = speed;
    mStrength = mSpeed;
    mDirection = angle;
    mAngle = mDirection;
    fn_80290BAC(lbl_804BF868, mStrength, mAngle);
}

void RPGolWind::LoadResource() {
    RPGrpHandle handle = RPGolResourceManager::createModel(
        sPath, RPGolResourceManager::EArchive_GameCommon);
    fn_802908E8(&mGround, handle, sGround, 1, 3, 1, 0, 0, 1);
    fn_802908E8(&mArrow, handle, sArrow, 1, 3, 1, 0, 0, 1);
    fn_80290588(&mArrow, handle, 3, sArrow, 1);
    fn_80290588(&mArrow, handle, 1, sArrow, 0);
}

static inline bool IsSheltered() {
    bool sheltered = false;
    u32 offset = lbl_804BF8D0->settings->surface + static_cast<u16>(-6);
    if (static_cast<u16>(offset) <= 5 && ((1u << offset) & 0x31)) {
        sheltered = true;
    }
    return sheltered;
}

static inline f32 MapRange(f32 value, f32 start, f32 end, f32 base, f32 span) {
    end -= start;
    if (end == 0.0f) {
        return base;
    }
    return base + span * (value - start) / end;
}

struct WindTransform {
    RPGolUtlMtx axes;
    VEC3 pos;
};

static inline void Offset(VEC3& pos, const f32* axis, f32 scale) {
    pos.x += axis[0] * scale;
    pos.y += axis[1] * scale;
    pos.z += axis[2] * scale;
}

static inline void SetArrowRotation(RPGolUtlMtx& rotation, f32 direction, f32 heading) {
    rotation.SetRotationY(3.141592654f + (direction - heading));
}

void RPGolWind::Update() {
    mArrow.mpModel->GetModelAnm()->SetFrame(RPGrpModelAnm::Anm_Clr, 0,
                                           mStrength * 2);
    f32 rate = MapRange(mStrength, 0.0f, 15.0f, 0.7f, 1.3f);
    if (rate < 0.7f) {
        rate = 0.7f;
    } else if (rate > 2.0f) {
        rate = 2.0f;
    }
    mArrow.mpModel->GetModelAnm()->SetUpdateRate(RPGrpModelAnm::Anm_TexSrt,
                                                0, rate);
    fn_80290580(&mArrow);
    RPGolUtlMtx rotation;
    SetArrowRotation(rotation, mAngle, lbl_804BF8D0->settings->heading);
    RPGolUtlMtx* dst = reinterpret_cast<RPGolUtlMtx*>(mArrow.mpRotation);
    dst->x = rotation.x;
    dst->y = rotation.y;
    dst->z = rotation.z;

    if (mStrength > 0 && !IsSheltered()) {
        mpEffect->create();
        RPGolCameraBase* camera = lbl_804BF860->GetActive();
        WindTransform effect;
        VEC3& pos = effect.pos;
        pos.x = camera->mPosition[0];
        pos.y = camera->mPosition[1];
        pos.z = camera->mPosition[2];
        Offset(pos, camera->mRotation[2], -200.0f);
        RPGolUtlMtx& axes = effect.axes;
        axes.SetRotationY(3.141592654f + mAngle);
        nw4r::math::MTX34 transform(axes.x.x, axes.y.x, axes.z.x, pos.x,
                                    axes.x.y, axes.y.y, axes.z.y, pos.y,
                                    axes.x.z, axes.y.z, axes.z.z, pos.z);
        mpEffect->setMtx(transform);
        f32 ratio = MapRange(mSpeed, 1.0f, 15.0f, 0.5f, 1.5f);
        mpEffect->setEmitRatio(ratio);
        mpEffect->update();
    } else {
        mpEffect->forceKill();
    }
    if (mSpeed > 0.0f) {
        VEC2 angles;
        lbl_804BF860->GetActive()->GetAngles(angles);
        f32 delta = mAngle - RPGolMath::Heading(angles);
        int sector = static_cast<int>(8.5f * delta / 6.283185307f) & 7;
        int channel = lbl_804BF8D0->settings->controller;
        mpSound->SetRemote(channel);
        fn_802B7DF8(mpSound, mStrength, sector);
    }
}

void RPGolWind::Draw() {
    if (!IsSheltered()) {
        if (mStrength) {
            fn_802904BC(&mArrow);
            fn_802902CC(&mArrow);
        }
        fn_802904BC(&mGround);
        fn_802902CC(&mGround);
    }
}

static inline f32 CurveSpeed(int value, f32 low, f32 high) {
    return low + 15.0f * RPGolMathTrig::ApplyCurve(0.6f, (value - low) / high);
}

void RPGolWind::GetVelocity(VEC3& out, f32 height) const {
    f32 speed = CurveSpeed(mStrength, 0.0f, 15.0f);
    height -= lbl_804BF8D0->settings->position.y;
    speed *= fn_8029683C(MapRange(height, 0.0f, 300.0f, 0.1f, 0.9f), 0.1f, 1.0f);
    if (IsSheltered()) {
        speed = 0.0f;
    }
    VEC2 direction;
    RPGolMath::SetHeading(direction, mAngle);
    direction.x *= speed;
    direction.y *= speed;
    f32 z = direction.y;
    out.x = direction.x;
    out.y = 0.0f;
    out.z = z;
}

u32 RPGolWind::RandomLight() {
    return RPUtlRandom::getU32(5) + 1;
}

u32 RPGolWind::RandomModerate() {
    return RPUtlRandom::getU32(5) + 6;
}

u32 RPGolWind::RandomStrong() {
    return RPUtlRandom::getU32(5) + 11;
}

void RPGolWind::PlayDisplaySound() {
    int channel = lbl_804BF8D0->settings->controller;
    mpSound->SetRemote(channel);
    mpSound->Play(SE_TR_Training_Target_WindDisp);
}
