#include <Pack/RPSports/RPBsbScene/RPBsbCtrl.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTrainingBall.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPKernel/RPSysKokeshiOverloadInfo.h>
#include <Pack/RPSports/RPBsbScene/RPBsbFielderSequence.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPSports/RPBsbScene/RPBsbFielder.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbSound3DActor.h>

using nw4r::math::VEC3;

struct RPBsbPitchMotion {
    u8 unk0[0xC];
    f32 rate;
    f32 frame;
};

extern "C" {
extern VEC3 lbl_804A717C;
extern f32 lbl_804BE118;
extern f32 lbl_804BE11C;
extern f32 lbl_804BE12C;
extern f32 lbl_804BE130;
void fn_8026E8EC(RPBsbPitchMotion*, int, f32, f32);
void fn_8026EA24(RPBsbPitchMotion*, int, f32, f32);
void fn_8026EAC8(RPBsbPitchMotion*, int, f32);
void fn_801BFD20(RPUtlObjBase*);
}

RPBsbFielder::~RPBsbFielder() {}

void RPBsbFielder::Configure() {}

VEC3 RPBsbFielder::GetFieldPosition(int index) const {
    return static_cast<RPBsbField*>(mpUnk58)->GetPositionB(index);
}

void RPBsbFielder::PlayCatchSound() {
    f32 strength = 1.0f;
    mpSound->PlayHit(9, 0, strength);
}

VEC3 RPBsbFielder::GetHandOffset() const {
    VEC3 offset;
    offset.x = lbl_804A717C.x;
    offset.y = lbl_804A717C.y;
    offset.z = lbl_804A717C.z;
    if (mLeftHanded) {
        offset.z *= -1.0f;
    }
    return offset;
}

f32 RPBsbFielder::GetPositionScale() const {
    return mUnk114 == 1 ? lbl_804BE130 : lbl_804BE12C;
}

void RPBsbFielder::StartMotion5() {
    fn_8026EA24(mpMotion, 5, 5.0f, 0.0f);
}

void RPBsbFielder::BlendMotion3() {
    fn_8026E8EC(mpMotion, 3, 5.0f, 0.0f);
}

void RPBsbFielder::BlendMotion2() {
    fn_8026E8EC(mpMotion, 2, 5.0f, 0.0f);
}

void RPBsbFielder::BlendMotion0() {
    fn_8026E8EC(mpMotion, 0, 5.0f, 0.0f);
}

void RPBsbFielder::StartMotion0() {
    fn_8026EA24(mpMotion, 0, 5.0f, 0.0f);
}

void RPBsbFielder::StartMotion1() {
    fn_8026EA24(mpMotion, 1, 5.0f, 0.0f);
}

void RPBsbFielder::ResetMotion() {
    fn_8026EAC8(mpMotion, 1, 0.0f);
}

void RPBsbFielder::SetTargetB(const VEC3* pos, f32 time) {
    mTargetB = *pos;
    mTimeB = time;
}

void RPBsbFielder::SetTargetA(const VEC3* pos, f32 time) {
    mTargetA = *pos;
    mTimeA = time;
}

bool RPBsbFielder::IsGloveLow() const {
    return mJointMtx._13 - mTransform._13 < 8.0f;
}

bool RPBsbFielder::IsRunning() const {
    if (mpMove->IsRunning() || mpMove->IsAdvancing()) {
        return true;
    }
    return false;
}

bool RPBsbFielder::IsRunnerVisible() const {
    if (mpMove->IsRunning() || mpMove->IsAdvancing() ||
           mpMove->IsArrived()) {
        return true;
    }
    return false;
}

bool RPBsbFielder::IsReady() {
    return mpMove->IsReady();
}

bool RPBsbFielder::CheckMove() {
    return mpMove->IsFinish();
}

bool RPBsbFielder::VF_0x60() {
    return mpMove->CheckSlide();
}

bool RPBsbFielder::VF_0x5C() {
    return mpMove->CheckThrow();
}

bool RPBsbFielder::VF_0x58() {
    return mpMove->IsThrow();
}

