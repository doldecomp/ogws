#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPSports/RPGolScene/RPGolBall.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolLayoutManager.h>
#include <Pack/RPSports/RPGolScene/RPGolMain.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPKernel/RPSysTextWriter.h>
#include <Pack/RPGraphics/RPGrpDrawPathXluSnap.h>
#include <Pack/RPGraphics/RPGrpDrawPathSV.h>
#include <Pack/RPGraphics/RPGrpModelScene.h>

using namespace nw4r::math;

struct GolfDemoContext;
extern GolfDemoContext* lbl_804BF868;
extern "C" void fn_801AF58C(RPGrpRenderer*, int, RPGrpScreen*);
extern "C" void fn_801AF454(RPGrpRenderer*);
extern "C" bool fn_8029CB14();
extern "C" void fn_80290BA4(GolfDemoContext*);
extern "C" void fn_802917A0(GolfDemoContext*);
extern "C" void fn_802A27E0(ClubContext*);
extern "C" void fn_8029126C(GolfDemoContext*);
extern "C" void fn_80291268(GolfDemoContext*);

RPGolDrawManager* lbl_804BF870;
extern const GXColor lbl_804C3F70 = {0, 0, 32, 64};

inline RPGolDrawManager::RPGolDrawManager() {
    CreateScreens();
    RPGrpModelManager* models = RPGrpModelManager::GetCurrent();
    models->CreateScene(0, 0x2f, 1, NULL, NULL);
    models->CreateScene(4, 0, 1, NULL, NULL);
    models->CreateScene(1, 0, 1, NULL, NULL);
    models->CreateScene(2, 0, 1, NULL, NULL);
    models->CreateScene(3, 0, 1, NULL, NULL);
    CreateViews();
    currentOpacity = 255;
    treeOpacity = 255;
    opacityInitialized = true;
}

void RPGolDrawManager::CreateInstance() {
    lbl_804BF870 = new RPGolDrawManager();

}

void RPGolDrawManager::DestroyInstance() {
    delete lbl_804BF870;
    lbl_804BF870 = NULL;
}

RPGolDrawManager::~RPGolDrawManager() {}

void RPGolDrawManager::InitShadows() {
    RPGrpDrawPathManager* paths = RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
    EGG::DrawPathShadowVolume* volume = paths->GetDrawPathSV()->GetShadowVolume();
    *reinterpret_cast<GXColor*>(reinterpret_cast<u8*>(volume) + 0x88) = lbl_804C3F70;
    RPSysKokeshiManager::GetInstance()->SetOutputAlpha(64);
    RPSysKokeshiManager::CreateLightTexture(0);
}


void RPGolDrawManager::CreateScreens() {
    u16 w = RPGrpScreen::GetSizeXMax();
    u16 h = RPGrpScreen::GetSizeYMax();
    int x = w / 2;
    int y = h / 2;
    RPGrpScreen* root = new RPGrpScreen(0, 0, w, h);
    root->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    f32 center = 0.0f;
    overlay = new RPGrpScreen(s16(-x), s16(y), w, h, root);
    view = new RPGrpScreen(s16(-x), s16(y), w, h, root);
    int mapWidth = 194;
    int mapHeight = 250;
    map = new RPGrpScreen(s16(center), s16(center), u16(mapWidth), u16(mapHeight), root);
    backdrop = new RPGrpScreen(s16(-x), s16(y), w, h, root);
    int tiltWidth = 80;
    int tiltHeight = 64;
    settings = new RPGrpScreen(s16(center), s16(center), u16(tiltWidth), u16(tiltHeight), root);
    overlay->SetCanvasMode(EGG::Frustum::CANVAS_LU);
    view->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    map->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    backdrop->SetCanvasMode(EGG::Frustum::CANVAS_LU);
    settings->SetCanvasMode(EGG::Frustum::CANVAS_CC);
}

void RPGolDrawManager::CreateViews() {
    RPGrpRenderer* r = RPGrpRenderer::GetCurrent();
    r->CreateView3D(0, NULL, view);
    view->SetNearZ(0.1f);
    r->CreateView3D(5, NULL, map);
    r->GetView(5)->SetProjType(RPGrpView::EProjType_Ortho);
    r->GetView(5)->SetDrawScene(1);
    r->CreateView3D(1, NULL, backdrop);
    r->GetView(1)->SetProjType(RPGrpView::EProjType_Ortho);
    r->GetView(1)->EnableFillBufferTexture();
    r->GetView(1)->SetDrawScene(2);
    r->CreateView3D(4, NULL, settings);
    r->GetView(4)->SetDrawScene(3);
    fn_801AF58C(r, 2, overlay);
    fn_801AF58C(r, 3, view);
    fn_801AF58C(r, 6, view);
    r->GetView(3)->SetDrawScene(4);
    fn_801AF454(r);
}

