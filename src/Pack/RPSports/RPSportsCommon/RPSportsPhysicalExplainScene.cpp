#include <Pack/RPSports/RPSportsCommon/RPSportsPhysicalExplainScene/RPSportsPhysicalExplainScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsRenderUtility.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>

class RPSportsMenuBgModel {
public:
    RPSportsMenuBgModel(u8, u8, u16);
    void calcView();
    void initCamera();
    void createData(EGG::Archive*);
    u8 data[0x28];
};

class RPSportsLytPhysicalExplain {
public:
    virtual void Configure();
    virtual void Load(EGG::Archive*, EGG::Archive*);
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();
    virtual void Exit();
    u8 data[0x78 - 4];
};

extern "C" {
void fn_801AF58C(RPGrpRenderer*, int, RPGrpScreen*);
void fn_801AF454(RPGrpRenderer*);
void fn_80206030(RPSportsLytPhysicalExplain*, int);
void fn_80205E98(RPSportsLytPhysicalExplain*, int);
int fn_80205E84(RPSportsLytPhysicalExplain*);
void fn_80205D10(RPSportsLytPhysicalExplain*);
}

namespace {
struct SceneNames {
    char tennis[sizeof("STRM_Measurement_Tns")];
    char baseball[sizeof("STRM_Measurement_Bsb")];
    char bowling[sizeof("STRM_Measurement_Bow")];
    char golf[sizeof("STRM_Measurement_Gol")];
    char boxing[sizeof("STRM_Measurement_Box")];
    char start[sizeof("STRM_Measurement_Start")];
    char archive[sizeof("menuCommon.arc")];
    char layout[sizeof("menuBg_00.brlyt")];
};

const SceneNames sNames = {
    "STRM_Measurement_Tns", "STRM_Measurement_Bsb", "STRM_Measurement_Bow",
    "STRM_Measurement_Gol", "STRM_Measurement_Box", "STRM_Measurement_Start",
    "menuCommon.arc", "menuBg_00.brlyt",
};
} // namespace

RPSportsPhysicalExplainScene::~RPSportsPhysicalExplainScene() {}

void RPSportsPhysicalExplainScene::Configure() {
    RPGrpRenderer* renderer = RPGrpRenderer::GetCurrent();
    RPGrpModelResManager::GetCurrent()->CreateResourceList(256);
    RPGrpModelManager::GetCurrent()->CreateScene(0, 0, 1, NULL, NULL);
    mpScreen = new RPGrpScreen();
    mpScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    fn_801AF58C(renderer, 1, mpScreen);
    mpExplain = new RPSportsLytPhysicalExplain();
    mpExplain->Configure();
    mpBackground = new RPSportsMenuBgModel(0, 0, 1);
    fn_801AF454(renderer);
    mRound = RPSportsStaticMem::GetInstance()->BeginRound();
}

void RPSportsPhysicalExplainScene::LoadResource() {
    EGG::Archive* local = RPSysResourceManager::LoadGameLocalArchive();
    mpExplain->Load(local, RPSysResourceManager::GetInstance()->GetStaticLocalArchive());
    mpBackground->createData(NULL);
    RPSysLytResAccessor* accessor = RPSysLytResAccessor::create(NULL);
    accessor->mountArchive(RPSysResourceManager::GetFileFromArchive(local, sNames.archive));
    mpLayout = RPSysLayout::create(NULL, accessor, sNames.layout);
}

void RPSportsPhysicalExplainScene::Reset() {
    mpExplain->Reset();
    mpBackground->initCamera();
    int index = GetExplanationIndex();
    fn_80206030(mpExplain, mRound - 1);
    fn_80205E98(mpExplain, index);
    mState = 1;
    mpWindow = RPSysSystemWinMgr::GetInstance();

    // TODO: the original also checks the active stream before restarting it.
    if (RPSportsStaticMem::GetInstance()->GetRound() != 1) {
        switch (index / 3) {
        case 0: RPSndAudioMgr::GetInstance()->startStream(sNames.tennis); break;
        case 1: RPSndAudioMgr::GetInstance()->startStream(sNames.baseball); break;
        case 2: RPSndAudioMgr::GetInstance()->startStream(sNames.bowling); break;
        case 3: RPSndAudioMgr::GetInstance()->startStream(sNames.golf); break;
        case 4: RPSndAudioMgr::GetInstance()->startStream(sNames.boxing); break;
        }
    } else {
        RPSndAudioMgr::GetInstance()->startStream(sNames.start);
    }
}

int RPSportsPhysicalExplainScene::GetExplanationIndex() const {
    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    int sport = 0;
    int event = 0;
    if (mem->GetCurrentSport() == 0) {
        sport = 1;
    } else if (mem->GetCurrentSport() == 1) {
        sport = 0;
    } else if (mem->GetCurrentSport() == 2) {
        sport = 3;
    } else if (mem->GetCurrentSport() == 3) {
        sport = 4;
    } else if (mem->GetCurrentSport() == 4) {
        sport = 2;
    }
    if (mem->GetCurrentEvent() == 0) {
        event = 0;
    } else if (mem->GetCurrentEvent() == 1) {
        event = 1;
    } else if (mem->GetCurrentEvent() == 2) {
        event = 2;
    }

    int index = event + sport * 3;
    if (index < 0 || index >= 15) {
        index = 0;
    }
    return index;
}

void RPSportsPhysicalExplainScene::Calculate() {
    mpBackground->calcView();
    mpLayout->calc();
    if (mState == 2) {
        mState = 6;
    } else if (mState == 3) {
        return;
    } else if (mState == 4) {
        return;
    } else if (mState == 5) {
        return;
    } else if (mState == 6) {
        s32 id = RPSysSceneCreator::GetInstance()->getSceneID(
            RPSportsStaticMem::GetInstance()->GetCurrentSport());
        RPSysSceneCreator::GetInstance()->changeSceneAfterFade(id);
    } else if (fn_80205E84(mpExplain)) {
        RPSysSceneCreator::GetInstance()->getSceneID(
            RPSportsStaticMem::GetInstance()->GetCurrentSport());
        RPSysSceneCreator::GetInstance()->changeSceneAfterFade(
            RPSysSceneCreator::cSceneID_RPSportsNunchukCheckScene);
    } else {
        mpExplain->Calculate();
        fn_80205D10(mpExplain);
    }
}

void RPSportsPhysicalExplainScene::UserDraw() {
    if (RPSportsRenderUtility::GetCurrentViewNo() == 1 &&
        RPSportsRenderUtility::GetRenderPass() == RPGrpRenderer::RENDERPASS_DRAW2D) {
        mpLayout->draw();
        mpExplain->Draw();
    }
}

void RPSportsPhysicalExplainScene::Exit() {
    mpExplain->Exit();
}