bool RPBsbFielder::VF_0x54() {
    return mpMove->IsCatch();
}

bool RPBsbFielder::VF_0x50() {
    return mpMove->CheckFollow();
}

bool RPBsbFielder::IsInfielder() const {
    if (mUnk114 >= 1 && mUnk114 <= 6) {
        return true;
    }
    return false;
}

void RPBsbFielder::AdvanceRunner(int bases) {
    mUnk410 = bases;
    if (!mBase) {
        SetPosition(&mStartPosition);
        mFlag = false;
    }
    mpMove->Advance();
}

void RPBsbFielder::ResetMove() {
    mpMove->ResetMove();
}

void RPBsbFielder::StopMove() {
    mpMove->StopMove();
}

void RPBsbFielder::ResetTransform() {
    mpMove->ResetTransform();
}

void RPBsbFielder::MoveTo(const VEC3* pos, int mode) {
    mpMove->MoveTo(pos, mode);
}

void RPBsbFielder::SavePosition() {
    VEC3 pos = GetPosition();
    mPrevPosition.x = pos.x;
    mPrevPosition.y = pos.y;
    mPrevPosition.z = pos.z;
    mLastPosition.x = mPrevPosition.x;
    mLastPosition.y = mPrevPosition.y;
    mLastPosition.z = mPrevPosition.z;
}

void RPBsbFielder::ResetOffset() {
    mRunnerOffset.y = lbl_804BE11C;
    mRunnerOffset.x = 0.0f;
    mRunnerOffset.z = 0.0f;
}

void RPBsbFielder::SetSpeed(f32 speed, f32 scale) {
    mSpeed = speed;
    mpMotion->rate = lbl_804BE118 * (speed * scale);
}

extern "C" {
extern f32 lbl_804BE154;
void fn_801BFD48(RPUtlObjBase*, u32, int);
int fn_801C1838(RPUtlModelSimpleBase*, const char*, const char*, int, int, int);
void fn_801C17F8(RPUtlModelSimpleBase*);
void fn_801C1794(RPUtlModelSimpleBase&, const VEC3*, const nw4r::math::MTX34*);
void fn_801C1784(RPUtlModelSimpleBase&);
void fn_801C178C(RPUtlModelSimpleBase&);
void fn_801C177C(RPUtlModelSimpleBase&);
}

class RPBsbCatchCallback {
public:
    virtual ~RPBsbCatchCallback();
    virtual void Invoke();
};

class RPBsbCatchTimer : public RPUtlObjBase {
public:
    explicit RPBsbCatchTimer(RPBsbCatchCallback* callback);
    virtual ~RPBsbCatchTimer();
    virtual int Update();

    int state;
    f32 timer;
    RPBsbCatchCallback* callback;
};

RPBsbCatchTimer::RPBsbCatchTimer(RPBsbCatchCallback* cb)
    : state(0), timer(0.0f), callback(cb) {}

RPBsbCatchTimer::~RPBsbCatchTimer() {}

int RPBsbCatchTimer::Update() {
    switch (state) {
    case 0:
        if (timer < 0.0f) {
            timer = 0.0f;
            ++state;
        }
        break;
    case 1:
        callback->Invoke();
        fn_801BFD20(this);
        break;
    }
    timer -= 1.0f;
    return 0;
}

void RPBsbFielder::ScheduleCatch() {
    RPBsbCatchTimer* timer = mpCatchTimer;
    timer->timer = lbl_804BE154;
    timer->state = 0;
    fn_801BFD48(timer, 0x4000, 0);
}

class RPBsbGlove : public RPUtlModelSimpleBase {
public:
    RPBsbGlove();
    virtual ~RPBsbGlove();
    virtual void Load(const char* file, const char* name, const char* label);
    virtual void LoadPattern(const char* file, const char* name, const char* label, int frame);
    virtual void Reset();
    virtual void Update();
    virtual void Draw();

    nw4r::math::MTX34 matrix;
};

RPBsbGlove::RPBsbGlove() {}

RPBsbGlove::~RPBsbGlove() {}

