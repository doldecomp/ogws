#include <Pack/RPSports/RPBsbScene/RPBsbFielderSequence.h>
#include <Pack/RPSports/RPBsbScene/RPBsbFielder.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTrainingBall.h>
#include <float.h>

using nw4r::math::VEC3;

extern "C" {
void fn_801C4914(RPBsbStateMachine*);
void fn_801C48F4(RPBsbStateMachine*, void*);
bool fn_801C4900(RPBsbStateMachine*, void*);
void fn_80260ED8(RPBsbFielder*, const VEC3*, int, f32);
void fn_8026256C(RPBsbFielder*, int);
VEC3 fn_801BF1CC(const VEC3*, const VEC3*);
extern VEC3 lbl_804A87DC;
extern VEC3 lbl_804A883C;
extern VEC3 lbl_804A8854;
extern f32 lbl_804BE680;
extern f32 lbl_804BE684;
extern f32 lbl_804BE688;
extern f32 lbl_804BE694;
extern f32 lbl_804BE6FC;
}

RPBsbFielderSequence::RPBsbFielderSequence() : mStage(0), mTimer(0.0f) {
    mIdle.Set(this, &RPBsbFielderSequence::BeginIdle, &RPBsbFielderSequence::UpdateIdle);
    mReady.Set(this, &RPBsbFielderSequence::BeginReady, &RPBsbFielderSequence::UpdateReady);
    mJump.Set(this, &RPBsbFielderSequence::BeginJump, &RPBsbFielderSequence::UpdateJump);
    mCatch.Set(this, &RPBsbFielderSequence::BeginCatch, &RPBsbFielderSequence::UpdateCatch);
    mThrow.Set(this, &RPBsbFielderSequence::BeginThrow, &RPBsbFielderSequence::UpdateThrow);
    mReturn.Set(this, &RPBsbFielderSequence::BeginReturn, &RPBsbFielderSequence::UpdateReturn);
    mReceive.Set(this, &RPBsbFielderSequence::BeginReceive, &RPBsbFielderSequence::UpdateReceive);
    mRunA.Set(this, &RPBsbFielderSequence::BeginRunA, &RPBsbFielderSequence::UpdateRunA);
    mRunB.Set(this, &RPBsbFielderSequence::BeginRunB, &RPBsbFielderSequence::UpdateRunB);
    mSlideA.Set(this, &RPBsbFielderSequence::BeginSlideA, &RPBsbFielderSequence::UpdateSlideA);
    mSlideB.Set(this, &RPBsbFielderSequence::BeginSlideB, &RPBsbFielderSequence::UpdateSlideB);
    mFollow.Set(this, &RPBsbFielderSequence::BeginFollow, &RPBsbFielderSequence::UpdateFollow);
    mRunning.Set(this, &RPBsbFielderSequence::BeginRunning, &RPBsbFielderSequence::UpdateRunning);
    mAdvancing.Set(this, &RPBsbFielderSequence::BeginAdvancing, &RPBsbFielderSequence::UpdateAdvancing);
    mArrived.Set(this, &RPBsbFielderSequence::BeginArrived, &RPBsbFielderSequence::UpdateArrived);
    mStandby.Set(this, &RPBsbFielderSequence::BeginStandby, &RPBsbFielderSequence::UpdateStandby);
    mFinish.Set(this, &RPBsbFielderSequence::BeginFinish, &RPBsbFielderSequence::UpdateFinish);
}

RPBsbFielderSequence::~RPBsbFielderSequence() {}

RPBsbFielderSequence::State::~State() {}

void RPBsbFielderSequence::State::Enter() { (mpOwner->*mEnter)(this); }

void RPBsbFielderSequence::State::Update() { (mpOwner->*mUpdate)(this); }

void RPBsbFielderSequence::Create(RPBsbFielder* fielder) { mpFielder = fielder; }

void RPBsbFielderSequence::Reset() { fn_801C4914(this); }

void RPBsbFielderSequence::Begin() { fn_801C48F4(this, &mIdle); }

void RPBsbFielderSequence::UpdateIdle(State*) {}

