#include <Pack/RPSports/RPBsbScene/RPBsbDrawManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsbScene.h>
#include <Pack/RPSports/RPBsbScene/RPBsbObjectBase.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsSoundBase.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPUtility/RPUtlShadowDrawer.h>

class RPBsbMain : public RPUtlObjBase {
public:
    RPBsbMain();

private:
    u8 mUnk14[0x34 - 0x14];
};

class RPUtlResourceManager;
extern "C" {
extern RPUtlResourceManager* lbl_804BF698;
extern RPUtlShadowDrawer lbl_804A4508;
void fn_801C1710();
void fn_801C16CC();
void fn_801C1654(RPUtlResourceManager*);
void fn_801C161C(RPUtlResourceManager*);
void* fn_801C15D4(RPUtlResourceManager*, const char*, int);
void fn_801BFD44(RPUtlObjBase*, const char*);
void fn_801BFD48(RPUtlObjBase*, u32, int);
void fn_801BFD00(RPBsbScene*, RPUtlObjBase*);
void fn_801BFCB0(const CameraSetup*);
void fn_801BFC5C();
void fn_801BFBA8();
void fn_801BFB4C();
void fn_801BFAF0();
void fn_801BFAE4();
}

namespace {
struct SceneNames {
    char effects[sizeof("effect/sports_baseball.breff")];
    char textures[sizeof("effect/sports_baseball.breft")];
    char archive[sizeof("rp_Bsb_sound.brsar")];
    char root[sizeof("root ( RPBsbScene )")];
};

const SceneNames sNames = {
    "effect/sports_baseball.breff",
    "effect/sports_baseball.breft",
    "rp_Bsb_sound.brsar",
    "root ( RPBsbScene )",
};
const char* sEffects = sNames.effects;
const char* sTextures = sNames.textures;
}

class RPBsbSound : public RPGolSoundBase {
public:
    virtual ~RPBsbSound() {}
    virtual void Setup(int mode);
};

void RPBsbSound::Setup(int mode) {
    switch (mode) {
    case 0:
        break;
    default:
        return;
    }

    EGG::TAudioSound3DMgr<4>::TAudioSound3DMgrArg params;
    params.maxPrioReduction = 32;
    params.interiorSize = 1000.0f;
    params.maxVolumeDistance = 100.0f;
    params.unitDistance = 440.0f;
    mpAudio->setParam3D(&params);

    RPSndAudioMgr* audio;
    const nw4r::snd::FxReverbHi::ReverbHiParam* reverb =
        EGG::AudioFxMgr::getDefaultFxReverbHi();
    audio = mpAudio;
    if (nw4r::snd::SoundSystem::GetOutputMode() == nw4r::snd::OUTPUT_MODE_DPL2) {
        audio->setFxReverbHiDpl2(nw4r::snd::AUX_A,
            reinterpret_cast<const nw4r::snd::FxReverbHiDpl2::ReverbHiDpl2Param*>(reverb));
    } else {
        audio->setFxReverbHi(nw4r::snd::AUX_A, reverb);
    }
    EGG::AudioFxMgr& fx = *mpAudio;
    fx.setFxChorus(nw4r::snd::AUX_B, EGG::AudioFxMgr::getDefaultFxChorus());
}

void RPBsbScene::OnConfigure() {
    RPBsbDrawManager::Create();
    lbl_804BF840->VF_0xC();
    mpRoot = new RPUtlObjBase();
    fn_801BFD44(mpRoot, sNames.root);
    mpMain = new RPBsbMain();
    mpMain->VF_0xC();
    fn_801C1710();
    RPSndAudioMgr::GetInstance()->configureMiniGame(1);
    mpSound = new RPBsbSound();
    mpSound->Setup(0);
}

void RPBsbScene::OnLoadResource() {
    RPUtlResourceManager* resources = lbl_804BF698;
    fn_801C1654(resources);
    fn_801C161C(resources);
    RPSndAudioMgr::GetInstance()->attachArchive(sNames.archive, false, NULL);
    RPSndAudioMgr::GetInstance()->loadGroup(0U);
    lbl_804BF840->VF_0x10();
    mpMain->VF_0x10();
    GetEffectCreator()->setEffectResource(fn_801C15D4(resources, sEffects, 0),
                                          fn_801C15D4(resources, sTextures, 0));
}

void RPBsbScene::OnReset() {
    fn_801BFD00(this, mpRoot);
    RPBsbDrawManager* draw = lbl_804BF840;
    CameraSetup setup;
    RPBsbDrawManager::GetCameraSetup(setup, draw);
    fn_801BFCB0(&setup);
    fn_801BFC5C();
    mpMain->Reset();
    fn_801BFD48(mpMain, 0x4000, 0);
    draw->Reset();
    fn_801BFD48(&static_cast<RPUtlObjBase&>(*draw), 0x3FFD, 0);
}

extern char lbl_803C38A0[]; // cam_num<mCameraCount
extern char lbl_803C38B8[]; // eggAudio3DMgr.h

// Mirror the listener setter's assertion while using the same count that
// selected this camera. Both checks share one load in the original code.
static inline void SetListenerMatrix(RPSndAudioMgr* audio, int index, s32 count,
                                     const nw4r::math::MTX34& view) {
    if (!(index < count)) {
        system_halt(lbl_803C38B8, 107, lbl_803C38A0);
    }
    audio->getSound3DListener(index).SetMatrix(view);
}

static inline void UpdateListener(int index, RPGrpCamera* camera) {
    RPSndAudioMgr* audio = RPSndAudioMgr::GetInstance();
    // Camera count is private in TAudioSound3DMgr.
    s32 cameraCount = *reinterpret_cast<const s32*>(
        reinterpret_cast<const u8*>(audio) + 0x850);
    if (cameraCount > index) {
        SetListenerMatrix(audio, index, cameraCount, camera->GetViewMatrix());
    }
}

void RPBsbScene::OnCalculate() {
    fn_801BFBA8();
    RPBsbDrawManager* draw = lbl_804BF840;
    UpdateListener(0, draw->mpCameras[0]);
    UpdateListener(1, draw->mpCameras[1]);
}

void RPBsbScene::OnUserDraw() {
    lbl_804A4508.initMtx();
    fn_801BFB4C();
}

void RPBsbScene::OnDebugDraw() {
    lbl_804A4508.initMtx();
    fn_801BFAF0();
}

void RPBsbScene::OnExit() {
    RPSndAudioMgr::GetInstance()->changeScene();
    mpMain->Stop();
    lbl_804BF840->Stop();
    RPBsbDrawManager::Destroy();
    fn_801C16CC();
    fn_801BFAE4();
}
