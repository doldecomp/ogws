#include <Pack/RPSports/RPSportsCommon/RPSportsPackBootScene/RPSportsPackBootScene.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

extern "C" {
void fn_801AF58C(RPGrpRenderer*, int, RPGrpScreen*);
void fn_801AF454(RPGrpRenderer*);
void fn_801B0004(u8, u8, u8);
void fn_801832C8(RPSysSystem*);
void fn_8018D418(RPSysPauseMgr*);
extern u8 lbl_80355280[];
}

namespace {
bool sFirstBoot = true;
}

RPSportsPackBootScene::~RPSportsPackBootScene() {}

void RPSportsPackBootScene::Configure() {
    RPGrpRenderer* renderer = RPGrpRenderer::GetCurrent();
    RPGrpScreen* screen = new RPGrpScreen();
    screen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    fn_801AF58C(renderer, 1, screen);
    fn_801AF454(renderer);

    mState = WaitForDisplay;
    mTimer = 0;
    mpLocal = RPSysProjectLocal::GetInstance();
    mpLayout = NULL;
    mpAnimation = NULL;

    int size = EGG::Decomp::getExpandSize(lbl_80355280);
    u8* data = new (32) u8[size];
    EGG::Decomp::decode(lbl_80355280, data);
    DCFlushRange(data, size);
    EGG::Archive* archive = EGG::Archive::mount(data, NULL);
    void* strap = archive->getFile("strap.arc", NULL);
    RPSysLytResAccessor* accessor = RPSysLytResAccessor::create();
    accessor->mountArchive(strap);

    const char* layout = "strap_00_U.brlyt";
    const char* animation = "strap_00_U.brlan";
    switch (mpLocal->getRegion()) {
    case RPSysProjectLocal::ERegion_NTSC_J:
        layout = "strap_00_J.brlyt";
        animation = "strap_00_J.brlan";
        break;
    case RPSysProjectLocal::ERegion_NTSC_U:
        switch (mpLocal->getLanguage()) {
        case RPSysProjectLocal::EArea_France:
            layout = "strap_00_F.brlyt";
            animation = "strap_00_F.brlan";
            break;
        case RPSysProjectLocal::EArea_Spain:
            layout = "strap_00_S_US.brlyt";
            animation = "strap_00_S_US.brlan";
            break;
        default:
            layout = "strap_00_U.brlyt";
            animation = "strap_00_U.brlan";
            break;
        }
        break;
    case RPSysProjectLocal::ERegion_PAL:
        switch (mpLocal->getLanguage()) {
        case RPSysProjectLocal::EArea_France:
            layout = "strap_00_F.brlyt";
            animation = "strap_00_F.brlan";
            break;
        case RPSysProjectLocal::EArea_Germany:
            layout = "strap_00_G.brlyt";
            animation = "strap_00_G.brlan";
            break;
        case RPSysProjectLocal::EArea_Italy:
            layout = "strap_00_I.brlyt";
            animation = "strap_00_I.brlan";
            break;
        case RPSysProjectLocal::EArea_Spain:
            layout = "strap_00_S.brlyt";
            animation = "strap_00_S.brlan";
            break;
        case RPSysProjectLocal::EArea_Netherlands:
            layout = "strap_00_D.brlyt";
            animation = "strap_00_D.brlan";
            break;
        default:
            layout = "strap_00_E.brlyt";
            animation = "strap_00_E.brlan";
            break;
        }
        break;
    }

    mpLayout = RPSysLayout::create(NULL, accessor, layout);
    mpAnimation = mpLayout->createAnmObj(NULL, accessor, animation);
    mpLayout->bindAnmObj(mpAnimation);
    mpAnimation->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
    mpAnimation->stop();
    if (sFirstBoot) {
        setTaskAsync();
    }
}

void RPSportsPackBootScene::LoadResource() {
    if (mpLocal->getPackType() == RPSysSceneCreator::cPackType_HealthPack) {
        RPSndAudioMgr::GetInstance()->attachArchive("rp_Health_sound.brsar", true);
    }
}

