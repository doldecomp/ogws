#include <Pack/RPGraphics.h>

MEMAllocator* RPGrpModelScene::spPathAllocator;

RPGrpModelScene::~RPGrpModelScene() {
    delete mpScnRootEx;
}

void RPGrpModelScene::CalcView() {
    mpScnRootEx->UpdateFrame();
    mpScnRootEx->CalcWorld();
}

void RPGrpModelScene::g_calc_background() {
    mIdx = 0;
    mpScnRootEx->CalcVtx();
    mpScnRootEx->CalcMaterial();
}

void RPGrpModelScene::setupEnvironment() const {
    mpScnRootEx->getScreen().SetProjectionGX();
    mpLightManager->SetChanAmbColor();
    mpLightManager->LoadObjIndxGX();
    mpFogManager->GetFog(0)->SetGX();
}

void RPGrpModelScene::DrawPrepare(const RPGrpCamera* pCamera,
                                  const RPGrpScreen* pScreen) {
    mpScnRootEx->SetCurrentCamera(mIdx++, pCamera->GetSavedCameraMatrix(),
                                  *pScreen);
    mpScnRootEx->CalcView();
}

void RPGrpModelScene::DrawFinish() {
    mpScnRootEx->finishDraw();
}

#if defined(VERSION_RSPE01_01)
void RPGrpModelScene::setDrawPriority(RPGrpModel* pModel) const {
    u8 group = pModel->GetDrawGroup();
    pModel->GetScnObj()->SetPriorityDrawOpa(
        static_cast<u8>(pModel->GetPriorityOpa() + mpPriorityOpa[group]));
    pModel->GetScnObj()->SetPriorityDrawXlu(
        static_cast<u8>(pModel->GetUnk4() + mpPriorityXlu[group]));
}

void RPGrpModelScene::appendModel(RPGrpModel* pModel) {
    ModelList& list = mpModelLists[0];
    if (list.tail != NULL) {
        list.tail->mpEntryNext = pModel;
    } else {
        list.head = pModel;
    }
    list.tail = pModel;
}
#endif

void RPGrpModelScene::setProjection(RPGrpProjectionObject* pObject) {
    mpProjections[pObject->GetViewNo()] = pObject;
}

void RPGrpModelScene::clearProjection(RPGrpProjectionObject* pObject) {
    mpProjections[pObject->GetViewNo()] = NULL;
}

void RPGrpModelScene::BeforeCalcBackground() {}

#if defined(VERSION_RSPE01_01)
void RPGrpModelScene::PreCalculate() {
    for (int i = 0; i < mModelListCount; ++i) {
        ModelList& list = mpModelLists[i];
        for (RPGrpModel* model = list.head; model != NULL;
             model = model->mpEntryNext) {
            model->mFlags &= ~RPGrpModel::EFlag_Entered;
        }
        list.head = list.tail = NULL;
    }
    mpScnRoot->Clear();
    mSceneFlags |= 0x10;
}
#endif
