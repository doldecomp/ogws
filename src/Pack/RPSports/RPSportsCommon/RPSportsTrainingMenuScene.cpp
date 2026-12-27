#include <Pack/RPSports/RPSportsCommon/RPSportsTrainingMenuScene/RPSportsTrainingMenuScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsRenderUtility.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlLytFrameCursor.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>

using nw4r::math::VEC2;

class RPSportsMenuBgModel {
public:
    RPSportsMenuBgModel(u8, u8, u16);
    void calcView();
    void initCamera();
    void createData(EGG::Archive*);
    u8 data[0x28];
};

class RPSportsLytMenuFrame {
public:
    explicit RPSportsLytMenuFrame(int);
    virtual void Load(EGG::Archive*);
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();
    u8 data[0x284];
};

class RPSportsLogoModel {
public:
    RPSportsLogoModel(int, int);
    u8 data[0x28];
};

class RPSportsLytTrainingExplain {
public:
    virtual void Configure();
    virtual void Load(EGG::Archive*, EGG::Archive*);
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();
    u8 data[0x90 - 4];
    RPSportsLytMenuFrame* frame;
    u32 unk94;
    RPUtlLytFrameCursor cursor;
    u8 tail[0x2fc - 0x98 - sizeof(RPUtlLytFrameCursor)];
};

class RPSportsLytTrainingMenu {
public:
    virtual void Configure();
    virtual void Load(EGG::Archive*, EGG::Archive*);
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();
    u8 data[0x88 - 4];
    int selection;
    u8 unk8C[0xc0 - 0x8c];
    RPSportsLytMenuFrame* frame;
    u32 unkC4;
    RPUtlLytFrameCursor cursor;
    u8 tail[0x348 - 0xc8 - sizeof(RPUtlLytFrameCursor)];
};

extern "C" {
void fn_801AF58C(RPGrpRenderer*, int, RPGrpScreen*);
void fn_801AF454(RPGrpRenderer*);
void fn_801D7960(VEC2*, RPSportsLytMenuFrame*);
void fn_801EA7CC(RPSportsLogoModel*, const VEC2*);
void fn_801EA7EC(RPSportsLogoModel*);
void fn_801EA890(RPSportsLogoModel*);
void fn_801EA90C(RPSportsLogoModel*, EGG::Archive*);
void fn_801FF6F0(RPSportsLytTrainingMenu*, EGG::Archive*, EGG::Archive*, EGG::Archive*);
int fn_801FF36C(RPSportsLytTrainingMenu*);
void fn_801FEFC0(RPSportsLytTrainingMenu*);
void fn_801FE454(RPSportsLytTrainingMenu*);
int fn_801FEEA0(RPSportsLytTrainingMenu*);
int fn_801FEEB4(RPSportsLytTrainingMenu*);
void fn_801FEF64(RPSportsLytTrainingMenu*);
void fn_801FEEC8(RPSportsLytTrainingMenu*);
void fn_801FEE6C(RPSportsLytTrainingMenu*, VEC2);
void fn_801FD8E0(RPSportsLytTrainingExplain*, VEC2);
void fn_801FD730(RPSportsLytTrainingExplain*, int);
void fn_801FD6E8(RPSportsLytTrainingExplain*);
void fn_801FD3C8(RPSportsLytTrainingExplain*);
int fn_801FD71C(RPSportsLytTrainingExplain*);
int fn_801FD708(RPSportsLytTrainingExplain*);
}

struct TrainingEvent {
    int sport;
    int event;
    const char* name;
};
static const TrainingEvent sTrainingEvents[] = {
    {1, 0, "テニス ： 連続リターン"},
    {1, 1, "テニス ： ねらい打ち"},
    {1, 2, "テニス ： かべ打ち"},
    {0, 0, "野球 ： ホームラン"},
    {0, 1, "野球 ： 打ち分け"},
    {0, 2, "野球 ： 連続バッティング"},
    {4, 0, "ボウリング ： スペアゲット"},
    {4, 1, "ボウリング ： なぎ倒し"},
    {4, 2, "ボウリング ： かべよけ"},
    {2, 0, "ゴルフ ： ワンパット"},
    {2, 1, "ゴルフ ： ニアピン"},
    {2, 2, "ゴルフ ： ターゲット"},
    {3, 0, "ボクシング ： サンドバック"},
    {3, 1, "ボクシング ： 球よけ"},
    {3, 2, "ボクシング ： ミット打ち"},
};