void RPBsbFielderSequence::BeginReturn(State*) {
    RPBsbFielder* fielder = mpFielder;
    fielder->StartEffects(0);
    fielder->BlendMotion0();
    if (fielder->mUnk114 == 2) {
        fn_80260ED8(fielder, &lbl_804A883C, 1, lbl_804BE684);
    } else {
        fn_80260ED8(fielder, &lbl_804A8854, 0, lbl_804BE684);
    }
}

void RPBsbFielderSequence::BeginRunA(State*) {
    RPBsbFielder* fielder = mpFielder;
    mTimer = 0.0f;
    VEC3 pos = fielder->GetPosition();
    VEC3 delta = fn_801BF1CC(&fielder->mDestination, &pos);
    fielder->mVelocity.x = delta.x;
    fielder->mVelocity.y = delta.y;
    fielder->mVelocity.z = delta.z;
}

void RPBsbFielderSequence::BeginReady(State*) {
    RPBsbFielder* fielder = mpFielder;
    fielder->SetSpeed(1.0f, 1.0f);
    fielder->ResetMotion();
    fielder->mRecovering = false;
    mTimer = 0.0f;
}

void RPBsbFielderSequence::BeginJump(State*) {
    RPBsbFielder* fielder = mpFielder;
    mTimer = 0.0f;
    fielder->mFlag3FD = false;
    fielder->mUnk3E4 = 0.0f;
    fielder->StartMotion0();
    fielder->StartEffects(0);
    fielder->mFlag408 = false;
    fielder->mFlag409 = false;
    fielder->mUnk3DC = lbl_804BE680;
    fielder->mUnk3D8 = lbl_804BE680;
    fn_8026256C(fielder, 0);
}

void RPBsbFielderSequence::BeginReceive(State*) {
    RPBsbFielder* fielder = mpFielder;
    mTimer = 0.0f;
    fielder->StopEffects();
}

void RPBsbFielderSequence::BeginRunB(State*) {
    mStage = 0;
    RPBsbFielder* fielder = mpFielder;
    mTimer = 0.0f;
    fielder->mUnk3E8 = 0.0f;
    fielder->StartMotion1();
    fielder->mUnk3D8 = lbl_804BE688;
}

void RPBsbFielderSequence::BeginSlideA(State*) {
    mStage = 0;
    RPBsbFielder* fielder = mpFielder;
    mTimer = 0.0f;
    fielder->mUnk3E8 = 0.0f;
    fielder->StartMotion1();
    fielder->mUnk3D8 = lbl_804BE688;
}

void RPBsbFielderSequence::BeginSlideB(State*) {
    mStage = 0;
    mTimer = 0.0f;
}

void RPBsbFielderSequence::BeginFollow(State*) {
    mStage = 0;
    mTimer = 0.0f;
}

void RPBsbFielderSequence::BeginAdvancing(State*) {
    RPBsbFielder* fielder = mpFielder;
    fielder->mVelocity.x = fielder->mVelocity.y = fielder->mVelocity.z = 0.0f;
    fielder->StopEffects();
    mStage = 0;
    mTimer = 0.0f;
}

void RPBsbFielderSequence::BeginArrived(State*) {
    RPBsbFielder* fielder = mpFielder;
    fielder->SetSpeed(0.1f, lbl_804BE6FC);
    fielder->mVelocity.x = fielder->mVelocity.y = fielder->mVelocity.z = 0.0f;
    mTimer = 0.0f;
    mStage = 0;
}

void RPBsbFielderSequence::UpdateArrived(State*) {}

void RPBsbFielderSequence::BeginStandby(State*) {
    RPBsbFielder* fielder = mpFielder;
    fielder->SetSpeed(1.0f, 1.0f);
    fielder->StartMotion5();
    fielder->mRecovering = false;
    fielder->mUnk3F0 = 0;
    mTimer = 0.0f;
    mStage = 0;
    mFlag = false;
    fielder->mFlag3FE = false;
    fn_80260ED8(fielder, &lbl_804A883C, 1, lbl_804BE684);
}

