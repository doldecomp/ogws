#include <Pack/RPSports/RPBsbScene/RPBsbDrawManager.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelMisc.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathBloom.h>
#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>
#include <Pack/RPGraphics/RPGrpDrawPathLightMap.h>
#include <Pack/RPGraphics/RPGrpDrawPathSV.h>
#include <Pack/RPGraphics/RPGrpLightManager.h>
#include <Pack/RPGraphics/RPGrpFogManager.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>

class RPUtlResourceManager;
extern "C" {
extern RPUtlResourceManager* lbl_804BF698;
extern u8 lbl_804A4830[0x18];
void* fn_801C15D4(RPUtlResourceManager*, const char*, int);
void fn_801C4914(RPBsbStateMachine*);
void fn_801C48F4(RPBsbStateMachine*, RPBsbDrawState*);
void fn_801BFD20(RPUtlObjBase*);
void fn_801AF58C(RPGrpRenderer*, int, RPGrpScreen*);
void fn_801AF454(RPGrpRenderer*);
void fn_801DABE8(RPGrpLightManager*, void*);
void fn_801DAABC(EGG::LightTextureManager*, void*);
void fn_802328F4(void*, void*);
}

RPBsbDrawManager* lbl_804BF840;
static GXColor sShadow = {0, 0, 30, 64};
static const char* sLight = "environment/scene_Light.plight";
static const char* sMap = "environment/scene_Lm.plmap";
static const char* sBloom = "environment/scene_Bloom.pblm";
static const char* sMisc = "environment/scene_ModelMisc.pmmisc";
static const char* sScene = "Environment/G3D/scene.brres";
static f32 sSlideTime = 20.0f;
static f32 sReturnTime = 20.0f;

// The Sports binary uses unsigned signature bytes in the nested header.
namespace EGG {
template <> void IBinary<RPGrpModelMisc>::SetBinary(const void* bin) {
    if (!bin) system_halt("eggIBinary.h", 86, "bin");
    const Bin* data = static_cast<const Bin*>(bin);
    const u8* magic = reinterpret_cast<const u8*>(data->header.magic);
    if (!(GetBinaryType()[0] == magic[0] && GetBinaryType()[1] == magic[1] &&
          GetBinaryType()[2] == magic[2] && GetBinaryType()[3] == magic[3])) {
        system_halt("eggIBinary.h", 93, "Not for this class.");
    }
    SetBinaryInner(*data);
}
} // namespace EGG

void RPBsbDrawState::Update() { (mpOwner->*mUpdate)(this); }
void RPBsbDrawState::Enter() { (mpOwner->*mEnter)(this); }

void RPBsbDrawManager::Create() { lbl_804BF840 = new RPBsbDrawManager(); }

void RPBsbDrawManager::Destroy() {
    delete lbl_804BF840;
    lbl_804BF840 = NULL;
}

RPBsbDrawState::~RPBsbDrawState() {}

RPBsbDrawManager::RPBsbDrawManager()
    : mUnkA0(0), mTime(0.0f), mScreen(0), mEffects(true) {
    mpCameras[0] = mpCameras[1] = NULL;
    mpScreens[0] = mpScreens[1] = mpScreens[2] = NULL;
    mIdle.Set(this, &RPBsbDrawManager::BeginIdle, &RPBsbDrawManager::UpdateIdle);
    mSlide.Set(this, &RPBsbDrawManager::BeginSlide, &RPBsbDrawManager::UpdateSlide);
    mReturn.Set(this, &RPBsbDrawManager::BeginReturn, &RPBsbDrawManager::UpdateReturn);
}

RPBsbDrawManager::~RPBsbDrawManager() {}

static inline void SizeScreen(RPGrpScreen* screen, s16 x, s16 y, u16 w, u16 h) {
    screen->SetPositionX(x - w / 2);
    screen->SetPositionY(y - h / 2);
    screen->SetSizeX(w);
    screen->SetSizeY(h);
}

static inline void FullScreen(RPGrpScreen* screen) {
    u16 w = EGG::Screen::GetSizeXMax();
    u16 h = EGG::Screen::GetSizeYMax();
    SizeScreen(screen, w / 2, h / 2, w, h);
}