RPSportsTrainingMenuScene* RPSportsTrainingMenuScene::spInstance;

RPSportsTrainingMenuScene::~RPSportsTrainingMenuScene() {}

void RPSportsTrainingMenuScene::UpdateOpenEvents(int) {
    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    if (mem->GetMode() != 0) {
        return;
    }
    RPSysSaveDataMgr* save = RPSysSaveDataMgr::GetInstance();
    int sport = mem->GetCurrentSport();
    int event = mem->GetCurrentEvent();
    RPSportsSystemData data = save->getSportsSystemData();
    switch (sport) {
    case 0: sport = 1; break;
    case 1: sport = 0; break;
    case 2: sport = 3; break;
    case 3: sport = 4; break;
    case 4: sport = 2; break;
    }
    if (event != 2) {
        ++event;
    }
    event += sport * 3;
    for (int i = 0; i < 15; ++i) {
        if (i == event) {
            data.setGameOpen(event, true);
        } else {
            data.setGameOpen(i, false);
        }
    }
    save->setSportsSystemData(data);
}

void RPSportsTrainingMenuScene::Configure() {
    spInstance = this;
    RPGrpRenderer* renderer = RPGrpRenderer::GetCurrent();
    RPGrpModelResManager::GetCurrent()->CreateResourceList(256);
    RPGrpModelManager* manager = RPGrpModelManager::GetCurrent();
    manager->CreateScene(0, 0, 1, NULL, NULL);
    manager->CreateScene(1, 0, 1, NULL, NULL);
    manager->CreateScene(2, 0, 1, NULL, NULL);
    mpScreen = new RPGrpScreen();
    mpScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    fn_801AF58C(renderer, 1, mpScreen);
    mpAccessor = RPSysLytResAccessor::create(NULL);
    mpFrame = new RPSportsLytMenuFrame(0);
    mpBackground = new RPSportsMenuBgModel(0, 0, 2);
    mpLogo = new RPSportsLogoModel(2, 1);
    mpExplain = new RPSportsLytTrainingExplain;
    mpMenu = new RPSportsLytTrainingMenu;
    mpExplain->Configure();
    mpMenu->Configure();
    new RPGrpCamera();
    RPGrpScreen* screen = new RPGrpScreen();
    screen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    fn_801AF58C(RPGrpRenderer::GetCurrent(), 3, screen);
    RPGrpRenderer::GetCurrent()->GetView(3)->SetDrawScene(2);
    fn_801AF454(renderer);
}

void RPSportsTrainingMenuScene::LoadResource() {
    EGG::Archive* common = RPSysResourceManager::LoadGameCommonArchive();
    EGG::Archive* local = RPSysResourceManager::LoadGameLocalArchive();
    EGG::Archive* shared = RPSysResourceManager::GetInstance()->GetStaticLocalArchive();
    mpExplain->Load(local, shared);
    fn_801FF6F0(mpMenu, local, shared, common);
    mpMenu->frame = mpFrame;
    mpExplain->frame = mpFrame;
    mpFrame->Load(local);
    mpBackground->createData(NULL);
    fn_801EA90C(mpLogo, common);
    RPSysLytResAccessor* accessor = RPSysLytResAccessor::create(NULL);
    accessor->mountArchive(RPSysResourceManager::GetFileFromArchive(local, "menuCommon.arc"));
    mpLayout = RPSysLayout::create(NULL, accessor, "menuBg_00.brlyt");
}

extern "C" EGG::Screen::TVMode fn_801EC6D4() DECOMP_DONT_INLINE;
extern "C" EGG::Screen::TVMode fn_801EC6D4() {
    return EGG::Screen::GetTVMode();
}

void RPSportsTrainingMenuScene::Reset() {
    mpFrame->Reset();
    mpMenu->Reset();
    mpExplain->Reset();
    RPSportsStaticMem::GetInstance()->SetMode(0);
    mUnk44 = 0;
    mUnk48 = 0;
    mState = 2;
    mWidth = EGG::Screen::GetSizeXMax(fn_801EC6D4());
    RPSysCursorDrawMgr::GetInstance()->startDpdCheck();
    RPSysCursorDrawMgr::GetInstance()->createActiveCursor();
    mpBackground->initCamera();
    fn_801EA890(mpLogo);
    RPSndAudioMgr::GetInstance()->startStream("STRM_Training_Select");
}