void RPSportsPackBootScene::Reset() {
    fn_801B0004(255, 255, 255);
    setFadeFrame(30);
    if (mpLocal->getPackType() == RPSysSceneCreator::cPackType_HealthPack) {
        setFadeColor(nw4r::ut::Color(0x000000FF));
        RPSysHomeMenuMgr::GetInstance()->disable(true);
    } else {
        setFadeColor(nw4r::ut::Color(0xFFFFFFFF));
    }
    mState = WaitForDisplay;
    mTimer = 0;
    if (mpLayout) {
        mpLayout->reset();
    }
}

void RPSportsPackBootScene::CheckInput() {
    bool ready = sFirstBoot ? isTaskAsyncFinish() : true;
    if (mTimer < 1200) {
        ++mTimer;
    }
    if (ready) {
        bool advance = false;
        for (int i = 0; i < 4; ++i) {
            if (EGG::CoreControllerMgr::instance()->getNthController(i)
                    ->downTrigger(0x1F1F)) {
                advance = true;
                break;
            }
        }
        if (mTimer >= 1200) {
            advance = true;
        }
        if (advance) {
            s32 scene = RPSysSystem::GetInstance()->getBootScene();
            if (RPSysSceneCreator::GetInstance()->changeSceneAfterFade(scene, false)) {
                mState = Leaving;
                mTimer = 0;
            }
        }
    }
}

void RPSportsPackBootScene::Calculate() {
    if (mpLayout) {
        mpLayout->calc();
    }
    switch (mState) {
    case WaitForDisplay:
        if (isSceneDisplay()) {
            mState = Delay;
            mTimer = 0;
            setFadeColor(nw4r::ut::Color(0xFFFFFFFF));
            mpAnimation->play();
        }
        break;
    case Delay:
        if (++mTimer >= 60) {
            mState = WaitForInput;
            mTimer = 0;
        }
        break;
    case WaitForInput:
        CheckInput();
        break;
    case Leaving:
        sFirstBoot = false;
        break;
    }
}

void RPSportsPackBootScene::UserDraw() {
    if (RPGrpRenderer::sCurrentViewNo == 1 &&
        RPGrpRenderer::sRenderPass == RPGrpRenderer::RENDERPASS_DRAW2D) {
        switch (RPSysProjectLocal::GetInstance()->getPackType()) {
        case RPSysSceneCreator::cPackType_SportsPack:
        case RPSysSceneCreator::cPackType_PartyPack:
            if (mpLayout) {
                mpLayout->draw();
            }
            break;
        default:
            RPSysTextWriter::GetInstance()->Begin();
            RPSysTextWriter::GetInstance()->SetDrawFlag(0);
            RPSysTextWriter::GetInstance()->SetScale(1.5f, 1.5f);
            RPSysTextWriter::GetInstance()->SetTextColor(nw4r::ut::Color(0x000000FF));
            RPSysTextWriter::GetInstance()->PrintfZeroCenter(-0.4f, 0.0f,
                                                            "ストラップ警告画面");
            RPSysTextWriter::GetInstance()->End();
            break;
        }
    }
}

void RPSportsPackBootScene::Exit() {
    fn_801B0004(0, 0, 0);
    if (mpLocal->getPackType() != RPSysSceneCreator::cPackType_HealthPack) {
        RPSysCoreControllerMgr::GetInstance()->setSearchType(
            RPSysCoreControllerMgr::cSearchType_Address);
    }
}

void RPSportsPackBootScene::taskAsync() {
    RPSysResourceManager* resources = RPSysResourceManager::GetInstance();
    resources->LoadStaticArchives();
    fn_801832C8(RPSysSystem::GetInstance());
    RPSysMessageWinMgr::GetInstance()->createMessageWindow();
    RPSysSystemWinMgr::GetInstance()->createSystemWindow();
    RPSysKokeshiManager::GetInstance()->LoadStaticResource();
    RPSysEffectMgr::GetInstance()->LoadResource();
    fn_8018D418(RPSysPauseMgr::GetInstance());
    RPSysHomeMenuMgr::GetInstance()->initHomeButtonInfo();
    RPSysSaveDataMgr::GetInstance()->initBanner();
    resources->LoadCacheArchives();
}
