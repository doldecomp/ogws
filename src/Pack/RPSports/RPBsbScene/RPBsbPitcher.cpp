#include <Pack/RPSports/RPBsbScene/RPBsbPitcher.h>
#include <Pack/RPSports/RPBsbScene/RPBsbSound3DActor.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysKokeshiOverloadInfo.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <egg/math/eggVector.h>

struct RPBsbPitchMotion {
    u8 unk0[0xC];
    f32 rate;
    f32 frame;
};

struct RPBsbPitchBall {
    nw4r::math::MTX34 world;
    nw4r::math::MTX34 offset;
    u8 unk60[0xA8 - 0x60];
    bool held;
    u8 unkA9[0xC0 - 0xA9];
    int owner;
};

struct RPBsbPitchLink {
    u8 unk0[8];
    RPBsbPitchBall* ball;
    bool armed;
    bool follow;
};

class RPBsbPitchInput {
public:
    virtual ~RPBsbPitchInput();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28();
    virtual void VF_0x2C();
    virtual void VF_0x30();
    virtual void VF_0x34();
    virtual void VF_0x38();
    virtual void VF_0x3C();
    virtual void VF_0x40();
    virtual void VF_0x44();
    virtual void VF_0x48();
    virtual f32 GetValue();
};

extern "C" {
bool fn_80254B08(RPBsbPitchBall*, int);
void fn_801BEB18(nw4r::math::MTX34*);
nw4r::math::VEC3 fn_80258978(RPBsbPitcher*);
nw4r::math::VEC3 fn_801BF308(const nw4r::math::VEC3*, const EGG::Vector3f*);
void fn_80254AEC(RPBsbPitchBall*, const nw4r::math::VEC3*);
void fn_802587FC(RPBsbPitcher*, RPSysKokeshiOverloadInfo*);
void fn_801C14EC(RPSysKokeshi*, RPSysKokeshiOverloadInfo*);
void fn_801C144C(RPSysKokeshi*);
void fn_80263548(RPBsbPitcher*);
int fn_8026EC18(RPBsbPitchMotion*, const char*);
int fn_802597B0(RPBsbPitcher*);
void fn_80259784(RPBsbPitcher*, int, const char*, u16);
void fn_8025967C(RPBsbPitcher*);
void fn_80258CF8(RPBsbPitcher*, f32);
void fn_80259164(RPBsbPitcher*, const EGG::Vector3f*, nw4r::math::MTX34*);
void fn_802590E0(RPBsbPitcher*, f32);
void fn_80262EDC(RPBsbPitcher*, f32);
void fn_801C48F4(RPBsbStateMachine*, RPBsbPitcher::State*);
bool fn_801C4900(RPBsbStateMachine*, RPBsbPitcher::State*);
void fn_801C4914(RPBsbStateMachine*);
f32 fn_80254A5C(void*);
nw4r::math::VEC3 fn_80254AD0(void*);
void fn_802588A0(RPBsbPitcher*, nw4r::math::MTX34*, int);
void fn_8025892C(RPBsbPitcher*, nw4r::math::MTX34*);
void fn_802631E4(RPBsbPitcher*);
void fn_8026EA24(RPBsbPitchMotion*, int, f32, f32);
void fn_8026E8EC(RPBsbPitchMotion*, int, f32, f32);
}

static const char* sAnims[] = {"bbl_p_pitch1R", "bbl_p_pitch2R", "bbl_p_waitR"};

static f32 sSpeed = 4.3f;
static f32 sPitchBlend = 5.0f;
static f32 sRelease = 79.0f;
static f32 sAltRelease = 83.0f;
static f32 sRecovery = 80.0f;
static f32 sSoundFrame = 68.0f;
static f32 sArmFrame = 43.0f;
static f32 sReadyBlend = 20.0f;
static f32 sStart;

void RPBsbPitcher::State::Update() {
    (mpOwner->*mUpdate)(this);
}

void RPBsbPitcher::State::Enter() {
    (mpOwner->*mEnter)(this);
}