void RPBsbGlove::Load(const char* file, const char* name, const char*) {
    fn_801C1838(this, file, name, 0, 0, 0);
    fn_801C17F8(this);
}

void RPBsbGlove::LoadPattern(const char* file, const char* name, const char*, int frame) {
    int handle = fn_801C1838(this, file, name, 0, 0, 0);
    fn_801C17F8(this);
    RPGrpModelAnm* anm = model->GetModelAnm();
    anm->CreateBuffer(RPGrpModelAnm::Anm_TexPat, 1);
    anm->RegistFromResFile(RPGrpModelAnm::Anm_TexPat, 0, handle, name, 0);
    anm->Start(RPGrpModelAnm::Anm_TexPat, 0, 0.0f);
    anm->SetUpdateRate(RPGrpModelAnm::Anm_TexPat, 0, 0.0f);
    anm->SetFrame(RPGrpModelAnm::Anm_TexPat, 0, frame);
}

void RPBsbGlove::Reset() {
    model->SetPriorityOpa(12);
    model->SetPriorityXlu(12);
}

void RPBsbGlove::Update() {
    static EGG::Vector3f scale(1.0f, 1.0f, 1.0f);
    fn_801C1794(*this, &scale, &matrix);
    fn_801C1784(*this);
}

void RPBsbGlove::Draw() {
    fn_801C178C(*this);
    fn_801C177C(*this);
}

void RPBsbFielder::UpdateGlove() {
    RPBsbGlove* glove = static_cast<RPBsbGlove*>(mpGlove);
    glove->matrix._00 = mJointMtx._00;
    glove->matrix._01 = mJointMtx._01;
    glove->matrix._02 = mJointMtx._02;
    glove->matrix._03 = mJointMtx._03;
    glove->matrix._10 = mJointMtx._10;
    glove->matrix._11 = mJointMtx._11;
    glove->matrix._12 = mJointMtx._12;
    glove->matrix._13 = mJointMtx._13;
    glove->matrix._20 = mJointMtx._20;
    glove->matrix._21 = mJointMtx._21;
    glove->matrix._22 = mJointMtx._22;
    glove->matrix._23 = mJointMtx._23;
    static_cast<RPBsbGlove*>(mpGlove)->Update();
}

struct RPBsbAvatarParams {
    f32 x;
    f32 y;
    f32 z;
    int unkC;
    int unk10;
    bool flag14;
    bool flag15;
};

class RPBsbFielderEffect {
public:
    virtual ~RPBsbFielderEffect();
    virtual void Start();
    virtual void Stop();
    virtual void FollowFade();
    virtual void ForceKill();
};

void RPBsbFielder::StopEffects() {
    mpEffectA->Stop();
    mpEffectB->Stop();
    mEffectsActive = false;
}

void RPBsbFielder::StartEffects(int force) {
    if (!mEnabled) {
        return;
    }
    mEffectsActive = true;
    if (force) {
        mpEffectA->Start();
    } else {
        switch (mpParams->unkC) {
        case 1:
        case 2:
        case 3:
        case 4:
            mpEffectA->Start();
            break;
        case 6:
        case 7:
            mpEffectB->Start();
            break;
        }
    }
    mEffectType = mpParams->unkC;
}

extern "C" {
extern f32 lbl_804BE180;
extern f32 lbl_804BE17C;
f32 fn_801BEB1C(f32);
VEC3 fn_80254AD0(RPBsbTrainingBallData*);
VEC3 fn_801BF1CC(const VEC3&, const VEC3&);
VEC3 fn_801BEC50(const nw4r::math::MTX34*, const VEC3&);
void fn_801BEB18(nw4r::math::MTX34*);
void fn_801C14EC(RPSysKokeshi*, RPSysKokeshiOverloadInfo*);
void fn_801C144C(RPSysKokeshi*);
int fn_8026EC18(RPBsbPitchMotion*, const char*);
void fn_8026EC4C(RPBsbPitchMotion*, RPGrpModel*);
}

