#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsCpuData.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytPlayerIntro.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytReplay.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytVsPlayer.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsSkipAButton.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>

extern "C" {
void fn_802143E8();
void fn_8021442C();
extern void* lbl_804BF760;
void fn_80214320(void*, RPSysMessage*, int);
void fn_80214318(void*);
bool fn_8018CF28(RPSysPauseMgr*, int);
void fn_801AF58C(RPGrpRenderer*, int, RPGrpScreen*);
void fn_801FAC10(RPSportsResultSequence*);
void fn_801FAC60(RPSportsResultSequence*);
void fn_801FB8D4(RPSportsResultSequence*);
void fn_801FB8D8(RPSportsResultSequence*);
void fn_801FB91C(RPSportsResultSequence*);
RPSportsResultSequence* fn_801FBA3C(void*);
void fn_801F5724(RPSportsWipeText3D*);
void fn_801F5C00(RPSportsWipeText3D*);
void fn_801F60F4(RPSportsWipeText3D*);
void fn_801F63CC(RPSportsWipeText3D*);
void fn_801F6680(RPSportsWipeText3D*, int, int, int);
void fn_801F67C8(RPSportsWipeText3D*);
RPSportsWipeText3D* fn_801F67CC(void*, u8);
void fn_801EFB68(RPSportsLytSkillGraph*);
void fn_801F062C(RPSportsLytSkillGraph*);
void fn_801F0B24(RPSportsLytSkillGraph*);
void fn_801F0E00(RPSportsLytSkillGraph*, EGG::Archive*, RPSysMessage*);
RPSportsLytSkillGraph* fn_801F1190(void*);
void fn_801F8B1C(RPSportsLytGameStart*);
void fn_801F8B34(RPSportsLytGameStart*);
void fn_801F8C2C(RPSportsLytGameStart*);
void fn_801F8C68(RPSportsLytGameStart*, EGG::Archive*, RPSysMessage*);
RPSportsLytGameStart* fn_801F8D6C(void*);
void fn_80202C08(RPSportsLytTrainingResult*);
void fn_80202D34(RPSportsLytTrainingResult*);
void fn_80202E20(RPSportsLytTrainingResult*);
void fn_80202F04(RPSportsLytTrainingResult*, EGG::Archive*, RPSysMessage*);
RPSportsLytTrainingResult* fn_802030CC(void*);
void fn_801FFEE0(RPSportsLytTrainingRanking*);
void fn_80200600(RPSportsLytTrainingRanking*);
void fn_80200A88(RPSportsLytTrainingRanking*);
void fn_80200D38(RPSportsLytTrainingRanking*, EGG::Archive*, RPSysMessage*);
RPSportsLytTrainingRanking* fn_80201194(void*);
void fn_801D1AA8(RPSportsLytABPress*);
void fn_801D1AC0(RPSportsLytABPress*);
void fn_801D21A8(RPSportsLytABPress*);
void fn_801D2204(RPSportsLytABPress*, EGG::Archive*, RPSysMessage*, bool);
void fn_801D24DC(RPSportsLytABPress*, bool);
}

namespace {
const char* sModeNames[] = {"Normal", "Training", "Physical"};
const char* sSportNames[] = {"TNS", "BSB", "BOW", "GOL", "BOX"};
}

RPSportsBaseScene* RPSportsBaseScene::spInstance;
wchar_t RPSportsBaseScene::sEmptyMessage[4];

void RPSportsBaseScene::OnConfigure() {}
void RPSportsBaseScene::Configure() {
    spInstance = this;
    ConfigureCommon();
    OnConfigure();
}

void RPSportsBaseScene::OnLoadResource() {}
void RPSportsBaseScene::LoadResource() {
    LoadCommon();
    OnLoadResource();
}

void RPSportsBaseScene::OnReset() {}
void RPSportsBaseScene::Reset() {
    ResetCommon();
    OnReset();
}

void RPSportsBaseScene::OnCalculate() {}
void RPSportsBaseScene::Calculate() {
    OnCalculate();
    CalculateCommon();
}

void RPSportsBaseScene::OnUserDraw() {}
void RPSportsBaseScene::UserDraw() {
    OnUserDraw();
    DrawCommon();
}

void RPSportsBaseScene::OnDebugDraw() {}
void RPSportsBaseScene::DebugDraw() {
    OnDebugDraw();
}

void RPSportsBaseScene::OnExit() {}
void RPSportsBaseScene::Exit() {
    OnExit();
    RPSportsPlayerMgr::DestroyInstance();
    fn_802143E8();
    spInstance = NULL;
}

