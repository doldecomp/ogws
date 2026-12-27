#include <Pack/RPSports/RPGolScene/RPGolMain.h>
#include <Pack/RPSports/RPGolScene/RPGolScene.h>
#include <Pack/RPSports/RPGolScene/RPGolString.h>
#include <Pack/RPSports/RPGolScene/RPGolGlobal.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraBase.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

class RPGolCameraManager {
public:
    u8 pad[0xC];
    RPGolCameraBase* camera;
};

class RPGolConfig {
public:
    u8 pad[0x94];
    int mode;

    bool IsFirstMode(int value) const {
        bool result = true;
        if (value != 4 && value != 7) {
            result = false;
        }
        return result;
    }

    bool IsSecondMode(int value) const {
        bool result = false;
        if (value == 3 || mode == 6) {
            result = true;
        }
        return result;
    }
};

class RPGolBallManager;
class RPGolClubManager;
class RPGolSequenceManager;
class RPGolLayoutManager;
struct GolfDemoContext;

RPGolMain* lbl_804BF850;
extern RPGolCameraManager* lbl_804BF860;
extern GolfDemoContext* lbl_804BF868;
extern RPGolBallManager* lbl_804BF890;
extern RPGolConfig* lbl_804BF8C4;
extern RPGolClubManager* lbl_804BF900;
extern RPGolSequenceManager* lbl_804BF920;
extern RPGolLayoutManager* lbl_804BF948;

extern "C" void fn_801EE518(RPGolScene*, bool);
extern "C" void fn_8028F96C();
extern "C" void fn_8028F928();
extern "C" void fn_8028F424(RPGolCameraManager*);
extern "C" void fn_8028F0E8(RPGolCameraManager*);
extern "C" void fn_8028EF98(RPGolCameraManager*);
extern "C" void fn_8028EED0(RPGolCameraManager*, int);
extern "C" void fn_8028EECC(RPGolCameraManager*);
extern "C" bool fn_8028ED30(RPGolCameraManager*);
extern "C" void fn_80294008();
extern "C" void fn_80293FC4();
extern "C" void fn_80293B90(GolfDemoContext*);
extern "C" void fn_80293978(GolfDemoContext*);
extern "C" void fn_802937C8(GolfDemoContext*);
extern "C" void fn_80293764(GolfDemoContext*);
extern "C" void fn_802936A0(GolfDemoContext*, int);
extern "C" void fn_80292FA4(GolfDemoContext*);
extern "C" void fn_80292F18(GolfDemoContext*);
extern "C" void fn_80292C7C(GolfDemoContext*);
extern "C" void fn_802922F8(GolfDemoContext*);
extern "C" void fn_80295184();
extern "C" void fn_80295140();
extern "C" void fn_8029507C(TiltContext*);
extern "C" void fn_80295038(TiltContext*);
extern "C" void fn_80294A24(TiltContext*);
extern "C" void fn_802946DC(TiltContext*);
extern "C" void fn_80294564(TiltContext*);
extern "C" void fn_8029BB18();
extern "C" void fn_8029BAD4();
extern "C" void fn_8029B91C(RPGolBallManager*);
extern "C" void fn_8029B8BC(RPGolBallManager*);
extern "C" void fn_8029B7F0(RPGolBallManager*);
extern "C" void fn_8029B57C(RPGolBallManager*);
extern "C" void fn_8029B554(RPGolBallManager*, bool);
extern "C" void fn_8029B43C(RPGolBallManager*);
extern "C" void fn_8029DCC0();
extern "C" void fn_8029DC7C();
extern "C" void fn_8029D994(RPGolConfig*);
extern "C" const char* fn_8029D978();
extern "C" void fn_8029CAA8(RPGolConfig*);
extern "C" void fn_802A344C();
extern "C" void fn_802A3408();
extern "C" void fn_802A3254(ClubContext*);
extern "C" void fn_802A3178(ClubContext*);
extern "C" void fn_802A30F8(ClubContext*, int);
extern "C" void fn_802A2F14(ClubContext*);
extern "C" void fn_802A2CB4(ClubContext*);
extern "C" void fn_802A28DC(ClubContext*);
extern "C" void fn_802AA380();
extern "C" void fn_802AA33C();
extern "C" void fn_802AA044(RPGolClubManager*);
extern "C" void fn_802A9FE0(RPGolClubManager*);
extern "C" void fn_802A993C(RPGolClubManager*);
extern "C" void fn_802AAC10();
extern "C" void fn_802AABCC();
extern "C" void fn_802AD6A4();
extern "C" void fn_802AD660();
extern "C" void fn_802AC2B0(RPGolSequenceManager*);
extern "C" void fn_802AC2AC(RPGolSequenceManager*);
extern "C" void fn_802AC238(RPGolSequenceManager*);
extern "C" void fn_802BB3D4();
extern "C" void fn_802BB390();
extern "C" void fn_802BAF54(RPGolLayoutManager*, EGG::Archive*, EGG::Archive*, RPSysMessage*);
extern "C" void fn_802BAED0(RPGolLayoutManager*);
extern "C" void fn_802BAD34(RPGolLayoutManager*);
extern "C" void fn_802BAC0C(RPGolLayoutManager*, u8, RPGrpRenderer::RenderPassState);

