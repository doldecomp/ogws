#include <Pack/RPSports/RPBsbScene/RPBsbSequenceManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRemote.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

class RPBsbField {
public:
    RPBsbField();
    virtual ~RPBsbField();
    virtual void VF_0xC();
    virtual void Init();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void Load();
    virtual void Reset();
    virtual void Update();
    virtual void UpdateScene();
    virtual void Draw();
    u8 unk_0x4[0x80];
};

struct RPBsbSequenceArgs {
    RPBsbField* field;
    RPBsbRemote* remotes;
    u8 unk_0x8[8];
    int mode;
};

class RPBsbSequenceBase : public RPBsbStateMachine {
public:
    virtual void Create(RPBsbSequenceArgs*);
    virtual void Load();
    virtual void Reset();
    virtual int Update(f32);
    virtual void UpdateScene();
    virtual void SysDraw();
    virtual void DrawBefore();
    virtual void DrawOpaque();
    virtual void DrawTranslucent();
    virtual void DrawShadow();
    virtual void VF_0x40();
    virtual void DrawExtra();
    virtual void Stop();
    virtual int GetScore();
    virtual void Finish();
    u8 unk_0x2C[0x140 - 0x2C];
    void* context;
};

class RPBsbSequenceVs : public RPBsbSequenceBase {
public:
    RPBsbSequenceVs();
    u8 unk_0x144[0x2C0 - 0x144];
};
class RPBsbSequenceHomerun : public RPBsbSequenceBase {
public:
    RPBsbSequenceHomerun();
    u8 unk_0x144[0x238 - 0x144];
};
class RPBsbSequenceRenzoku : public RPBsbSequenceBase {
public:
    RPBsbSequenceRenzoku();
    u8 unk_0x144[0x1E8 - 0x144];
};
class RPBsbSequenceUchiwake : public RPBsbSequenceBase {
public:
    RPBsbSequenceUchiwake();
    u8 unk_0x144[0x290 - 0x144];
};

class RPBsbSequenceLight {
public:
    explicit RPBsbSequenceLight(int);
    u8 unk_0x0[8];
    u8* mode;
    u8 unk_0xC[0x54 - 0xC];
};

extern "C" u8 lbl_804A4830[0x18];
extern void* lbl_804BF694;
extern "C" void fn_801C1DCC(RPBsbSequenceLight*, const nw4r::math::VEC3*);
extern "C" void fn_801C1D04(RPBsbSequenceLight*);
extern "C" void fn_801C2368(RPBsbSequenceLight*);
extern "C" void fn_801C2510(RPBsbSequenceLight*);
extern "C" void fn_801C4914(RPBsbStateMachine*);
extern "C" void fn_801C48F4(RPBsbStateMachine*, RPBsbSequenceState*);
extern "C" void fn_801EE838(RPSportsBaseScene*);

static nw4r::math::VEC3 sLight(1200.0f, 1800.0f, 1700.0f);

void RPBsbSequenceManager::VF_0xC() {}
void RPBsbSequenceState::Update() { (mpOwner->*mUpdate)(this); }
void RPBsbSequenceState::Enter() { (mpOwner->*mEnter)(this); }
RPBsbSequenceState::~RPBsbSequenceState() {}

RPBsbSequenceManager::RPBsbSequenceManager()
    : mSpeed(1.0f), mpRemotes(NULL), mpSequence(NULL), mpField(NULL), mpLight(NULL) {
    mPlay.Set(this, &RPBsbSequenceManager::BeginPlay, &RPBsbSequenceManager::UpdatePlay);
    mResult.Set(this, &RPBsbSequenceManager::BeginResult, &RPBsbSequenceManager::UpdateResult);
}

RPBsbSequenceManager::~RPBsbSequenceManager() {}

void RPBsbSequenceManager::Create(RPBsbSequenceArgs* args) {
    mpRemotes = new RPBsbRemote[2];
    for (int i = 0; i < 2; ++i) {
        mpRemotes[i].SetChannel(RPSportsPlayerMgr::GetInstance()->GetChannel(i));
    }
    mpField = new RPBsbField();
    mpField->Init();
    args->remotes = mpRemotes;
    args->field = mpField;
    switch (args->mode) {
    case 0: mpSequence = new RPBsbSequenceVs(); break;
    case 1: mpSequence = new RPBsbSequenceHomerun(); break;
    case 2: mpSequence = new RPBsbSequenceRenzoku(); break;
    case 3: mpSequence = new RPBsbSequenceUchiwake(); break;
    default: mpSequence = new RPBsbSequenceHomerun(); break;
    }
    mpSequence->Create(args);
    mpSequence->context = lbl_804BF694;
}