RPBsbPitcher::State::~State() {}

RPBsbPitcher::RPBsbPitcher()
    : mActive(true), mSpeed(0.0f), mStarted(false), mReleased(false),
      mStartFrame(sStart), mRecoveryTime(sRecovery), mpSweat(NULL) {
    mReady.Set(this, &RPBsbPitcher::BeginReady, &RPBsbPitcher::UpdateReady);
    mPitch.Set(this, &RPBsbPitcher::BeginPitch, &RPBsbPitcher::UpdatePitch);
    mRecover.Set(this, &RPBsbPitcher::BeginRecover, &RPBsbPitcher::UpdateRecover);
}

RPBsbPitcher::~RPBsbPitcher() {}

void RPBsbPitcher::Load() {
    RPSysKokeshiOverloadInfo info;
    fn_802587FC(this, &info);
    fn_801C14EC(mpKokeshi, &info);
    fn_801C144C(mpKokeshi);
    fn_80263548(this);
    mChest = fn_8026EC18(mpMotion, "chest");
    mLeftWrist = fn_8026EC18(mpMotion, "wrist_l");
    mRightWrist = fn_8026EC18(mpMotion, "wrist_r");
    mpKokeshi->GetBodyModel()->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Chr, 3);
    int group = fn_802597B0(this);
    fn_80259784(this, 0, sAnims[0], group);
    fn_80259784(this, 1, sAnims[1], group);
    fn_80259784(this, 2, sAnims[2], group);
}

void RPBsbPitcher::Reset() {
    fn_802631E4(this);
    fn_801C4914(this);
    mSpeed = sSpeed;
    mTimer = 0.0f;
    mLastFrame = -1.0f;
    mDirty = false;
    mStarted = false;
    mReleased = false;
    mActive = true;
    mAlternate = false;
}

void RPBsbPitcher::ReturnToReady() {
    fn_801C48F4(this, &mReady);
}

void RPBsbPitcher::ResetTransform() {
    fn_8025892C(this, &mBaseMtx);
    mDirty = false;
}

void RPBsbPitcher::ResetCpu() {
    if (mCpu) {
        mpSweat->forceKill();
    }
}

void RPBsbPitcher::PreparePitch(bool alternate) {
    mAlternate = alternate;
    RPBsbPitchBall* ball = mpLink->ball;
    int owner = mNumber;
    ball->held = true;
    ball->owner = owner;
    nw4r::math::VEC3 pos = fn_80258978(this);
    static EGG::Vector3f offset(6.7f, 9.2f, 4.1f);
    nw4r::math::VEC3 start = fn_801BF308(&pos, &offset);
    fn_80254AEC(ball, &start);
    mpLink->armed = false;
    fn_801C48F4(this, &mPitch);
    mSpeed = sSpeed;
}

void RPBsbPitcher::Update(f32 step) {
    if (mActive) {
        mStep = step;
        fn_8025967C(this);
        mStarted = false;
        mReleased = false;
        Tick();
        fn_80258CF8(this, step);
        static EGG::Vector3f scale(1.0f, 1.0f, 1.0f);
        fn_80259164(this, &scale, &mTransform);
        fn_802590E0(this, step);
        UpdateJoint(step);
        UpdatePose(1.0f);
    } else {
        fn_80262EDC(this, step);
    }
}

void RPBsbPitcher::VF_0x48() {}

bool RPBsbPitcher::VF_0x50() { return false; }

bool RPBsbPitcher::VF_0x54() { return false; }

bool RPBsbPitcher::VF_0x58() { return false; }

bool RPBsbPitcher::VF_0x5C() { return false; }

bool RPBsbPitcher::VF_0x60() { return false; }

bool RPBsbPitcher::IsReady() {
    return fn_801C4900(this, &mReady);
}

void RPBsbPitcher::Begin() {
    fn_801C48F4(this, &mReady);
}

