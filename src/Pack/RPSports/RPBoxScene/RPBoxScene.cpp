#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>
#include <Pack/RPSports/RPBoxScene/RPBoxDirector.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSlowManager.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayer.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>
#include <Pack/RPGraphics/RPGrpDrawPathXluSnap.h>
#include <Pack/RPGraphics/RPGrpDrawPathBloom.h>
#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

class RPBoxMain : public BoxMatch {
public:
    virtual ~RPBoxMain();
    virtual void Configure();
    virtual void LoadResource();
    virtual void Reset();
    virtual void BeginFrame();
    virtual void Calculate();
    virtual void EndFrame();
    virtual void Exit();
    virtual void Draw();
};

struct BoxCameraChanger {
    int mode;
    u8 pad[0x70 - 4];
};

struct BoxSound {
    u8 pad[0x78];
};

extern f32 lbl_804BDC30;
extern "C" {
void fn_801C2E04(BoxObjectStorage*);
void fn_801AF58C(RPGrpRenderer*, int, RPGrpScreen*);
void fn_801AF454(RPGrpRenderer*);
RPBoxMain* fn_802CF864(void*);
BoxCameraChanger* fn_802EC78C(void*);
BoxSound* fn_802EE1DC(void*);
BoxState* fn_802F7138(void*);
void fn_802EC8D4(BoxSound*);
void fn_802EDB50(BoxSound*);
void fn_802EDAAC(BoxSound*);
void fn_802EC618(BoxCameraChanger*);
void fn_802F70E8(BoxState*);
void fn_802EBF18(BoxCameraChanger*);
void fn_802F6E80(BoxState*);
bool fn_802CE2D0(RPBoxMain*);
void fn_802F6D0C(BoxState*);
void fn_802EBECC(BoxCameraChanger*);
void fn_802ED8C8(BoxSound*);
bool fn_802DFA40(BoxManagedObject*);
void fn_802EBEC8(BoxCameraChanger*);
}

inline BoxObjectStorage::BoxObjectStorage() { fn_801C2E04(this); }

bool BoxMatch::IsDefeatChampion(int player) const {
    return RPSportsPlayerMgr::GetInstance()->GetPlayer(player)->IsDefeatChampion();
}

bool BoxMatch::CheckStatus() const { return false; }

void RPBoxScene::OnConfigure() {
    lbl_804BF958 = reinterpret_cast<BoxContext*>(this);
    RPGrpModelManager::GetCurrent()->CreateScene(0, 0x67, 3, NULL, NULL);
    RPSysKokeshiManager::CreateLightTexture(0);
    RPSysKokeshiManager::GetInstance()->SetOutputAlpha(50);
    CreateViews();
    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);

    void* ptr = ::operator new(sizeof(RPBoxMain));
    mpMain = ptr ? fn_802CF864(ptr) : static_cast<RPBoxMain*>(ptr);
    mpMain->Configure();
    mpObjects = new RPBoxObjManager();
    mpObjects->ConfigureObjects();
    ptr = ::operator new(sizeof(BoxCameraChanger));
    mpCamera = ptr ? fn_802EC78C(ptr) : static_cast<BoxCameraChanger*>(ptr);
    mpSlow = new RPBoxSlowManager();
    ptr = ::operator new(sizeof(BoxSound));
    mpSound = ptr ? fn_802EE1DC(ptr) : static_cast<BoxSound*>(ptr);
    ptr = ::operator new(0x3c);
    mpReplay = ptr ? fn_802F7138(ptr) : static_cast<BoxState*>(ptr);
    mpDirector = new RPBoxDirector();
    mFlags = 1;
    mUnkF8 = 0;
    mSnapshot = 1;
}

void RPBoxScene::OnExit() {
    mpObjects->Exit();
    mpMain->Exit();
    fn_802EC8D4(mpSound);
    lbl_804BF958 = NULL;
}