class RPGolSoundBase : public EGG::Disposer {
public:
    RPGolSoundBase() {
        mpAudio = RPSndAudioMgr::GetInstance();
        mMode = -1;
    }
    virtual ~RPGolSoundBase() {}
    virtual void Setup(int mode);

protected:
    int mMode;
    RPSndAudioMgr* mpAudio;
};

class RPGolSound : public RPGolSoundBase {
public:
    virtual ~RPGolSound() {}
    virtual void Setup(int mode);
};

void RPGolMain::CreateInstance() {
    lbl_804BF850 = new RPGolMain();
}

void RPGolMain::DestroyInstance() {
    delete lbl_804BF850;
    lbl_804BF850 = NULL;
}

RPGolMain::~RPGolMain() {}

void RPGolSound::Setup(int mode) {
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
    params.unitDistance = 400.0f;
    mpAudio->setParam3D(&params);

    nw4r::snd::FxReverbHi::ReverbHiParam reverb;
    reverb.preDelayTime = 0.02f;
    reverb.fusedTime = 1.2f;
    reverb.coloration = 0.6f;
    reverb.damping = 0.4f;
    reverb.crossTalk = 0.1f;
    reverb.outGain = 0.7f;
    RPSndAudioMgr* audio = RPSndAudioMgr::GetInstance();
    if (nw4r::snd::SoundSystem::GetOutputMode() == nw4r::snd::OUTPUT_MODE_DPL2) {
        audio->setFxReverbHiDpl2(nw4r::snd::AUX_A,
            reinterpret_cast<nw4r::snd::FxReverbHiDpl2::ReverbHiDpl2Param*>(&reverb));
    } else {
        audio->setFxReverbHi(nw4r::snd::AUX_A, &reverb);
    }
}

void RPGolMain::Configure() {
    RPSndAudioMgr::GetInstance()->configureMiniGame(1);
    mpSound = new RPGolSound();
    mpSound->Setup(0);
    fn_802BB3D4();
    fn_80294564(lbl_804BF870);
    RPGolGlobal::CreateInstance();
    fn_8029DCC0();
    fn_802AD6A4();
    RPGolString::CreateInstance();
    RPGolResourceManager::CreateInstance();
    fn_802AAC10();
    fn_80294008();
    fn_8029BB18();
    fn_802AA380();
    fn_802A344C();
    fn_8028F96C();
    fn_80295184();
    RPGrpModelResManager::GetCurrent()->CreateResourceList(256);
}

static inline void LoadEffects() {
    void* effect = RPGolResourceManager::hasFile(
        "sports_golf.breff", RPGolResourceManager::EArchive_GameCommon);
    void* texture = RPGolResourceManager::hasFile(
        "sports_golf.breft", RPGolResourceManager::EArchive_GameCommon);
    RPSportsBaseScene::GetInstance()->GetEffectCreator()->setEffectResource(
        effect, texture);
}

void RPGolMain::LoadResource() {
    const char* archive = RPGolString::GetInstance()->FormatSlot(
        0, "glf_course_%s.carc", fn_8029D978());
    RPGolResourceManager::getGameArchive(archive);

    RPSndAudioMgr* audio = RPSndAudioMgr::GetInstance();
    audio->attachArchive("rp_Gol_sound.brsar", false, NULL);
    audio->loadGroup(0U);

    RPGolLayoutManager* layout = lbl_804BF948;
    void* data = RPSysResourceManager::GetMessageResource("sports_message.bmg");
    mpMessage = new RPSysMessage(data);
    EGG::Archive* local = RPSysResourceManager::LoadGameLocalArchive();
    fn_802BAF54(layout, local,
                RPSysResourceManager::GetInstance()->GetStaticLocalArchive(),
                mpMessage);
    fn_8029507C(lbl_804BF870);
    RPGolGlobal::GetInstance()->Update();
    fn_80293B90(lbl_804BF868);
    fn_8029B91C(lbl_804BF890);
    fn_802AA044(lbl_804BF900);
    fn_802A3254(lbl_804BF8D0);
    fn_8028EECC(lbl_804BF860);
    fn_802AC2AC(lbl_804BF920);
    fn_8029CAA8(lbl_804BF8C4);
    LoadEffects();
    fn_80295038(lbl_804BF870);
}

