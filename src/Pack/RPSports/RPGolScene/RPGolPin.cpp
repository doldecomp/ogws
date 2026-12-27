#include <Pack/RPSports/RPGolScene/RPGolPin.h>
#include <Pack/RPSports/RPGolScene/RPGolBall.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolUtlMtx.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <egg/gfxe/eggDrawGX.h>

using nw4r::math::VEC3;
using nw4r::math::MTX34;
using EGG::DrawGX;

extern "C" void fn_8028FA1C(RPGolPin*, bool);
extern "C" void fn_802904BC(RPGolModel*);
extern "C" void fn_802902CC(RPGolModel*);
extern "C" void fn_80290580(RPGolModel*);
extern "C" void fn_80291720(int, RPGrpModel*, int);
extern "C" void fn_80291694(int, f32);
extern "C" void fn_8029605C(VEC3*, const VEC3*);
extern "C" f32 fn_8029683C(f32, f32, f32);
extern "C" int fn_802B66C4(const VEC3&, f32, const VEC3&, f32, f32, VEC3*, f32*);

static const f32 sBlend[] = {
    0.0f, 0.133f, 0.266f, 0.4f, 0.533f, 0.666f, 0.8f, 0.933f,
    1.066f, 1.3f, 1.433f, 1.566f, 1.6f, 1.733f, 1.866f, 2.0f,
};
static const f32 sRate[] = {
    1.0f, 1.2f, 1.4f, 1.8f, 2.0f, 2.2f, 2.4f, 2.8f,
    3.0f, 3.2f, 3.4f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f,
};

RPGolPin::RPGolPin() : mImpact(0.0f) {}

inline void RPGolPin::CheckVisibility() {
    bool nearGreen = false;
    u16 offset = lbl_804BF8D0->settings->surface + static_cast<u16>(-6);
    if (offset <= 5 && ((1u << offset) & 0x31)) {
        nearGreen = true;
    }
    if (nearGreen) {
        const Vec* ball = lbl_804BF890->mpCurrentBall->GetPosition();
        nw4r::math::VEC2 delta(mpPosition[0] - ball->x, mpPosition[2] - ball->z);
        bool close = delta.x * delta.x + delta.y * delta.y < 5625.0f;
        if (close) {
            if (mVisible) {
                mVisible = false;
            }
            fn_8028FA1C(this, false);
        }
    }
}

inline void RPGolPin::ResetVisibility() {
    mVisible = true;
    CheckVisibility();
    mOpacity = mVisible ? 1.0f : 0.0f;
    fn_8028FA1C(this, true);
    mImpact = 0.0f;
}

static inline f32 ScaleByDistance(f32 distance, f32 start, f32 end) {
    distance = fn_8029683C(distance, start, end);
    end -= start;
    if (0.0f == end) {
        return 1.0f;
    }
    return 1.0f + 1.0f * (distance - start) / end;
}

void RPGolPin::Update() {
    mImpact *= 0.94f;
    f32 rate = 1.0f - 0.7f * mImpact;
    RPGrpModelAnm* anm = mpModel->GetModelAnm();
    for (u8 i = 0; i < 3; ++i) {
        anm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, i, rate);
    }

    f32 stretch = mWind * 0.5f + 0.5f;
    VEC3 x(mRotation[0]);
    VEC3 y(mRotation[1]);
    VEC3 z(mRotation[2][0] * stretch, mRotation[2][1] - 0.55f,
           mRotation[2][2] * stretch);
    mAxes[0] = x;
    mAxes[1] = y;
    mAxes[2] = z;
    mCenter.x = z.x * 3.6f + mPosition[0];
    mCenter.y = z.y * 3.6f + (mPosition[1] + 26.0f);
    mCenter.z = z.z * 3.6f + mPosition[2];

    CheckVisibility();
    if (!mVisible) {
        f32 opacity = mOpacity - 0.02f;
        mOpacity = opacity < 0.0f ? 0.0f : opacity;
    }
    fn_80290580(this);
    f32 depth = lbl_804BF860->GetActive()->ScaledDepth(
        *reinterpret_cast<const VEC3*>(mpPosition));
    f32 scale = ScaleByDistance(depth, 1000.0f, 2000.0f);
    mScale[0] = mScale[1] = mScale[2] = scale;
    mBack.mScale[0] = mBack.mScale[1] = mBack.mScale[2] = scale;
}

void RPGolPin::Reset() {
    ResetVisibility();
}

void RPGolPin::StartHole() {
    ResetVisibility();
}

void RPGolPin::Draw() {
    mpModel->GetModelAnm()->SetFrame(RPGrpModelAnm::Anm_Clr, 0,
                                     (1.0f - mOpacity) * mFadeFrames);
    fn_802904BC(this);
    fn_80291720(2, mpModel, 0);
    fn_80291694(2, 1.375f * mOpacity);
    fn_802902CC(this);
    mpModel->SetCallbackJointIndex(mFlagJoint);
    mBack.mpModel->GetModelAnm()->SetFrame(RPGrpModelAnm::Anm_Clr, 0,
                                           (1.0f - mOpacity) * mFadeFrames);
    fn_802904BC(&mBack);
    fn_802902CC(&mBack);
}