void RPBsbFielderSequence::BeginFinish(State*) {
    mStage = 0;
    RPBsbFielder* fielder = mpFielder;
    mTimer = 0.0f;
    fielder->mUnk3E8 = 0.0f;
    fielder->mUnk3D8 = lbl_804BE688;
}

bool RPBsbFielderSequence::IsArrived() {
    return fn_801C4900(this, &mArrived);
}

bool RPBsbFielderSequence::IsAdvancing() {
    return fn_801C4900(this, &mAdvancing);
}

bool RPBsbFielderSequence::IsRunning() {
    return fn_801C4900(this, &mRunning);
}

bool RPBsbFielderSequence::IsFinish() {
    return fn_801C4900(this, &mFinish);
}

bool RPBsbFielderSequence::IsThrow() {
    return fn_801C4900(this, &mThrow);
}

bool RPBsbFielderSequence::IsCatch() {
    return fn_801C4900(this, &mCatch);
}

bool RPBsbFielderSequence::CheckSlide() {
    if ((fn_801C4900(this, &mRunB) && mStage == 3) ||
        (fn_801C4900(this, &mSlideA) && mStage == 2)) {
        return true;
    }
    return false;
}

bool RPBsbFielderSequence::CheckThrow() {
    if ((fn_801C4900(this, &mRunB) && mStage == 3) ||
        (fn_801C4900(this, &mSlideA) && mStage == 2)) {
        return true;
    }
    return false;
}

bool RPBsbFielderSequence::CheckFollow() {
    if (fn_801C4900(this, &mSlideB) || fn_801C4900(this, &mFollow)) {
        return true;
    }
    return false;
}

bool RPBsbFielderSequence::IsReady() {
    if (fn_801C4900(this, &mIdle) || fn_801C4900(this, &mReady) ||
        fn_801C4900(this, &mStandby)) {
        return true;
    }
    return false;
}

void RPBsbFielderSequence::Advance() {
    fn_801C48F4(this, &mRunning);
}

void RPBsbFielderSequence::ResetMove() {
    RPBsbFielder* fielder = mpFielder;
    fielder->SetPosition(&fielder->mBasePos);
    fielder->SavePosition();
    fielder->SetSpeed(1.0f, 1.0f);
    fielder->ResetMotion();
    fn_801C48F4(this, &mIdle);
}

void RPBsbFielderSequence::ResetTransform() {
    RPBsbFielder* fielder = mpFielder;
    if (fielder->mUnk114 == 2) {
        fn_801C48F4(this, &mStandby);
    } else {
        fn_801C48F4(this, &mReady);
    }
    fielder->SetNormal();
}

void RPBsbFielderSequence::MoveTo(const VEC3* pos, int mode) {
    RPBsbFielder* fielder = mpFielder;
    fn_801C48F4(this, &mReturn);
    fielder->mDestination.x = pos->x;
    fielder->mDestination.y = pos->y;
    fielder->mDestination.z = pos->z;
    if (mode) {
        VEC3 current = fielder->GetPosition();
        VEC3 delta;
        VEC3 diff = fn_801BF1CC(pos, &current);
        delta.x = diff.x;
        delta.y = diff.y;
        delta.z = diff.z;
        int zero = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z <= FLT_EPSILON;
        if (!zero) {
            PSVECNormalize(reinterpret_cast<Vec*>(&delta), reinterpret_cast<Vec*>(&delta));
            fielder->SetTargetA(&delta, 1.0f);
        }
    }
}

void RPBsbFielderSequence::StopMove() {
    RPBsbFielder* fielder = mpFielder;
    if (fn_801C4900(this, &mIdle) || fn_801C4900(this, &mReady)) {
        fn_801C48F4(this, &mIdle);
    } else if (!fn_801C4900(this, &mStandby) && !fn_801C4900(this, &mFinish)) {
        if (fielder->IsInfielder()) {
            fielder->SetSpeed(1.0f, 1.0f);
        } else {
            fielder->SetSpeed(1.5f, 1.0f);
        }
        MoveTo(&fielder->mBasePos, 1);
    }
    fielder->mRecovering = false;
    fielder->SetTargetB(&lbl_804A87DC, lbl_804BE694);
}

