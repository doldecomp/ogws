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
void fn_802859B8(RPBsbFielderMove*, const VEC3*, int);
void fn_801BFD20(RPUtlObjBase*);
bool fn_80288ACC(RPBsbFielderMove*);
bool fn_80288AC4(RPBsbFielderMove*);
bool fn_80288ABC(RPBsbFielderMove*);
bool fn_80288DD8(RPBsbFielderMove*);
bool fn_80288AD4(RPBsbFielderMove*);
bool fn_80288ADC(RPBsbFielderMove*);
bool fn_80288B4C(RPBsbFielderMove*);
bool fn_80288BBC(RPBsbFielderMove*);
bool fn_80288BC4(RPBsbFielderMove*);
bool fn_80288BCC(RPBsbFielderMove*);
void fn_80288C24(RPBsbFielderMove*);
void fn_80288D1C(RPBsbFielderMove*);
void fn_80288C2C(RPBsbFielderMove*);
void fn_80288D88(RPBsbFielderMove*);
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
    if (fn_80288ACC(mpMove) || fn_80288AC4(mpMove)) {
        return true;
    }
    return false;
}

bool RPBsbFielder::IsRunnerVisible() const {
    if (fn_80288ACC(mpMove) || fn_80288AC4(mpMove) ||
           fn_80288ABC(mpMove)) {
        return true;
    }
    return false;
}

bool RPBsbFielder::IsReady() {
    return fn_80288DD8(mpMove);
}

bool RPBsbFielder::CheckMove() {
    return fn_80288AD4(mpMove);
}

bool RPBsbFielder::VF_0x60() {
    return fn_80288ADC(mpMove);
}

bool RPBsbFielder::VF_0x5C() {
    return fn_80288B4C(mpMove);
}

bool RPBsbFielder::VF_0x58() {
    return fn_80288BBC(mpMove);
}

bool RPBsbFielder::VF_0x54() {
    return fn_80288BC4(mpMove);
}

bool RPBsbFielder::VF_0x50() {
    return fn_80288BCC(mpMove);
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
    fn_80288C24(mpMove);
}

void RPBsbFielder::ResetMove() {
    fn_80288D1C(mpMove);
}

void RPBsbFielder::StopMove() {
    fn_80288C2C(mpMove);
}

void RPBsbFielder::ResetTransform() {
    fn_80288D88(mpMove);
}

void RPBsbFielder::MoveTo(const VEC3* pos, int mode) {
    fn_802859B8(mpMove, pos, mode);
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
    virtual void Load(const char* file, const char* name);
    virtual void LoadPattern(const char* file, const char* name, int, int frame);
    virtual void Reset();
    virtual void Update();
    virtual void Draw();

    nw4r::math::MTX34 matrix;
};

RPBsbGlove::RPBsbGlove() {}

RPBsbGlove::~RPBsbGlove() {}

void RPBsbGlove::Load(const char* file, const char* name) {
    fn_801C1838(this, file, name, 0, 0, 0);
    fn_801C17F8(this);
}

void RPBsbGlove::LoadPattern(const char* file, const char* name, int, int frame) {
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
