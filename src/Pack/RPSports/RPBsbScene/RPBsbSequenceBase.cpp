#include <Pack/RPSports/RPBsbScene/RPBsbSequenceBase.h>
#include <Pack/RPSports/RPBsbScene/RPBsbFeet2D.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTrainingBall.h>
#include <Pack/RPSports/RPBsbScene/RPBsbPitcher.h>
#include <Pack/RPSports/RPBsbScene/RPBsbSoundActor.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>

extern "C" {
extern u8 lbl_804A4830[0x18];
void fn_801BFD48(RPUtlObjBase*, u32, int);
void fn_8025307C(RPBsbTrainingBall*);
}

class RPBsbNotice : public RPUtlObjBase {
public:
    virtual ~RPBsbNotice();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x1C();
    virtual void Stop();
    void Show();
    void Hide();
private:
    RPUtlObjBase* mpLayout;
    int mState;
};

RPBsbNotice::~RPBsbNotice() {}

void RPBsbNotice::VF_0xC() { mpLayout->VF_0xC(); }

void RPBsbNotice::VF_0x10() { mpLayout->VF_0x10(); }

void RPBsbNotice::Reset() {
    mpLayout->Update();
    mState = 0;
}

int RPBsbNotice::VF_0x1C() {
    if (lbl_804A4830[0x14] == RPGrpRenderer::sCurrentViewNo &&
        RPGrpRenderer::sRenderPass == RPGrpRenderer::RENDERPASS_DRAW2D && mpLayout) {
        mpLayout->VF_0x1C();
    }
    return 0;
}

void RPBsbNotice::Stop() { mpLayout->Stop(); }

void RPBsbNotice::Show() {
    fn_801BFD48(this, 0x4000, 0);
    if (mState == 0) {
        mState = 1;
    }
}

void RPBsbNotice::Hide() {
    if (mState == 2) {
        mState = 3;
    }
}

class RPBsbMessage : public RPUtlObjBase {
public:
    virtual ~RPBsbMessage();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x1C();
    virtual void Stop();
private:
    RPUtlObjBase* mpLayout;
    int mState;
};

RPBsbMessage::~RPBsbMessage() {}

void RPBsbMessage::VF_0xC() { mpLayout->VF_0xC(); }

void RPBsbMessage::VF_0x10() { mpLayout->VF_0x10(); }

void RPBsbMessage::Reset() {
    mpLayout->Update();
    mState = 0;
}

int RPBsbMessage::VF_0x1C() {
    if (lbl_804A4830[0x14] == RPGrpRenderer::sCurrentViewNo &&
        RPGrpRenderer::sRenderPass == RPGrpRenderer::RENDERPASS_DRAW2D && mpLayout) {
        mpLayout->VF_0x1C();
    }
    return 0;
}

void RPBsbMessage::Stop() { mpLayout->Stop(); }

int RPBsbSequenceBase::Update(f32) { return 0; }

void RPBsbSequenceBase::UpdateScene() {}

void RPBsbSequenceBase::SysDraw() {}

void RPBsbSequenceBase::DrawBefore() {}

void RPBsbSequenceBase::DrawOpaque() {
    if (mpPitcher) {
        mpPitcher->VF_8025889C();
    }
}

void RPBsbSequenceBase::DrawTranslucent() {}

void RPBsbSequenceBase::DrawShadow() { fn_8025307C(mpBall); }

void RPBsbSequenceBase::VF_0x40() {}

void RPBsbSequenceBase::DrawExtra() {}

void RPBsbSequenceBase::VF_0x6C() {
    mStage = 0;
    mTimer = 0.0f;
}

void RPBsbSequenceBase::BeginPlay(void*) {}

void RPBsbSequenceBase::UpdatePlay(void*) {}

void RPBsbSequenceBase::BeginResult(void*) {}

void RPBsbSequenceBase::UpdateResult(void*) {}

void RPBsbSequenceBase::VF_0x84() {}

void RPBsbSequenceBase::VF_0x88() {}

void RPBsbSequenceBase::PlaySound(int id) { mpSound->Play(id); }