void RPGolMain::Reset() {
    mUnk10 = false;
    mUnk11 = false;
    fn_802BAED0(lbl_804BF948);
    fn_8029D994(lbl_804BF8C4);
    fn_802AC2B0(lbl_804BF920);
    fn_80293978(lbl_804BF868);
    fn_8029B8BC(lbl_804BF890);
    fn_802A9FE0(lbl_804BF900);
    fn_802A3178(lbl_804BF8D0);
    fn_8028EF98(lbl_804BF860);
}

void RPGolMain::ResetField() {
    fn_80293764(lbl_804BF868);
}

void RPGolMain::StartHole(int player) {
    RPGolConfig* config = lbl_804BF8C4;
    int value = config->mode;
    if (config->IsFirstMode(value) || config->IsSecondMode(value)) {
        fn_802937C8(lbl_804BF868);
    }
    fn_802A30F8(lbl_804BF8D0, player);
    fn_8029B7F0(lbl_804BF890);
    fn_8028EED0(lbl_804BF860, player);
    fn_802936A0(lbl_804BF868, player);
    fn_802A993C(lbl_804BF900);
}

void RPGolMain::Update() {
    fn_802BAD34(lbl_804BF948);
    RPGolString::GetInstance()->Reset();
    fn_80292FA4(lbl_804BF868);
    if (!mUnk10) {
        if (!fn_8028ED30(lbl_804BF860)) {
            fn_802A28DC(lbl_804BF8D0);
        }
        fn_802AC238(lbl_804BF920);
        fn_8028F424(lbl_804BF860);
        for (int i = 0; i < 4; ++i) {
            fn_8029B554(lbl_804BF890, i == 3);
        }
        fn_8029B43C(lbl_804BF890);
        fn_8028F0E8(lbl_804BF860);
        RPSndAudioMgr* audio = RPSndAudioMgr::GetInstance();
        RPGrpCamera* camera = lbl_804BF860->camera->GetCamera();
        // TAudioSound3DMgr stores its private camera count at this offset.
        s32 cameraCount;
        std::memcpy(&cameraCount, reinterpret_cast<const u8*>(audio) + 0x850,
                    sizeof(cameraCount));
        if (cameraCount > 0) {
            audio->setListenerMatrix(0, camera->GetViewMatrix());
        }
        fn_80292F18(lbl_804BF868);
        fn_80292C7C(lbl_804BF868);
        fn_802A2F14(lbl_804BF8D0);
    } else {
        fn_802AC238(lbl_804BF920);
    }
    fn_802922F8(lbl_804BF868);
    fn_8029B57C(lbl_804BF890);
    fn_802A2CB4(lbl_804BF8D0);
    fn_80294A24(lbl_804BF870);
}

void RPGolMain::Exit() {
    RPGolGlobal::DestroyInstance();
    fn_8029DC7C();
    fn_802AD660();
    RPGolString::DestroyInstance();
    RPGolResourceManager::DestroyInstance();
    fn_802AABCC();
    fn_80293FC4();
    fn_8029BAD4();
    fn_802AA33C();
    fn_802A3408();
    fn_8028F928();
    fn_80295140();
    fn_802BB390();
    for (int channel = 0; channel < WPAD_MAX_CONTROLLERS; ++channel) {
        WPADControlMotor(channel, WPAD_MOTOR_STOP);
    }
}

void RPGolMain::Draw() {
    fn_802BAC0C(lbl_804BF948, RPGrpRenderer::sCurrentViewNo,
                RPGrpRenderer::sRenderPass);
    fn_802946DC(lbl_804BF870);
}

void RPGolMain::EnableScene() {
    fn_801EE518(mpScene, true);
}

void RPGolMain::DisableScene() {
    fn_801EE518(mpScene, false);
}