void RPSportsBaseScene::ConfigureCommon() {
    mSkipEnabled = 0;
    mpSkillGraph = NULL;
    mpWipeText = NULL;
    mpGameStart = NULL;
    mpPlayerIntro = NULL;
    mpVsPlayer = NULL;
    mpSkipAButton = NULL;
    mpTrainingResult = NULL;
    mpTrainingRanking = NULL;
    mpReplay = NULL;

    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    switch (mem->GetMode()) {
    case 2: mMode = 2; break;
    case 0: mMode = 0; break;
    case 1: mMode = 1; break;
    }
    if (mMode == 2) {
        mEvent = 3;
    } else {
        switch (mem->GetCurrentEvent()) {
        case 0: mEvent = 0; break;
        case 1: mEvent = 1; break;
        case 2: mEvent = 2; break;
        }
    }
    mSport = RPSysSceneCreator::GetInstance()->getGameID(-1);
    RPGrpModelResManager::GetCurrent()->CreateResourceList(1024);
    RPSportsPlayerMgr::CreateInstance();
    RPSportsPlayerMgr::GetInstance()->SetSport(static_cast<RPSportsPlayerData::ESport>(mSport));
    RPSportsPlayerMgr::GetInstance()->CreateKokeshis();

    void* storage = ::operator new(0x114);
    if (storage) {
        storage = fn_801FBA3C(storage);
    }
    mpResultSequence = static_cast<RPSportsResultSequence*>(storage);
    const void* sports = RPSysResourceManager::GetMessageResource("sports_message.bmg");
    mpMessage = new RPSysMessage(sports, NULL);
    const void* common = RPSysResourceManager::GetMessageResource("common_message.bmg");
    mpCommonMessage = new RPSysMessage(common, NULL);
    mpCpuData = new RPSportsCpuData();
    mpCpuData->LoadResource(RPSysResourceManager::GetInstance()->GetStaticCommonArchive());
    storage = ::operator new(0xB8);
    if (storage) {
        storage = fn_801F67CC(storage, mSport);
    }
    mpWipeText = static_cast<RPSportsWipeText3D*>(storage);
    fn_801F67C8(mpWipeText);
    u16 width = EGG::Screen::GetSizeXMax();
    u16 height = EGG::Screen::GetSizeYMax();
    RPGrpScreen* screen = new RPGrpScreen(0.0f, 0.0f, width, height);
    screen->SetCanvasMode(EGG::Screen::CANVAS_CC);
    fn_801AF58C(RPGrpRenderer::GetCurrent(), 28, screen);
    RPGrpView* view = RPGrpRenderer::GetCurrent()->GetView(28);
    view->SetDrawScene(0);
    view->CreateScreenEffect();
    fn_801F6680(mpWipeText, 26, 25, 24);
    storage = ::operator new(0x2C);
    if (storage) {
        storage = fn_801F8D6C(storage);
    }
    mpGameStart = static_cast<RPSportsLytGameStart*>(storage);
    mpSkipAButton = new RPSportsSkipAButton;
    mpReplay = new RPSportsLytReplay();
    switch (mMode) {
    case 2:
        storage = ::operator new(0xA4);
        if (storage) {
            storage = fn_801F1190(storage);
        }
        mpSkillGraph = static_cast<RPSportsLytSkillGraph*>(storage);
        mpVsPlayer = new RPSportsLytVsPlayer();
        break;
    case 0:
        mpPlayerIntro = new RPSportsLytPlayerIntro();
        storage = ::operator new(0x260);
        if (storage) {
            storage = fn_802030CC(storage);
        }
        mpTrainingResult = static_cast<RPSportsLytTrainingResult*>(storage);
        storage = ::operator new(0x88);
        if (storage) {
            storage = fn_80201194(storage);
        }
        mpTrainingRanking = static_cast<RPSportsLytTrainingRanking*>(storage);
        break;
    }
    fn_8021442C();
    fn_80214320(lbl_804BF760, mpMessage, 0);
    mpABPress = static_cast<RPSportsLytABPress*>(::operator new(0x160));
    fn_801D24DC(mpABPress, true);
}

void RPSportsBaseScene::LoadCommon() {
    EGG::Archive* arc = RPSysResourceManager::GetInstance()->GetStaticLocalArchive();
    RPSportsPlayerMgr::GetInstance()->LoadResource();
    if (mpSkillGraph) {
        fn_801F0E00(mpSkillGraph, arc, mpMessage);
    }
    fn_801F63CC(mpWipeText);
    fn_801F8C68(mpGameStart, arc, mpMessage);
    if (mpPlayerIntro) {
        mpPlayerIntro->LoadResource(arc, mpMessage);
    }
    if (mpVsPlayer) {
        mpVsPlayer->LoadResource(arc, mpMessage);
    }
    mpSkipAButton->LoadResource(arc);
    if (mpTrainingResult) {
        fn_80202F04(mpTrainingResult, arc, mpMessage);
    }
    if (mpTrainingRanking) {
        fn_80200D38(mpTrainingRanking, arc, mpMessage);
    }
    mpReplay->LoadResource(arc, mpMessage);
    fn_801D2204(mpABPress, arc, mpCommonMessage, true);
}