void RPBsbPitcher::BeginReady(State*) {
    mRecovering = false;
    const f32 blend = sReadyBlend;
    mpMotion->rate = 1.0f;
    fn_8026E8EC(mpMotion, 2, blend, 0.0f);
    if (mCpu && mpInput->GetValue() > 0.0f) {
        mpSweat->create();
    }
}

void RPBsbPitcher::UpdateReady(State*) {}

void RPBsbPitcher::BeginPitch(State*) {
    mStarted = true;
    mStage = 0;
    if (mAlternate) {
        fn_8026EA24(mpMotion, 1, sPitchBlend, mStartFrame);
    } else {
        fn_8026EA24(mpMotion, 0, sPitchBlend, mStartFrame);
    }
}

inline void RPBsbPitcher::PlayPair(u32 first, f32 power) {
    mpSound->PlayHit(first, mRemote, power);
    mpSound->PlayHit(first + 1, mRemote, power);
}

void RPBsbPitcher::UpdatePitch(State*) {
    f32 frame = mpMotion->frame;
    f32 release = mAlternate ? sAltRelease : sRelease;
    switch (mStage) {
    case 0:
        if (frame >= sArmFrame) {
            mpLink->armed = true;
        }
        if (frame >= sSoundFrame) {
            f32 power = 1.0f;
            PlayPair(2, power);
            ++mStage;
        }
        break;
    case 1:
        if (frame >= release) {
            mReleased = true;
            f32 power = fn_80254A5C(mpLink->ball);
            PlayPair(8, power);
            fn_801C48F4(this, &mRecover);
        }
        break;
    }
}

void RPBsbPitcher::BeginRecover(State*) {
    mRecovering = true;
    mTimer = 0.0f;
    if (mCpu) {
        mpSweat->fade();
    }
}

void RPBsbPitcher::UpdateRecover(State*) {
    mTimer += mStep;
    if (mTimer > mRecoveryTime) {
        fn_801C48F4(this, &mReady);
    }
}

static EGG::Vector3f sWristOffset(0.875f, 0.0f, 0.25f);

void RPBsbPitcher::UpdatePose(f32) {
    if (mpLink == NULL) {
        return;
    }
    RPBsbPitchBall* ball = mpLink->ball;
    if (ball == NULL) {
        return;
    }
    if (!fn_80254B08(ball, mNumber)) {
        return;
    }
    nw4r::math::VEC3 offset;
    offset.x = sWristOffset.x;
    offset.y = sWristOffset.y;
    offset.z = sWristOffset.z;
    nw4r::math::MTX34 wrist;
    mpKokeshi->GetBodyModel()->GetWorldMtx(mRightWrist, &wrist);
    nw4r::math::MTX34 world;
    fn_801BEB18(&world);
    world._03 = offset.x;
    world._13 = offset.y;
    world._23 = offset.z;
    PSMTXConcat(wrist, world, world);
    fn_802588A0(this, &world, 2);
    PSMTXConcat(world, ball->offset, world);
    ball->world._00 = world._00;
    ball->world._01 = world._01;
    ball->world._02 = world._02;
    ball->world._03 = world._03;
    ball->world._10 = world._10;
    ball->world._11 = world._11;
    ball->world._12 = world._12;
    ball->world._13 = world._13;
    ball->world._20 = world._20;
    ball->world._21 = world._21;
    ball->world._22 = world._22;
    ball->world._23 = world._23;
    if (mReleased) {
        ball->held = false;
        ball->owner = -1;
    }
}

void RPBsbPitcher::UpdateBallPos() {
    if (mpLink != NULL) {
        nw4r::math::VEC3 pos = fn_80254AD0(mpLink->ball);
        if (mpLink->follow) {
            mBallPos.x = pos.x;
            mBallPos.y = pos.y;
            mBallPos.z = pos.z;
        }
    }
}

void RPBsbPitcher::UpdateJoint(f32) {
    mpKokeshi->GetBodyModel()->GetWorldMtx(mLeftWrist, &mJointMtx);
    fn_802588A0(this, &mJointMtx, 2);
}