static inline void SetViewport(RPGrpScreen* screen, s16 x, s16 y, f32 width, f32 height) {
    screen->SetPositionX(x);
    screen->SetPositionY(y);
    screen->SetSizeX(width);
    screen->SetSizeY(height);
    screen->SetCanvasMode(EGG::Screen::CANVAS_CC);
}

void RPBoxScene::CreateViews() {
    RPGrpRenderer* renderer = RPGrpRenderer::GetCurrent();
    for (int i = 0; i < 8; ++i) {
        RPGrpScreen* screen = new RPGrpScreen();
        mpScreens[i] = screen;
        screen->SetNearZ(1.0f);
        screen->SetFarZ(10000.0f);
        switch (i) {
        case 0:
            SetViewport(screen, 0, 0, 512.0f, 256.0f);
            screen->SetNearZ(0.0f);
            screen->SetAbsoluteViewportSize();
            break;
        case 1:
            SetViewport(screen, 0, 0, 128.0f, 64.0f);
            screen->SetAbsoluteViewportSize();
            break;
        default:
            SetViewport(screen, 0, 0, EGG::Screen::GetSizeXMax(), EGG::Screen::GetSizeYMax());
            break;
        }
    }
    for (int i = 0; i < 5; ++i) renderer->CreateView3D(i, NULL, mpScreens[i]);
    fn_801AF58C(renderer, 5, mpScreens[5]);
    fn_801AF58C(renderer, 6, mpScreens[6]);
    fn_801AF58C(renderer, 7, mpScreens[7]);
    fn_801AF454(renderer);
    for (int i = 0; i < 8; ++i) mpViews[i] = renderer->GetView(i);
    for (int i = 0; i < 5; ++i) {
        mpViews[i]->SetDrawScene(0);
        mpViews[i]->EnableViewEffect();
    }
    mpViews[0]->SetProjType(RPGrpView::EProjType_Ortho);
    mpViews[0]->DisableDraw();
    mpViews[1]->DisableFlag9();
}

void RPBoxScene::OnLoadResource() {
    void* effect = GetCommonFile("Effect/sports_boxing.breff");
    void* texture = GetCommonFile("Effect/sports_boxing.breft");
    GetEffectCreator()->setEffectResource(effect, texture);
    GetEffectCreator()->createSlowSystem();
    fn_802EDB50(mpSound);
    mpMain->LoadResource();
    mpObjects->LoadResource();
}

void RPBoxScene::OnReset() {
    RPGrpDrawPathManager* paths = RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
    reinterpret_cast<u8*>(paths->GetDrawPathXluSnap()->GetXluSnap())[0x7d] = 255;
    paths->GetDrawPathShadowTexture()->GetShadowManager()->Reset();
    for (int i = 0; i < 8; ++i) {
        RPGrpScreen* screen = mpScreens[i];
        switch (i) {
        case 3:
        case 5:
            SetViewport(screen, 0, 0, u16(EGG::Screen::GetSizeXMax() / 2),
                        EGG::Screen::GetSizeYMax());
            break;
        case 4:
        case 6:
            SetViewport(screen, EGG::Screen::GetSizeXMax() / 2, 0,
                        u16(EGG::Screen::GetSizeXMax() / 2), EGG::Screen::GetSizeYMax());
            break;
        }
    }
    fn_802EDAAC(mpSound);
    mpSlow->Init();
    mpMain->Reset();
    mpObjects->Reset();
    fn_802EC618(mpCamera);
    fn_802F70E8(mpReplay);
    mpDirector->Reset();
    mFlags &= ~8;
    if (!(mpMain->mode != 2 && mpMain->mode != 3 && mpMain->mode != 4)) mFlags |= 8;
    mFrame = 0;
    mCounter = 0;
}