void RPGolPin::DrawPole() {
    VEC3 points[2];
    points[0] = *reinterpret_cast<const VEC3*>(mpPosition);
    points[1] = *reinterpret_cast<const VEC3*>(mpPosition);
    points[1].y += 30.0f * mScale[1];
    DrawGX::BeginDrawLine(DrawGX::COLORCHAN_COLOR, DrawGX::ZMODE_XLU);
    GXColor color = {255, 120, 10, static_cast<u8>(255.0f * mOpacity)};
    DrawGX::DrawLine(points, 2, color, 6);
}

int RPGolPin::CheckPole(const VEC3& point, f32 radius, VEC3* normal,
                        f32* depth) const {
    return fn_802B66C4(point, radius, *reinterpret_cast<const VEC3*>(mpPosition),
                       0.1f, 30.0f, normal, depth);
}

static inline void SetAxis(VEC3& axis, f32 x, f32 y, f32 z) {
    axis.x = x;
    axis.y = y;
    axis.z = z;
}

void RPGolPin::EditJointLocalMtx(RPGrpModel* model, u16, MTX34* m, VEC3*) {
    VEC3 axes[4];
    SetAxis(axes[0], m->_00, m->_10, m->_20);
    SetAxis(axes[1], m->_01, m->_11, m->_21);
    SetAxis(axes[2], m->_02, m->_12, m->_22);
    SetAxis(axes[3], m->_03, m->_13, m->_23);
    axes[0].y += -2.0f * mImpact;
    axes[2].y += -1.0f * mImpact;
    fn_8029605C(&axes[0], &axes[0]);
    fn_8029605C(&axes[2], &axes[2]);
    axes[2].y += 0.3f * mImpact;
    m->_00 = axes[0].x; m->_01 = axes[1].x; m->_02 = axes[2].x; m->_03 = axes[3].x;
    m->_10 = axes[0].y; m->_11 = axes[1].y; m->_12 = axes[2].y; m->_13 = axes[3].y;
    m->_20 = axes[0].z; m->_21 = axes[1].z; m->_22 = axes[2].z; m->_23 = axes[3].z;
    model->SetCallbackJointIndex(mNextJoint);
}

void RPGolPin::SetWind(int strength, f32 angle) {
    RPGrpModelAnm* anm = mpModel->GetModelAnm();
    f32 blend = sBlend[strength];
    f32 rate = sRate[strength];
    f32 weights[3];
    if (blend < 1.0f) {
        weights[0] = 1.0f - blend;
        weights[1] = blend;
        weights[2] = 0.0f;
    } else {
        weights[0] = 0.0f;
        weights[1] = 2.0f - blend;
        weights[2] = blend - 1.0f;
    }
    for (u8 i = 0; i < 3; ++i) {
        if (weights[i] <= 0.0f) {
            anm->RemoveBlendAnm(RPGrpModelAnm::Anm_Chr, i, 0);
        } else {
            anm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, i, i);
            anm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, i, weights[i], 0);
        }
        anm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, i, rate);
    }
    anm->SetUpdateRate(RPGrpModelAnm::Anm_Shp, 0, sRate[strength]);
    reinterpret_cast<RPGolUtlMtx*>(mpRotation)->SetRotationY(angle);
    mWind = strength / 15.0f;
}

bool RPGolPin::CheckFlag(const VEC3& point, VEC3* normal, f32* depth) const {
    Mtx transform;
    Mtx inverse;
    transform[0][0] = mAxes[0].x;
    transform[0][1] = mAxes[1].x;
    transform[0][2] = mAxes[2].x;
    transform[0][3] = mCenter.x;
    transform[1][0] = mAxes[0].y;
    transform[1][1] = mAxes[1].y;
    transform[1][2] = mAxes[2].y;
    transform[1][3] = mCenter.y;
    transform[2][0] = mAxes[0].z;
    transform[2][1] = mAxes[1].z;
    transform[2][2] = mAxes[2].z;
    transform[2][3] = mCenter.z;
    PSMTXInverse(transform, inverse);
    Vec local;
    PSMTXMultVec(inverse, reinterpret_cast<const Vec*>(&point), &local);
    if (local.z * local.z > 7.84f) {
        return false;
    }
    if (local.y * local.y > 7.84f) {
        return false;
    }
    if (local.x * local.x > 4.0f) {
        return false;
    }
    if (local.x > 0.0f) {
        *normal = mAxes[0];
        *depth = local.x - 1.0f;
    } else {
        normal->x = -mAxes[0].x;
        normal->y = -mAxes[0].y;
        normal->z = -mAxes[0].z;
        *depth = -local.x - 1.0f;
    }
    return true;
}

void RPGolPin::AddImpact(f32 amount) {
    f32 impact = mImpact + amount;
    mImpact = impact > 1.0f ? 1.0f : impact;
}