void RPBsbDrawManager::VF_0xC() {
    RPGrpModelManager* models = RPGrpModelManager::GetCurrent();
    models->CreateScene(0, 0x6b, 2, NULL, NULL);
    EGG::DrawPathShadowVolume* volume = models->GetDrawPathManager(0)->GetDrawPathSV()->GetShadowVolume();
    *reinterpret_cast<GXColor*>(reinterpret_cast<u8*>(volume) + 0x88) = sShadow;
    mpCameras[0] = new RPGrpCamera();
    mpCameras[1] = new RPGrpCamera();
    mpCameras[0]->SetCameraType(RPGrpCamera::ECameraType_LookAt);
    mpCameras[1]->SetCameraType(RPGrpCamera::ECameraType_LookAt);
    RPGrpRenderer* renderer = RPGrpRenderer::GetCurrent();
    mpScreens[0] = new RPGrpScreen();
    mpScreens[0]->SetNearZ(1.0f);
    mpScreens[1] = new RPGrpScreen();
    mpScreens[1]->SetNearZ(1.0f);
    mpScreens[1]->SetFarZ(10000.0f);
    mpScreens[2] = new RPGrpScreen();
    mpScreens[2]->SetCanvasMode(EGG::Screen::CANVAS_CC);
    renderer->CreateView3D(2, mpCameras[0], mpScreens[0]);
    renderer->CreateView3D(0, mpCameras[1], mpScreens[1]);
    renderer->CreateView3D(4, NULL, NULL);
    fn_801AF58C(renderer, 3, NULL);
    fn_801AF58C(renderer, 1, NULL);
    fn_801AF58C(renderer, 5, mpScreens[2]);
    fn_801AF454(renderer);
    renderer->GetView(2)->EnableFillBufferColor();
    GXColor clear = {0, 255, 0, 255};
    renderer->GetView(2)->SetClearColor(clear);
    renderer->GetView(4)->DisableCalc();
    EnableViews(true, false);
    FullScreen(mpScreens[0]);
}

void RPBsbDrawManager::VF_0x10() {
    RPGrpModelManager* models = RPGrpModelManager::GetCurrent();
    RPUtlResourceManager* resources = lbl_804BF698;
    RPGrpModelResManager* res = RPGrpModelResManager::GetCurrent();
    RPGrpLightManager* light = static_cast<RPGrpLightManager*>(models->GetLightManager(0));
    RPGrpHandle handle = res->CreateData(RPGrpModelResManager::Type_ResFile,
                                         fn_801C15D4(resources, sScene, 0));
    light->LoadScnLight(handle, "BBLScene");
    static_cast<RPGrpFogManager*>(models->GetFogManager(0))->LoadScnFog(handle, "BBLScene", 0.0f);
    RPSysKokeshiManager::CreateLightTexture(0);
    RPSysKokeshiManager::GetInstance()->SetOutputAlpha(16);
    fn_801DABE8(light, fn_801C15D4(resources, sLight, 0));
    void* map = fn_801C15D4(resources, sMap, 0);
    fn_801DAABC(models->GetDrawPathManager(0)->GetDrawPathLightMap()->GetTextureManager(), map);
    nw4r::math::VEC3 pos(-10000.0f, 10000.0f, 0.0f);
    EGG::LightObject* object = reinterpret_cast<EGG::LightObject*>(light->GetLightObj(0));
    *reinterpret_cast<nw4r::math::VEC3*>(reinterpret_cast<u8*>(object) + 0x14) = pos;
    object->CalcDirDist();
    void* bloom = fn_801C15D4(resources, sBloom, 0);
    fn_802328F4(reinterpret_cast<u8*>(models->GetDrawPathManager(0)->GetDrawPathBloom()->GetBloom()) + 0x7c, bloom);
    models->GetMisc()->SetBinary(fn_801C15D4(resources, sMisc, 0));
}

void RPBsbDrawManager::Reset() { fn_801C4914(this); }

int RPBsbDrawManager::Update() {
    Tick();
    mpCameras[0]->CalcMatrix();
    mpCameras[1]->CalcMatrix();
    return 0;
}

static inline void DisableEffects(RPGrpDrawPathManager* paths, RPGrpView* view) {
    paths->GetDrawPathBloom()->Off();
    paths->GetDrawPathShadowTexture()->Off();
    paths->GetDrawPathSV()->Off();
    view->DisableEffects();
}

int RPBsbDrawManager::VF_0x1C() {
    const u8 number = RPGrpRenderer::sCurrentViewNo;
    RPGrpView* view = RPGrpRenderer::GetCurrentView();
    RPGrpRenderer::RenderPassState pass = RPGrpRenderer::sRenderPass;
    RPGrpDrawPathManager* paths = RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
    if (number == lbl_804A4830[0x10]) {
        switch (pass) {
        case RPGrpRenderer::RENDERPASS_SYSDRAW:
            if (mEffects) {
                paths->GetDrawPathBloom()->On();
                paths->GetDrawPathShadowTexture()->On();
                paths->GetDrawPathSV()->On();
                view->EnableEffects();
            } else {
                DisableEffects(paths, view);
            }
            break;
        }
    } else if (number == lbl_804A4830[0x11]) {
        switch (pass) {
        case RPGrpRenderer::RENDERPASS_SYSDRAW:
            DisableEffects(paths, view);
            break;
        }
    }
    return 0;
}