void RPBsbSequenceManager::VF_0x10() {
    mpField->Load();
    mpSequence->Load();
    mpLight = new RPBsbSequenceLight(2);
    fn_801C2510(mpLight);
    *mpLight->mode = 2;
    nw4r::math::VEC3 normalized;
    nw4r::math::VEC3 light(1200.0f, 1800.0f, 1700.0f);
    PSVECNormalize(light, normalized);
}

void RPBsbSequenceManager::Reset() {
    mpField->Reset();
    mpSequence->Reset();
    fn_801C2368(mpLight);
    for (int i = 0; i < 2; ++i) {
        mpRemotes[i].Reset();
    }
    fn_801C4914(this);
}

int RPBsbSequenceManager::Update() {
    Tick();
    return 0;
}

int RPBsbSequenceManager::VF_0x1C() {
    u8 view = RPGrpRenderer::sCurrentViewNo;
    if (view == lbl_804A4830[0x10] || view == lbl_804A4830[0x11]) {
        switch (RPGrpRenderer::sRenderPass) {
        case RPGrpRenderer::RENDERPASS_SYSDRAW: mpSequence->SysDraw(); break;
        case RPGrpRenderer::RENDERPASS_DRAWBEFORE: mpSequence->DrawBefore(); break;
        case RPGrpRenderer::RENDERPASS_DRAW:
            if (view == lbl_804A4830[0x11]) {
                mpField->Draw();
            }
            break;
        case RPGrpRenderer::RENDERPASS_3DOPA: mpSequence->DrawOpaque(); break;
        case RPGrpRenderer::RENDERPASS_3DXLU: mpSequence->DrawTranslucent(); break;
        case RPGrpRenderer::RENDERPASS_SV: mpSequence->DrawShadow(); break;
        }
    }
    fn_801C1D04(mpLight);
    return 0;
}

int RPBsbSequenceManager::VF_0x20() {
    u8 view = RPGrpRenderer::sCurrentViewNo;
    if (view != lbl_804A4830[0x12] &&
        (view == lbl_804A4830[0x10] || view == lbl_804A4830[0x11]) &&
        RPGrpRenderer::sRenderPass == RPGrpRenderer::RENDERPASS_3DOPA) {
        mpSequence->DrawExtra();
    }
    return 0;
}

void RPBsbSequenceManager::Stop() {
    mpSequence->Stop();
    RPUtlObjBase::Stop();
}

void RPBsbSequenceManager::Begin() {
    fn_801C48F4(this, &mPlay);
}

void RPBsbSequenceManager::BeginPlay(RPBsbSequenceState*) {}

inline void RPBsbSequenceManager::UpdateScene() {
    mpSequence->UpdateScene();
    mpField->UpdateScene();
    fn_801C1DCC(mpLight, &sLight);
}

void RPBsbSequenceManager::UpdatePlay(RPBsbSequenceState*) {
    f32 speed = mSpeed;
    for (int i = 0; i < 2; ++i) {
        mpRemotes[i].Update();
    }
    int done = mpSequence->Update(speed);
    mpField->Update();
    if (done) {
        fn_801C48F4(this, &mResult);
    }
    UpdateScene();
}

void RPBsbSequenceManager::BeginResult(RPBsbSequenceState*) {
    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    switch (mem->GetMode()) {
    case 2:
        RPSysSceneCreator::GetInstance()->changeSceneAfterFade(
            RPSysSceneCreator::cSceneID_RPSportsPackTitleScene, false);
        break;
    case 0:
        mpSequence->Finish();
        fn_801EE838(RPSportsBaseScene::GetInstance());
        break;
    case 1:
        int score = mpSequence->GetScore();
        mem->SetCurrentScore(score);
        mem->NextScene();
        break;
    }
}

void RPBsbSequenceManager::UpdateResult(RPBsbSequenceState*) {
    UpdateScene();
}
