#include <Pack/RPSports/RPGolScene/RPGolBall.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPSports/RPGolScene/RPGolClubManager.h>
#include <Pack/RPSports/RPGolScene/RPGolUtlMtx2.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <egg/gfxe/eggDrawGX.h>

using namespace nw4r::math;

extern "C" {
void fn_802AA6B0(f32*);
void fn_80291044(RPGolFieldManager*, int, const VEC3*, f32*);
void fn_8029A204(RPGolBall*, const VEC3*, f32, f32, RPGolShotData*);
void fn_80299C70(RPGolBall*, int, bool);
void fn_8029A5EC(RPGolBall*, RPGolBall*, bool);
void fn_8029A0E0(RPGolBall*, const VEC3*, f32, f32);
}

RPGolBall* lbl_804BF878;
f32 lbl_804A8AC0[17];
f32 lbl_804A8B04[17];

RPGolBall::~RPGolBall() {}

void RPGolBall::InitSurfaceTables() {
    lbl_804A8AC0[0] = 0.3f;
    lbl_804A8AC0[1] = 0.4f;
    lbl_804A8AC0[2] = 0.5f;
    lbl_804A8AC0[3] = 1.0f;
    lbl_804A8AC0[4] = 0.7f;
    lbl_804A8AC0[5] = 1.0f;
    lbl_804A8AC0[6] = 0.15f;
    lbl_804A8AC0[7] = 1.0f;
    lbl_804A8AC0[8] = 1.0f;
    lbl_804A8AC0[9] = 0.3f;
    lbl_804A8AC0[10] = 0.001f;
    lbl_804A8AC0[11] = 0.3f;
    lbl_804A8AC0[12] = 0.3f;
    lbl_804A8AC0[13] = 1.0f;
    lbl_804A8AC0[14] = 0.1f;
    lbl_804A8AC0[15] = 0.4f;
    lbl_804A8AC0[16] = 1.0f;
    fn_802AA6B0(lbl_804A8AC0);
    lbl_804A8B04[0] = 0.5f;
    lbl_804A8B04[1] = 0.5f;
    lbl_804A8B04[2] = 0.4f;
    lbl_804A8B04[3] = 0.001f;
    lbl_804A8B04[4] = 0.3f;
    lbl_804A8B04[5] = 0.001f;
    lbl_804A8B04[6] = 0.5f;
    lbl_804A8B04[7] = 0.001f;
    lbl_804A8B04[8] = 0.001f;
    lbl_804A8B04[9] = 0.5f;
    lbl_804A8B04[10] = 0.13f;
    lbl_804A8B04[11] = 0.5f;
    lbl_804A8B04[12] = 0.5f;
    lbl_804A8B04[13] = 0.001f;
    lbl_804A8B04[14] = 0.5f;
    lbl_804A8B04[15] = 0.5f;
    lbl_804A8B04[16] = 0.001f;
    fn_802AA6B0(lbl_804A8B04);
}

void RPGolBall::Launch(const VEC3& velocity, f32 spin, f32 sideSpin) {
    fn_8029A0E0(this, &velocity, spin, sideSpin);
    mUnk138 = 0;
}

void RPGolBall::BeginSimulation() {
    fn_8029A5EC(lbl_804BF878, this, false);
    mUnk129 = true;
    fn_80299C70(this, -1, false);
}

void RPGolBall::UpdateSimulation() {
    bool active = false;
    if (mUnk138 == 0 && mUnk114 >= 0)
        active = true;
    if (!active)
        fn_80299C70(this, mFrame + 60, false);
}