void RPSportsBaseScene::ResetCommon() {
    switch (mMode) {
    case 0:
    case 2:
        mSkipEnabled = 1;
        break;
    case 1:
        mSkipEnabled = 0;
        break;
    }
    RPSysCoreController::disableDpdCtrlAll();
    fn_801FB91C(mpResultSequence);
    mBlur = 0;
    mBlurAlpha = 0.0f;
    fn_801F60F4(mpWipeText);
    if (mpSkillGraph) {
        fn_801F0B24(mpSkillGraph);
    }
    fn_801F8C2C(mpGameStart);
    if (mpPlayerIntro) {
        mpPlayerIntro->Reset();
    }
    if (mpVsPlayer) {
        mpVsPlayer->Reset();
    }
    mpSkipAButton->Reset();
    if (mpTrainingResult) {
        fn_80202E20(mpTrainingResult);
    }
    if (mpTrainingRanking) {
        fn_80200A88(mpTrainingRanking);
    }
    mpReplay->Reset();
    fn_801D21A8(mpABPress);
    mDrawFade = 1;
}

void RPSportsBaseScene::CalculateCommon() {
    fn_801FB8D8(mpResultSequence);
    fn_801F5C00(mpWipeText);
    fn_801F8B34(mpGameStart);
    if (mpPlayerIntro) {
        mpPlayerIntro->Calculate();
    }
    if (mpVsPlayer) {
        mpVsPlayer->Calculate();
    }
    if (mpSkillGraph) {
        fn_801F062C(mpSkillGraph);
    }
    if (mpTrainingResult) {
        fn_80202D34(mpTrainingResult);
    }
    if (mpTrainingRanking) {
        fn_80200600(mpTrainingRanking);
    }
    mpReplay->Calc();
    mpSkipAButton->Calculate();
    if (mBlur) {
        mBlurAlpha += 0.05f;
        if (mBlurAlpha > 1.0f) {
            mBlurAlpha = 1.0f;
        }
    } else {
        mBlurAlpha = 0.0f;
    }
    RPGrpRenderer::GetCurrent()->GetView(28)->GetScreenEffect()->SetBlurAlpha(255.0f * mBlurAlpha);
    fn_80214318(lbl_804BF760);
    fn_801D1AC0(mpABPress);
    mDrawFade = 0;
}

void RPSportsBaseScene::DrawCommon() {
    fn_801F5724(mpWipeText);
    switch (RPGrpRenderer::sCurrentViewNo) {
    case 28:
        switch (RPGrpRenderer::sRenderPass) {
        case RPGrpRenderer::RENDERPASS_DRAW2D:
            if (mpSkillGraph) {
                fn_801EFB68(mpSkillGraph);
            }
            fn_801F8B1C(mpGameStart);
            if (mpPlayerIntro) {
                mpPlayerIntro->Draw();
            }
            if (mpVsPlayer) {
                mpVsPlayer->Draw();
            }
            mpSkipAButton->Draw();
            if (mpTrainingResult) {
                fn_80202C08(mpTrainingResult);
            }
            if (mpTrainingRanking) {
                fn_801FFEE0(mpTrainingRanking);
            }
            mpReplay->Draw();
            fn_801FB8D4(mpResultSequence);
            fn_801D1AA8(mpABPress);
            break;
        case RPGrpRenderer::RENDERPASS_DRAW:
            if (mDrawFade) {
                RPGrpRenderer::GetCurrentScreen()->FillBufferGX(1, getFadeColor(), 0);
            }
            break;
        }
        break;
    }
}

void RPSportsBaseScene::StartResult() {
    fn_801FAC60(mpResultSequence);
}

extern "C" void fn_801EE838(RPSportsBaseScene* scene) {
    fn_801FAC10(scene->GetResultSequence());
}

bool RPSportsBaseScene::CheckSkip() {
    int count = RPSportsPlayerMgr::GetInstance()->GetPlayerNum();
    while (--count >= 0) {
        int channel = RPSportsPlayerMgr::GetInstance()->GetChannel(count);
        if (CheckSkip(channel)) {
            return true;
        }
    }
    return false;
}

bool RPSportsBaseScene::CheckSkip(int channel) {
    bool pressed = !fn_8018CF28(RPSysPauseMgr::GetInstance(), channel)
        ? false
        : EGG::CoreControllerMgr::instance()->getNthController(channel)->downTrigger(0x1000);
    if (pressed) {
        RPSndAudioMgr::GetInstance()->startSystemSeWithRemote("SE_TR_Common_Sports_DemoSkipButton", 1 << channel);
        RPSndAudioMgr::GetInstance()->startSystemSeWithRemote("SE_TR_Common_Sports_DemoSkipButton_TVSP", 15);
        return true;
    }
    return false;
}

extern "C" void fn_801EE518(RPSportsBaseScene* scene, bool enable) {
    scene->SetSkipEnabled(enable);
}

extern "C" void fn_801EE3C8(RPSportsBaseScene*) {
    s32 player = RPSportsPlayerMgr::GetInstance()->GetCurrentPlayer();
    s32 channel = RPSportsPlayerMgr::GetInstance()->GetChannel(player);
    RPSndAudioMgr::GetInstance()->startSystemSeWithRemote("SE_TR_Common_Jyunban", 1 << channel);
    RPSndAudioMgr::GetInstance()->startSystemSeWithRemote("SE_TR_Common_Jyunban_TVSP", 15);
}