void RPGolDrawManager::UpdateTreeOpacity() {
    if (!opacityInitialized) {
        currentOpacity = treeOpacity;
        opacityInitialized = true;
    } else if (!lbl_804BF850->mUnk10) {
        int target = treeOpacity;
        int current = currentOpacity;
        if (target > current) {
            int value = current + 4;
            currentOpacity = value > target ? target : value;
        } else {
            int value = current - 4;
            currentOpacity = value < target ? target : value;
        }
    }
    u8 opacity = currentOpacity;
    RPGrpDrawPathManager* paths = RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
    reinterpret_cast<u8*>(paths->GetDrawPathXluSnap()->GetXluSnap())[0x7d] = opacity;
    treeOpacity = 255;
}

void RPGolDrawManager::AttachMainCamera(RPGolCameraBase* camera) {
    RPGrpRenderer::GetCurrent()->GetView(0)->AttachCamera(camera->GetCamera());
}

void RPGolDrawManager::AttachMapCamera(RPGolCameraBase* camera) {
    RPGrpRenderer::GetCurrent()->GetView(5)->AttachCamera(camera->GetCamera());
}

void RPGolDrawManager::AttachStaticCamera(RPGolCameraBase* camera) {
    RPGrpRenderer::GetCurrent()->GetView(1)->AttachCamera(camera->GetCamera());
}

void RPGolDrawManager::AttachTiltCamera(RPGolCameraBase* camera) {
    RPGrpRenderer::GetCurrent()->GetView(4)->AttachCamera(camera->GetCamera());
}

void RPGolDrawManager::SetMainFov(RPGolCameraBase* camera) {
    RPGrpRenderer::GetCurrent()->GetView(0)->GetScreen()->SetFovy(camera->mFov);
}

void RPGolDrawManager::SetTiltFov(RPGolCameraBase* camera) {
    RPGrpRenderer::GetCurrent()->GetView(4)->GetScreen()->SetFovy(camera->mFov);
}

void RPGolDrawManager::Draw() {
    RPSysTextWriter::GetInstance()->SetDrawFlag(0);
    fn_80290BA4(lbl_804BF868);
    switch (RPGrpRenderer::sCurrentViewNo) {
    case 0:
        switch (RPGrpRenderer::sRenderPass) {
        case RPGrpRenderer::RENDERPASS_SV:
            EGG::DrawGX::BeginDrawShadowVolume(1);
            lbl_804BF890->Draw();
            break;
        case RPGrpRenderer::RENDERPASS_3DOPA:
            fn_802917A0(lbl_804BF868);
            fn_802A27E0(lbl_804BF8D0);
            break;
        }
        break;
    case 1: break;
    case 2: break;
    case 3: break;
    case 5:
        if (!HideInset()) {
            switch (RPGrpRenderer::sRenderPass) {
            case RPGrpRenderer::RENDERPASS_DRAWBEFORE:
                fn_8029126C(lbl_804BF868);
                break;
            }
        }
        break;
    case 4:
        if (!HideInset()) {
            switch (RPGrpRenderer::sRenderPass) {
            case RPGrpRenderer::RENDERPASS_DRAWBEFORE:
                fn_80291268(lbl_804BF868);
                break;
            }
        }
        break;
    }
}

void RPGolDrawManager::SetShadowTexture(int index, RPGrpShadowTexture* texture) {
    RPGrpModelManager::GetCurrent()->GetModelScene(0)->GetDrawPathManager()
        ->GetDrawPathShadowTexture()->SetTexture(u8(index), texture);
}

f32 RPGolDrawManager::GetMapScale(f32 width, f32 height, f32 scale, f32 minimum) const {
    f32 x = width * scale / map->GetWidth();
    x = x < minimum ? minimum : x;
    f32 y = height * scale / map->GetHeight();
    y = y < minimum ? minimum : y;
    return x > y ? x : y;
}

void RPGolDrawManager::SetMapScale(f32 scale) {
    map->SetScale(VEC3(scale, scale, scale));
}

bool RPGolDrawManager::HideInset() const {
    if (fn_8029CB14()) return true;
    return lbl_804BF8C4->mode == 1 && lbl_804BF860->IsDemoPlaying();
}

void RPGolDrawManager::ResetTreeOpacity() {
    opacityInitialized = false;
}

void RPGolDrawManager::ConfigureLayout() {
    lbl_804BF948->Configure(3, 3, 0, 0, 6, 4);
}

void RPGolDrawManager::UpdateMapScreen() {
    RPGolLayoutManager* layout = lbl_804BF948;
    int w = 194;
    int h = 250;
    map->SetPositionX(layout->GetClubPosition().x - w / 2);
    map->SetPositionY(h / 2 + layout->GetClubPosition().y);
    map->SetSizeX(u16(w));
    map->SetSizeY(u16(h));
}

void RPGolDrawManager::UpdateTiltScreen() {
    RPGolLayoutManager* layout = lbl_804BF948;
    int w = layout->GetShotWidth();
    int h = layout->GetShotHeight();
    settings->SetPositionX(layout->GetShotPosition().x - w / 2);
    settings->SetPositionY(h / 2 + layout->GetShotPosition().y);
    settings->SetSizeX(u16(w));
    settings->SetSizeY(u16(h));
}
