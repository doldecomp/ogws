#include <Pack/RPKernel/RPSysLayout.h>
#include <RPGraphics.h>
#include <RPSystem.h>

u8 RPGrpRenderer::sCurrentViewNo;

void RPGrpRenderer::Begin() {
    f32 modify;

    sRendering = FALSE;
    sRenderPass = RENDERPASS_BEGIN;
    spCurrentScreen = &RPGrpScreen::GetRootScreen();
    EGG::GfxEngine::beginDraw();
    modify = RP_GET_INSTANCE(RPSysSystem)->getModifyRatio();
    EGG::StateGX::setModifyRatio(modify);
}

void RPGrpRenderer::StartDebugDraw() {
    EGG::Matrix34f mtx;

    RPGrpScreen clone(RPGrpScreen::GetRootScreen());
    clone.SetNearZ(0.0f);
    clone.SetFarZ(1.0f);
    clone.SetProjectionType(EGG::Frustum::PROJ_ORTHO);
    clone.SetProjectionGX();

    nw4r::math::MTX34Identity(&mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXLoadNrmMtxImm(mtx, GX_PNMTX0);
}

void RPGrpRenderer::End() {
    sRenderPass = RENDERPASS_END;
}

void RPGrpRenderer::CreateView3D(u8 viewNo, RPGrpCamera* camera,
                                 RPGrpScreen* screen) {
    RPGrpViewRender3D* render = new RPGrpViewRender3D(viewNo);

    render->Configure();
    render->AttachCamera(camera);
    render->AttachScreen(screen);

    mpDrawViews[viewNo] = render;
}

void RPGrpRenderer::AppendDrawObject(IRPGrpDrawObject* pObject) {
    if (mpDrawTail != NULL) {
        mpDrawTail->mpNext = pObject;
        mpDrawTail = pObject;
    } else {
        mpDrawTail = pObject;
        mpDrawHead = pObject;
    }
}

void RPGrpRenderer::Destruct() {
    mpModelManager->Destruct();
}

void RPGrpRenderer::BecomeCurrent() {
    spCurrent = this;
    mpModelManager->BecomeCurrent();
    RPGrpView::SetDrawSceneMax(RPGrpModelManager::MAX_SCENE);
}

void RPGrpRenderer::PreCalculate() {
    mpModelManager->PreCalculate();
}

void RPGrpRenderer::PostCalculate() {
    mpModelManager->SetSkipCalculation(!(mFlags & 1));
    mpModelManager->PostCalculate();
    if (mpDrawTail != NULL) {
        mpDrawTail->mpNext = NULL;
    }
    for (RPGrpView* view = mpViewHead; view != NULL; view = view->mpNextView) {
        view->Calc();
    }
}

void RPGrpRenderer::CalculateInPause() {
    mpModelManager->CalculateInPause();
    for (RPGrpView* view = mpViewHead; view != NULL; view = view->mpNextView) {
        view->Calc();
    }
}

void RPGrpRenderer::PrepareLayoutDraw() {
    EGG::StateGX::resetGX();
    RPSysLayout::drawInit();
}