void RPBsbSequenceBase::PlayFanfare(u32 id) {
    RPSndAudioMgr::GetInstance()->startFanfare(id);
}

void RPBsbSequenceBase::PlayResultSound(int result) {
    if (result == 0) {
        mpSound->Play(0x54);
        RPSndAudioMgr::GetInstance()->startFanfare(0x4A);
    } else {
        mpSound->Play(0x5F);
        RPSndAudioMgr::GetInstance()->startFanfare(0x4B);
    }
}

void RPBsbSequenceBase::PlayHitSound(int type) {
    switch (type) {
    case 1: mpSound->Play(0x55); break;
    case 2: mpSound->Play(0x5B); break;
    case 3: mpSound->Play(0x5C); break;
    }
}

RPBsbSequenceBase::~RPBsbSequenceBase() {}

class RPBsbSequencePhase {
public:
    typedef void (RPBsbSequenceBase::*Action)(void*);
    virtual ~RPBsbSequencePhase();
    virtual void Enter();
    virtual void Update();

private:
    RPBsbSequenceBase* mpSequence;
    Action mEnter;
    Action mUpdate;
};

RPBsbSequencePhase::~RPBsbSequencePhase() {}

void RPBsbSequencePhase::Enter() { (mpSequence->*mEnter)(this); }

void RPBsbSequencePhase::Update() { (mpSequence->*mUpdate)(this); }

RPBsbReplay::~RPBsbReplay() {}

void RPBsbReplay::Reset() {
    mState = 0;
    mTimer = 0.0f;
}

void RPBsbReplay::Cancel() { mState = 0; }

void RPBsbReplay::Begin(void* batter, RPBsbTrainingBall* ball, void* pitch) {
    mpBatter = batter;
    mpBall = ball;
    mState = 1;
    mpPitch = pitch;
    fn_801BFD48(this, 0x4000, 0);
}

struct RPBsbCameraTargets {
    RPBsbPitcher* pitcher;
    RPBsbTrainingBatter* batter;
    RPBsbTrainingBall* ball;
    u8 unkC[0x14];
    int index;
};

void RPBsbSequenceBase::UpdateCamera(void* args) {
    RPBsbCameraTargets* targets = static_cast<RPBsbCameraTargets*>(args);
    targets->pitcher = mpPitcher;
    targets->batter = mpBatter;
    targets->ball = mpBall;
    targets->index = -1;
}

extern "C" {
extern f32 lbl_804BE340;
extern f32 lbl_804BE354;
int fn_801BFD0C(const RPUtlObjBase*);
void fn_801BFD20(RPUtlObjBase*);
void fn_8028DAC4(RPUtlObjBase*, int, int);
void fn_8028D9E8(RPUtlObjBase*, int);
}

void RPBsbSequenceBase::UpdateClock(f32 step) {
    mClock += step;
    if (mClock > lbl_804BE340) {
        mClock = 0.0f;
    }
}

bool RPBsbSequenceBase::IsBelowField(const nw4r::math::VEC3* pos) {
    return pos->y < lbl_804BE354;
}

f32 RPBsbSequenceBase::GetDistanceScale() { return 0.125f; }

void RPBsbSequenceBase::ShowDistance(RPBsbFeet2D* feet, RPBsbTrainingBall* ball) {
    if (feet && !fn_801BFD0C(feet) && ball->data->distance > 30.0f) {
        feet->Show();
    }
}

struct RPBsbNoticeLayout : RPUtlObjBase {
    u8 unk14[0x10];
    bool active;
};

int RPBsbNotice::Update() {
    mpLayout->VF_0x20();
    switch (mState) {
    case 0: break;
    case 1:
        fn_8028DAC4(mpLayout, 0, -1);
        mState = 2;
        break;
    case 2: break;
    case 3:
        fn_8028D9E8(mpLayout, 0);
        mState = 4;
        break;
    case 4:
        if (!static_cast<RPBsbNoticeLayout*>(mpLayout)->active) {
            mState = 0;
            fn_801BFD20(this);
        }
        break;
    }
    return 0;
}