extern "C" {
extern VEC3 lbl_804A886C;
extern f32 lbl_804BE724;
extern f32 lbl_804BE74C;
extern const f32 lbl_804BE750;
extern f32 lbl_804BE754;
void fn_80261CF0(RPBsbFielder*);
bool fn_802621B4(RPBsbFielder*, int);
void fn_80285A94(RPBsbFielderSequence*, f32);
}

void RPBsbFielderSequence::UpdateReceive(State*) {
    RPBsbFielder* fielder = mpFielder;
    f32 step = fielder->mStep;
    mTimer += step;
    if (mTimer > lbl_804BE750) {
        fielder->SetSpeed(1.5f, 1.0f);
        fn_80260ED8(fielder, &lbl_804A8854, 0, lbl_804BE684);
        MoveTo(&fielder->mBasePos, 1);
    } else if (mTimer > lbl_804BE74C) {
        fielder->mSpeed -= lbl_804BE754 * step;
        if (fielder->mSpeed < 0.0f) {
            fielder->mSpeed = 0.0f;
        }
    }
    fn_80285A94(this, step);
}

void RPBsbFielderSequence::UpdateCatch(State*) {
    RPBsbFielder* fielder = mpFielder;
    fn_80261CF0(fielder);
    switch (mStage) {
    case 0:
        if (fielder->mFlag3FD) {
            fn_80260ED8(fielder, &lbl_804A886C, 0, lbl_804BE684);
            ++mStage;
        }
        break;
    case 1:
        break;
    }
    if (fn_802621B4(fielder, 1)) {
        fn_801C48F4(this, &mRunB);
    } else if (0.0f == fielder->mVelocity.y) {
        fn_801C48F4(this, &mJump);
    }
}

void RPBsbFielderSequence::UpdateRunA(State*) {
    RPBsbFielder* fielder = mpFielder;
    f32 step = fielder->mStep;
    VEC3 current = fielder->GetPosition();
    VEC3 delta = fn_801BF1CC(&fielder->mStartPosition, &current);
    int zero = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z <= FLT_EPSILON;
    if (!zero) {
        PSVECNormalize(reinterpret_cast<Vec*>(&delta), reinterpret_cast<Vec*>(&delta));
        fielder->SetTargetA(&delta, lbl_804BE724);
    }
    mTimer += step;
    if (mTimer > 30.0f) {
        fielder->StopEffects();
        fn_801C48F4(this, &mIdle);
    }
}

extern "C" {
extern VEC3 lbl_804A880C;
extern VEC3 lbl_804A8824;
extern VEC3 lbl_804A8884;
extern VEC3 lbl_804A889C;
VEC3 fn_801BEC50(const EGG::Matrix34f*, const VEC3*);
}

static inline VEC3 CopyVector(const VEC3& value) {
    VEC3 copy;
    copy.x = value.x;
    copy.y = value.y;
    copy.z = value.z;
    return copy;
}

VEC3 RPBsbFielderSequence::GetCatchOffset() const {
    RPBsbFielder* fielder = mpFielder;
    if (fielder->mLeftHanded) {
        return CopyVector(fielder->mUnk3EC == 1 ? lbl_804A889C : lbl_804A8884);
    }
    return CopyVector(fielder->mUnk3EC == 1 ? lbl_804A8884 : lbl_804A889C);
}

VEC3 RPBsbFielderSequence::GetCatchPosition() const {
    VEC3 offset;
    RPBsbFielder* fielder = mpFielder;
    RPBsbTrainingBall* ball = reinterpret_cast<RPBsbTrainingBall*>(fielder->mpLink);
    if (ball->data->landed) {
        offset = lbl_804A880C;
    } else {
        offset = lbl_804A8824;
    }
    if (fielder->mLeftHanded) {
        offset.x *= -1.0f;
    }
    return CopyVector(fn_801BEC50(&fielder->mTransform, &offset));
}