void RPSportsTrainingMenuScene::Calculate() {
    mpBackground->calcView();
    VEC2 position;
    fn_801D7960(&position, mpFrame);
    fn_801EA7CC(mpLogo, &position);
    fn_801EA7EC(mpLogo);
    mpLayout->calc();
    UpdateMenu();
    mpExplain->Calculate();
    mpMenu->Calculate();
    mpFrame->Calculate();
}

void RPSportsTrainingMenuScene::UserDraw() {
    if (RPSportsRenderUtility::GetCurrentViewNo() == 1 &&
        RPSportsRenderUtility::GetRenderPass() == RPGrpRenderer::RENDERPASS_DRAW2D) {
        mpLayout->draw();
        mpExplain->Draw();
        mpMenu->Draw();
        mpFrame->Draw();
        mpMenu->cursor.Draw();
        mpExplain->cursor.Draw();
    }
}

void RPSportsTrainingMenuScene::Exit() {}

inline void RPSportsTrainingMenuScene::SlideToExplanation(int timer) {
    int frame = 16 - timer;
    int step = mWidth / 16;
    VEC2 from(step * -frame, 0);
    fn_801FEE6C(mpMenu, from);
    VEC2 to(step * 16 - step * frame, 0);
    if (timer <= 0) {
        to.x = 0.0f;
    }
    fn_801FD8E0(mpExplain, to);
}

inline void RPSportsTrainingMenuScene::SlideToMenu(int timer) {
    int frame = 16 - timer;
    int step = mWidth / 16;
    VEC2 from(step * frame, 0);
    fn_801FD8E0(mpExplain, from);
    VEC2 to(step * (frame - 16), 0);
    if (timer <= 0) {
        to.x = 0.0f;
    }
    fn_801FEE6C(mpMenu, to);
}

void RPSportsTrainingMenuScene::UpdateMenu() {
    switch (mState) {
    case 0:
        if (mTimer < 0) {
            mState = 1;
            mTimer = 30;
            UpdateOpenEvents(0);
        } else {
            --mTimer;
        }
        break;
    case 1:
        if (fn_801FF36C(mpMenu)) {
            mState = 2;
        }
        break;
    case 2:
        fn_801FEFC0(mpMenu);
        mState = 4;
        mTimer = 30;
        break;
    case 3:
        RPSysSceneCreator::GetInstance()->changeSceneAfterFade(
            RPSysSceneCreator::cSceneID_RPSportsMainScene);
        break;
    case 4:
        if (mTimer < 0) {
            fn_801FE454(mpMenu);
            if (fn_801FEEA0(mpMenu)) {
                mState = 5;
                mTimer = 16;
                fn_801FD730(mpExplain, mpMenu->selection);
            } else if (fn_801FEEB4(mpMenu)) {
                mState = 3;
            }
        } else {
            --mTimer;
        }
        break;
    case 5:
        if (mTimer < 0) {
            mState = 7;
            fn_801FEF64(mpMenu);
        } else {
            SlideToExplanation(--mTimer);
        }
        break;
    case 6:
        if (mTimer < 0) {
            mState = 4;
            fn_801FD6E8(mpExplain);
        } else {
            SlideToMenu(--mTimer);
        }
        break;
    case 7:
        fn_801FD3C8(mpExplain);
        if (fn_801FD71C(mpExplain)) {
            mState = 8;
        } else if (fn_801FD708(mpExplain)) {
            mState = 6;
            mTimer = 16;
            fn_801FEEC8(mpMenu);
        }
        break;
    case 8: {
        int selected = mpMenu->selection;
        RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
        mem->SetCurrentSport(sTrainingEvents[selected].sport);
        mem->SetCurrentEvent(sTrainingEvents[selected].event);
        RPSysSceneCreator::GetInstance()->changeSceneAfterFade(
            RPSysSceneCreator::cSceneID_RPSportsNunchukCheckScene);
        break;
    }
    }
}