void RPBsbDrawManager::Stop() { fn_801BFD20(&static_cast<RPUtlObjBase&>(*this)); }

void RPBsbDrawManager::ResetViews() {
    EnableViews(true, true);
    FullScreen(mpScreens[0]);
    RPGrpScreen* screen = mpScreens[1];
    u16 width = 128;
    u16 height = 64;
    screen->SetPositionX(0);
    screen->SetPositionY(0);
    screen->SetSizeX(width);
    screen->SetSizeY(height);
    screen->SetCanvasMode(EGG::Screen::CANVAS_CC);
    screen->SetAbsoluteViewportSize();
}

void RPBsbDrawManager::GetCameraSetup(CameraSetup& setup, RPBsbDrawManager* draw) {
    setup.flags = 0;
    for (int i = 0; i < 2; ++i) {
        setup.cameras[i] = NULL;
        setup.screens[i] = NULL;
        setup.order[i] = 0;
        setup.order[i + 2] = 0;
    }
    setup.cameras[0] = draw->mpCameras[0];
    setup.screens[0] = draw->mpScreens[0];
    setup.cameras[1] = draw->mpCameras[1];
    setup.screens[1] = draw->mpScreens[1];
    setup.order[0] = 2;
    setup.order[2] = 3;
    setup.order[1] = 0;
    setup.order[3] = 1;
    setup.flags = 5;
}

void RPBsbDrawManager::Begin() { fn_801C48F4(this, &mIdle); }
void RPBsbDrawManager::BeginIdle(RPBsbDrawState*) {}
void RPBsbDrawManager::UpdateIdle(RPBsbDrawState*) {}

inline void RPBsbDrawManager::Frame::Read(RPGrpScreen* screen, int offset) {
    int left, top;
    u16 w, h;
    h = screen->GetHeight();
    w = screen->GetWidth();
    top = int(screen->GetPosition().y);
    if (offset) top = s16(top - offset);
    left = screen->GetPosition().x;
    x = left + w / 2;
    y = top + h / 2;
    width = w;
    height = h;
}

void RPBsbDrawManager::BeginSlide(RPBsbDrawState*) {
    RPGrpScreen* screen = mpScreens[mScreen];
    mFrom.Read(screen, 0);
    mTo.Read(screen, 140);
    mTime = 0.0f;
}

inline void RPBsbDrawManager::Frame::Apply(RPGrpScreen* screen) const {
    SizeScreen(screen, x, y, width, height);
}

static inline RPBsbDrawManager::Frame Blend(const RPBsbDrawManager::Frame& a,
                                            const RPBsbDrawManager::Frame& b, f32 t) {
    if (t > 1.0f) t = 1.0f;
    else if (t < 0.0f) t = 0.0f;
    RPBsbDrawManager::Frame frame;
    frame.x = t * (b.x - a.x) + a.x;
    frame.y = t * (b.y - a.y) + a.y;
    frame.width = t * (b.width - a.width) + a.width;
    frame.height = t * (b.height - a.height) + a.height;
    return frame;
}

void RPBsbDrawManager::UpdateSlide(RPBsbDrawState*) {
    Blend(mFrom, mTo, mTime / sSlideTime).Apply(mpScreens[mScreen]);
    if (++mTime > sSlideTime) {
        mTime = sSlideTime;
        EnableViews(true, false);
    }
}

void RPBsbDrawManager::BeginReturn(RPBsbDrawState*) {
    RPGrpScreen* screen = mpScreens[mScreen];
    mTo = mFrom;
    mFrom.Read(screen, 0);
    mTime = 0.0f;
}

void RPBsbDrawManager::UpdateReturn(RPBsbDrawState*) {
    Blend(mFrom, mTo, mTime / sReturnTime).Apply(mpScreens[mScreen]);
    EnableViews(true, true);
    if (++mTime > sReturnTime) fn_801C48F4(this, &mIdle);
}

void RPBsbDrawManager::EnableViews(bool main, bool inset) {
    RPGrpRenderer* renderer = RPGrpRenderer::GetCurrent();
    if (main) {
        renderer->GetView(2)->EnableCalc();
        renderer->GetView(3)->EnableCalc();
    } else {
        renderer->GetView(2)->DisableCalc();
        renderer->GetView(3)->DisableCalc();
    }
    if (inset) {
        renderer->GetView(0)->EnableCalc();
        renderer->GetView(1)->DisableCalc();
    } else {
        renderer->GetView(0)->DisableCalc();
        renderer->GetView(1)->DisableCalc();
    }
}
