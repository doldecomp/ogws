#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraBase.h>
#include <Pack/RPGraphics/RPGrpCamera.h>

using namespace nw4r::math;

struct GolfDemoContext;
extern GolfDemoContext* lbl_804BF868;
extern "C" void fn_80292678(GolfDemoContext*, RPGolCameraBase*);
extern "C" f32 fn_80297924();
extern "C" VEC3 fn_80296E30(const VEC3&, const VEC3&);
extern "C" void fn_802A37C8(VEC2*, const VEC3*);

extern const f32 lbl_804C4110 = 55.0f;

static f32 sAmount;
static f32 sFirstStep;
static f32 sSecondStep;
static f32 sOffset;
static f32 sPhase;
static f32 sLimit;
static bool sEnabled;

RPGolCameraBase::RPGolCameraBase() {
    mpRotation = mRotation;
    mpPosition = mPosition;
    mType = 0;
    mpCamera = new RPGrpCamera();
    mpCamera->SetCameraType(RPGrpCamera::ECameraType_Direct);
}

inline void RPGolCameraBase::ResetTransform() {
    mRotation[0][0] = 1.0f;
    mRotation[0][1] = 0.0f;
    mRotation[0][2] = 0.0f;
    mRotation[1][0] = 0.0f;
    mRotation[1][1] = 1.0f;
    mRotation[1][2] = 0.0f;
    mRotation[2][0] = 0.0f;
    mRotation[2][1] = 0.0f;
    mRotation[2][2] = 1.0f;
    mPosition[0] = 0.0f;
    mPosition[1] = 0.0f;
    mPosition[2] = 0.0f;
    mFov = 55.0f;
    mpCamera->ClearFlags(1 << 3);
}

void RPGolCameraBase::Init() {
    ResetTransform();
}

void RPGolCameraBase::VF_0x14() {
    ResetTransform();
    lbl_804BF870->ResetTreeOpacity();
    fn_80292678(lbl_804BF868, this);
}

void RPGolCameraBase::VF_0x18(const RPGolCameraBase& other) {
    f32 fov;
    f32 z, y, x;
    f32 r22, r21, r20;
    f32 r12, r11, r10;
    f32 r02, r01, r00;

    r00 = other.mRotation[0][0];
    r01 = other.mRotation[0][1];
    r02 = other.mRotation[0][2];
    r10 = other.mRotation[1][0];
    r11 = other.mRotation[1][1];
    r12 = other.mRotation[1][2];
    r20 = other.mRotation[2][0];
    r21 = other.mRotation[2][1];
    r22 = other.mRotation[2][2];
    x = other.mPosition[0];
    y = other.mPosition[1];
    z = other.mPosition[2];
    fov = other.mFov;
    mRotation[0][0] = r00;
    mRotation[0][1] = r01;
    mRotation[0][2] = r02;
    mRotation[1][0] = r10;
    mRotation[1][1] = r11;
    mRotation[1][2] = r12;
    mRotation[2][0] = r20;
    mRotation[2][1] = r21;
    mRotation[2][2] = r22;
    mPosition[0] = x;
    mPosition[1] = y;
    mPosition[2] = z;
    mFov = fov;
}

void RPGolCameraBase::Apply() {
    MTX34 world;
    world[0][0] = mRotation[0][0];
    world[0][1] = mRotation[1][0];
    world[0][2] = mRotation[2][0];
    world[0][3] = mPosition[0];
    world[1][0] = mRotation[0][1];
    world[1][1] = mRotation[1][1];
    world[1][2] = mRotation[2][1];
    world[1][3] = mPosition[1];
    world[2][0] = mRotation[0][2];
    world[2][1] = mRotation[1][2];
    world[2][2] = mRotation[2][2];
    world[2][3] = mPosition[2];
    if (lbl_804BF870 != NULL && lbl_804BF870->view != NULL) {
        lbl_804BF870->view->SetOffsetY(55.0f * sOffset);
    }
    mpCamera->SetDirectWorldMatrix(world);
    mpCamera->CalcMatrix();
}

f32 RPGolCameraBase::ScaledDistanceSq(const VEC3& point) const {
    f32 fov = mFov;
    VEC2 delta(mpPosition[0] - point.x, mpPosition[2] - point.z);
    f32 scale = fov * (1.0f / 55.0f);
    return scale * (scale * (delta.x * delta.x + delta.y * delta.y));
}

bool RPGolCameraBase::WithinRange(const VEC3& point, f32 range) const {
    VEC2 delta(mpPosition[0] - point.x, mpPosition[2] - point.z);
    return delta.x * delta.x + delta.y * delta.y < range * range;
}

f32 RPGolCameraBase::ScaledDepth(const VEC3& point) const {
    VEC3 delta = fn_80296E30(*reinterpret_cast<const VEC3*>(mpPosition), point);
    f32 fov = mFov;
    f32 depth = VEC3Dot(&delta, reinterpret_cast<const VEC3*>(mpRotation[2]));
    return (1.0f / 55.0f) * (depth * fov);
}

void RPGolCameraBase::GetAngles(VEC2& angles) const {
    VEC3 forward = mpCamera->GetForward();
    fn_802A37C8(&angles, &forward);
    angles.x = -angles.x;
    angles.y = -angles.y;
}

f32 RPGolCameraBase::VF_0xC(const RPGolCameraTarget&) {
    return fn_80297924();
}

void RPGolCameraBase::ResetOffset() {
    sEnabled = false;
    sAmount = 0.0f;
    sFirstStep = 0.0f;
    sSecondStep = 0.0f;
    sOffset = 0.0f;
    sPhase = 0.0f;
    sLimit = 0.0f;
}

void RPGolCameraBase::StartOffset(f32 amount, f32 first, f32 second, f32 limit) {
    if (sEnabled && 0.0f == sAmount) {
        sAmount = amount;
        sFirstStep = first;
        sSecondStep = second;
        sOffset = 0.0f;
        sPhase = 0.0f;
        sLimit = limit;
    }
}

void RPGolCameraBase::UpdateOffset() {
    if (0.0f == sAmount) {
        return;
    }
    if (sPhase < sLimit) {
        if (sPhase < NW4R_MATH_PI) {
            f32 next = sPhase + sFirstStep;
            sPhase = next > NW4R_MATH_PI ? NW4R_MATH_PI : next;
        } else {
            f32 next = sPhase + sSecondStep;
            sPhase = next > 2 * NW4R_MATH_PI ? 2 * NW4R_MATH_PI : next;
        }
        sOffset = sAmount * -(1.0f - CosRad(sPhase)) / 2.0f;
    } else {
        f32 previous = sOffset;
        f32 target = 0.25f + sAmount;
        sOffset = 0.03f * (target - previous) + previous;
    }
}

void RPGolCameraBase::EnableOffset() {
    sEnabled = true;
}

bool RPGolCameraBase::IsOffsetReturning() {
    return 0.0f != sAmount && sPhase > NW4R_MATH_PI;
}