f32 RPBsbFielder::GetErrorRate() const {
    const VEC3& velocity = reinterpret_cast<RPBsbTrainingBall*>(mpLink)->data->GetVelocity();
    f32 speed = PSVECMag(reinterpret_cast<const Vec*>(&velocity)) / lbl_804BE180;
    if (speed > 1.0f) {
        speed = 1.0f;
    } else if (speed < 0.0f) {
        speed = 0.0f;
    }
    f32 time = mUnk3DC / mUnk3D8;
    if (time > 1.0f) {
        time = 1.0f;
    } else if (time < 0.0f) {
        time = 0.0f;
    }
    return reinterpret_cast<RPBsbCtrl*>(mpInput)->ScalePower(speed, time);
}

bool RPBsbFielder::CheckError(f32 chance) const {
    if (reinterpret_cast<RPBsbTrainingBall*>(mpLink)->flagE) {
        return false;
    }
    chance *= GetErrorRate();
    return fn_801BEB1C(1.0f) < chance;
}

void RPBsbFielder::UpdateBallDirection() {
    RPBsbTrainingBallData* data = reinterpret_cast<RPBsbTrainingBall*>(mpLink)->data;
    VEC3 position = GetPosition();
    position.y = 0.0f;
    VEC3 ball = fn_80254AD0(data);
    ball.y = 0.0f;
    VEC3 delta = fn_801BF1CC(ball, position);
    VEC3 start = fn_801BF1CC(ball, mStartPosition);
    if (nw4r::math::VEC3Dot(&delta, &start) > 0.0f) {
        mFlag3FD = true;
    }
}

static inline VEC3 CopyPoint(const VEC3& point) {
    VEC3 hand;
    hand.x = point.x;
    hand.y = point.y;
    hand.z = point.z;
    return hand;
}

static inline VEC3 TransformHand(const nw4r::math::MTX34* mtx, const VEC3& offset) {
    return CopyPoint(fn_801BEC50(mtx, offset));
}

static inline VEC3 GetBallDelta(RPBsbTrainingBallData* data, const VEC3& hand) {
    return fn_801BF1CC(fn_80254AD0(data), hand);
}

bool RPBsbFielder::CheckGlove(int requireInPlay) {
    RPBsbTrainingBall* ball = reinterpret_cast<RPBsbTrainingBall*>(mpLink);
    RPBsbTrainingBallData* data = ball->data;
    if (!ball->active) {
        return false;
    }
    if (requireInPlay && !data->inPlay) {
        return false;
    }
    VEC3 hand = TransformHand(&mJointMtx, GetHandOffset());
    VEC3 diff = GetBallDelta(data, hand);
    if (PSVECMag(reinterpret_cast<const Vec*>(&diff)) < lbl_804BE17C && !data->flagA9) {
        data->flagA9 = true;
        return true;
    }
    return false;
}