void RPBoxScene::OnCalculate() {
    mpObjects->Calculate();
    mpMain->BeginFrame();
    mpSlow->Update();
    fn_802EBF18(mpCamera);
    fn_802F6E80(mpReplay);
    GetEffectCreator()->setFrameRate(GetFrameRate());
    mpObjects->BeginFrame();
    mpMain->Calculate();
    mpObjects->Simulate();
    fn_802F6D0C(mpReplay);
    mpObjects->Entry();
    mpDirector->Calculate();
    fn_802EBECC(mpCamera);
    fn_802ED8C8(mpSound);
    mpMain->EndFrame();

    if (mpCamera->mode == 3) {
        mpViews[7]->SetDrawScene(6);
        mpViews[5]->SetDrawScene(255);
        mpViews[6]->SetDrawScene(255);
    } else {
        mpViews[7]->SetDrawScene(255);
        mpViews[5]->SetDrawScene(6);
        mpViews[6]->SetDrawScene(7);
    }
    if (mpMain->phase == 0) mFlags |= 0x20;
    else mFlags &= ~0x20;
    bool enabled = false;
    if (!(mFlags & 8) && (mFrame & 1) == 1 && fn_802DFA40(mpObjects->GetField())) enabled = true;
    if (enabled) mpViews[1]->EnableCalc();
    else mpViews[1]->DisableCalc();
    ++mFrame;
    ++mCounter;
}

void RPBoxScene::Notify() {}

bool RPBoxScene::IsEvenFrame() const { return (mFrame & 1) != 1; }

f32 RPBoxScene::GetFrameRate() const {
    return fn_802CE2D0(mpMain) ? mpReplay->frameRate : lbl_804BDC30;
}

void RPBoxScene::OnUserDraw() {
    if (RPGrpRenderer::sRenderPass == RPGrpRenderer::RENDERPASS_SYSDRAW) {
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
        switch (RPGrpRenderer::sCurrentViewNo) {
        case 0:
        case 1:
            SetDrawPaths(2);
            break;
        case 2:
        case 3:
        case 4:
            if (mFlags & 8) SetDrawPaths(1);
            else if (mFlags & 0x20) SetDrawPaths(3);
            else SetDrawPaths(0);
            break;
        }
    }
    mpObjects->Draw();
    mpMain->Draw();
    fn_802EBEC8(mpCamera);
}

void RPBoxScene::SetDrawPaths(int mode) {
    RPGrpDrawPathManager* paths = RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
    reinterpret_cast<u8*>(paths->GetDrawPathXluSnap()->GetXluSnap())[0x7c] |= 4;
    switch (mode) {
    case 0:
        paths->GetDrawPathShadowTexture()->On();
        if (mSnapshot == 1) paths->GetDrawPathXluSnap()->On();
        else paths->GetDrawPathXluSnap()->Off();
        paths->GetDrawPathBloom()->On();
        if (mpReplay->mode == 1) paths->GetDrawPathDOF()->On();
        else paths->GetDrawPathDOF()->Off();
        break;
    case 1:
        paths->GetDrawPathShadowTexture()->On();
        if (mSnapshot == 1) paths->GetDrawPathXluSnap()->On();
        else paths->GetDrawPathXluSnap()->Off();
        paths->GetDrawPathBloom()->On();
        paths->GetDrawPathDOF()->Off();
        break;
    case 2:
        paths->GetDrawPathShadowTexture()->Off();
        paths->GetDrawPathXluSnap()->Off();
        paths->GetDrawPathBloom()->Off();
        paths->GetDrawPathDOF()->Off();
        break;
    case 3:
        paths->GetDrawPathShadowTexture()->On();
        paths->GetDrawPathXluSnap()->Off();
        paths->GetDrawPathBloom()->On();
        paths->GetDrawPathDOF()->Off();
        break;
    }
}

void* RPBoxScene::GetCommonFile(const char* name) {
    return RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameCommonArchive(), name);
}

void* RPBoxScene::GetStageFile(const char* name) {
    return RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameStageArchive("MainGame.carc"), name);
}

void* RPBoxScene::GetTrainingFile(const char* name) {
    return RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameStageArchive("MainGame.carc"), name);
}