void RPGolBall::DrawMarker() {
    MTX34 mtx;
    RPGolUtlMtx2::SetBallMatrix(*reinterpret_cast<const VEC3*>(mpPosition), mtx, 500.0f, 1.0f);
    EGG::DrawGX::BeginDrawCornY();
    GXSetZMode(GX_TRUE, GX_GEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXSetCullMode(GX_CULL_FRONT);
    const GXColor color = EGG::DrawGX::WHITE;
    EGG::DrawGX::DrawCornY(EGG::DrawGX::CIRCLE_32, mtx, color);
    GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXSetCullMode(GX_CULL_BACK);
    EGG::DrawGX::DrawCornY(EGG::DrawGX::CIRCLE_32, mtx, color);
}

f32 RPGolBall::GetRadius() {
    return 0.5f;
}

f32 RPGolBall::GetCameraRange() {
    return 200.0f;
}

bool RPGolBall::IsAirborne() const {
    bool airborne = false;
    if ((mFrames < 8 || mState == 0) && mLieOverride != 1)
        airborne = true;
    return airborne;
}

void RPGolBall::Hit(f32 power, RPGolShotData* shot) {
    f32 spin;
    VEC3 velocity;

    lbl_804BF900->Current()->VF_0xC(&lbl_804BF8D0->settings->aim, power,
                                   lbl_804BF8D0->settings->surface, &velocity, &spin);
    fn_8029A204(this, &velocity, spin, 0.0f, shot);
}

void RPGolBall::Stop() {
    RPGolBall* current = lbl_804BF890->mpCurrentBall;
    if (!current->mUnk5D && current->mUnk138 != 0)
        return;
    mMoving = false;
    mVelocity.z = mVelocity.y = mVelocity.x = 0.0f;
    mRotationAxis.z = mRotationAxis.y = mRotationAxis.x = 0.0f;
    if (!mSpecial)
        mpTrail->fade();
    if (mState == 14)
        mUnkB8 = true;
}

void RPGolBall::UpdateEffects() {
    if (!mSpecial) {
        Vec start = lbl_804BF8D0->settings->position;
        start.y += 0.15f;
        mpTrail->setPos(*reinterpret_cast<const VEC3*>(mpPosition));
        mpStartEffect->setPos(*reinterpret_cast<const VEC3*>(&start));
        mpTrail->update();
        mpStartEffect->update();
    }
}

void RPGolBall::UpdateTarget() {
    fn_80291044(lbl_804BF868, mTarget, &mTargetPosition, mpPosition);
}

bool RPGolBall::IsTimedOut() const {
    return mFrames > 7200;
}

bool RPGolBall::IsInCup() const {
    u16 state = mState;
    f32 height = mpPosition[1];
    if ((state == 10 || state == 11) && height < lbl_804BF868->GetCup()->y)
        return true;
    return false;
}

bool RPGolBall::WasInCup() const {
    f32 height = mLastPosition.y;
    if ((mLastState == 10 || mLastState == 11) && height < lbl_804BF868->GetCup()->y)
        return true;
    return false;
}

bool RPGolBall::IsOnGreen() const {
    bool green = false;
    if (mState == 10 || mState == 6 || mState == 11)
        green = true;
    return green;
}

bool RPGolBall::IsSurface15() const {
    return mState == 15;
}

f32 RPGolBall::GetHorizontalDistance() const {
    const Vec* position = GetPosition();
    const Vec* cup = lbl_804BF868->GetCup();
    VEC2 delta(position->x - cup->x, position->z - cup->z);
    return VEC2Len(&delta);
}

void RPGolBall::KillStartEffect() {
    mpStartEffect->forceKill();
}

extern VEC3 lbl_804A89CC;

struct RPGolBallSample {
    RPGolBallSample() DECOMP_DONT_INLINE;
    ~RPGolBallSample();
    u16 state;
    VEC3 position;
};

RPGolBallSample::RPGolBallSample() : state(0), position(lbl_804A89CC) {}
RPGolBallSample::~RPGolBallSample() {}

template <class T> struct RPGolBallBuffer {
    RPGolBallBuffer(int count) DECOMP_DONT_INLINE;
    T* data;
    int capacity;
    int size;
};

template <class T>
RPGolBallBuffer<T>::RPGolBallBuffer(int count) {
    if (count > 0)
        data = new T[count];
    capacity = count;
    size = 0;
}

template struct RPGolBallBuffer<RPGolBallSample>;

RPGolBall* lbl_804BF87C;
RPGolBallBuffer<RPGolUtlVec>* lbl_804BF880;
RPGolBallBuffer<u8>* lbl_804BF884;
RPGolBallBuffer<u16>* lbl_804BF888;

void RPGolBall::CreateSimulation() {
    lbl_804BF878 = new RPGolBall();
    lbl_804BF87C = new RPGolBall();
    lbl_804BF880 = new RPGolBallBuffer<RPGolUtlVec>(3);
    lbl_804BF884 = new RPGolBallBuffer<u8>(3);
    lbl_804BF888 = new RPGolBallBuffer<u16>(3);
}