void RPBsbFielder::Reset() {
    RPBsbAvatar::Reset();
    mVelocity.x = mVelocity.y = mVelocity.z = 0.0f;
    mRunnerOffset.x = mRunnerOffset.y = mRunnerOffset.z = 0.0f;
    mPrevPosition.x = mPrevPosition.y = mPrevPosition.z = 0.0f;
    mDestination.x = mDestination.y = mDestination.z = 0.0f;
    mTargetA.x = -1.0f;
    mTargetA.y = 0.0f;
    mTargetA.z = -1.0f;
    mTargetB.x = 0.0f;
    mTargetB.y = 1.0f;
    mTargetB.z = 0.0f;
    mTargetC.x = 0.0f;
    mTargetC.y = 1.0f;
    mTargetC.z = 0.0f;
    mLastPosition.x = mLastPosition.y = mLastPosition.z = 0.0f;
    mEffectOffset.x = mEffectOffset.y = mEffectOffset.z = 0.0f;
    fn_801BEB18(&mGloveTransform);
    mFlag3FD = false;
    mSpeed = 0.0f;
    mTimeA = 0.0f;
    mTimeB = 0.0f;
    mFlag3FE = false;
    mFlag = false;
    mDistanceRank = -1;
    mAngleRank = -1;
    mEffectsActive = false;
    mEffectType = -1;
    fn_801BEB18(&mJointMtx);
    fn_801BEB18(&mEquipmentMtx[0]);
    fn_801BEB18(&mEquipmentMtx[1]);
    fn_801BEB18(&mEquipmentMtx[2]);
    fn_801BEB18(&mEquipmentMtx[3]);
    fn_801BEB18(&mEquipmentMtx[4]);
    fn_801BEB18(&mEquipmentMtx[5]);
    mFlag3E0 = false;
    mUnk3C0.x = mUnk3C0.y = mUnk3C0.z = 0.0f;
    mUnk3CC.x = mUnk3CC.y = mUnk3CC.z = 0.0f;
    mUnk3B4.x = mUnk3B4.y = mUnk3B4.z = 0.0f;
    mUnk218.x = mUnk218.y = mUnk218.z = 0.0f;
    mFlag3E1 = false;
    mFlag408 = false;
    mFlag409 = false;
    mUnk3E4 = 0.0f;
    mUnk3E8 = 0.0f;
    mUnk3F8 = 0.0f;
    mUnk3F0 = 0;
    mUnk3F4 = 0;
    mBase = 0;
    mUnk410 = 0;
    if (mpGlove) {
        static_cast<RPBsbGlove*>(mpGlove)->Reset();
    }
    if (mpMask) {
        mpMask->Reset();
    }
    if (mpProtector) {
        mpProtector->Reset();
    }
    if (mpEffectA) {
        mpEffectA->ForceKill();
    }
    if (mpEffectB) {
        mpEffectB->ForceKill();
    }
    if (mpMove) {
        mpMove->Reset();
    }
}

static const char* sGloveFile = "model/G3D/bbl_Glove.brres";
static const char* sLeftGlove = "bbl_Glove_l";
static const char* sRightGlove = "bbl_Glove_r";
static const char* sMaskFile = "model/G3D/bbl_c_mask.brres";
static const char* sMaskNames[] = {"bbl_c_mask", "bbl_c_mask"};
static const char* sProtectorFile = "model/G3D/bbl_c_pl.brres";
static const char* sProtectorNames[] = {"bbl_c_pl", "bbl_c_pl"};
static const char* sMittFile = "model/G3D/bbl_c_glove.brres";
static const char* sMittName = "bbl_c_glove";

static const char* sAnims[] = {
    "bbl_A0_runR", "bbl_A0_waitR", "bbl_r_runR",
    "bbl_r_happyR", "bbl_c_recerveR", "bbl_c_waitR"
};

void RPBsbFielder::LoadEquipment() {
    if (mUnk114 == 2) {
        static_cast<RPBsbGlove*>(mpGlove)->Load(sMittFile, sMittName, "キャッチャーミット");
        mpProtector->LoadPattern(sProtectorFile, sProtectorNames[mTeam], "プロテクター", mUnk110);
        mpMask->LoadPattern(sMaskFile, sMaskNames[mTeam], "マスク", mUnk110);
    } else if (mLeftHanded) {
        static_cast<RPBsbGlove*>(mpGlove)->Load(sGloveFile, sRightGlove, "グローブ");
    } else {
        static_cast<RPBsbGlove*>(mpGlove)->Load(sGloveFile, sLeftGlove, "グローブ");
    }
    fn_8026EC4C(mpMotion, mpKokeshi->GetBodyModel());
}

void RPBsbFielder::Load() {
    RPSysKokeshiOverloadInfo info;
    SetClothes(&info);
    fn_801C14EC(mpKokeshi, &info);
    fn_801C144C(mpKokeshi);
    LoadEquipment();
    mChest = fn_8026EC18(mpMotion, "skl_root");
    mpKokeshi->GetBodyModel()->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Chr, 6);
    u16 group = LoadMotions();
    RegisterMotion(0, sAnims[0], group);
    RegisterMotion(1, sAnims[1], group);
    RegisterMotion(2, sAnims[2], group);
    RegisterMotion(3, sAnims[3], group);
    if (mUnk114 == 2) {
        RegisterMotion(4, sAnims[4], group);
        RegisterMotion(5, sAnims[5], group);
    }
}
