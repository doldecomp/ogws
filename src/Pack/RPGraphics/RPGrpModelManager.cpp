#include <Pack/RPGraphics.h>

RPGrpModelManager* RPGrpModelManager::spCurrent;

void RPGrpModelManager::PreCalculate() {
    for (int i = 0; i < MAX_SCENE; ++i) {
        if (mpModelScenes[i] != NULL) {
            mpModelScenes[i]->PreCalculate();
        }
    }
}

#if defined(VERSION_RSPE01_01)
void RPGrpModelManager::Destruct() {
    mpResManager->TerminateAll();
    if (spCurrent == this) {
        SetCurrentNull();
    }
}

void RPGrpModelManager::SetCurrentNull() {
    RPGrpModel::SetAllocator(NULL);
    RPGrpModelScene::spPathAllocator = NULL;
    RPGrpModelResManager::SetCurrentNull();
    spCurrent = NULL;
}
#endif

RPGrpDrawPathManager* RPGrpModelManager::GetDrawPathManager(u8 scene) const {
    return mpModelScenes[scene]->mpDrawPathManager;
}

EGG::LightManager* RPGrpModelManager::GetLightManager(u8 scene) const {
    return mpModelScenes[scene]->mpLightManager;
}

EGG::FogManager* RPGrpModelManager::GetFogManager(u8 scene) const {
    return mpModelScenes[scene]->mpFogManager;
}

void RPGrpModelManager::CalcBackground() {
    RPGrpModelScene::BeforeCalcBackground();
    for (int i = 0; i < MAX_SCENE; ++i) {
        if (mpModelScenes[i] != NULL) {
            mpModelScenes[i]->g_calc_background();
        }
    }
}

void RPGrpModelManager::DrawFinish() {
    for (int i = 0; i < MAX_SCENE; ++i) {
        if (mpModelScenes[i] != NULL) {
            mpModelScenes[i]->DrawFinish();
        }
    }
}

#if defined(VERSION_RSPE01_01)
inline void RPGrpModelManager::calcViews() {
    for (int i = 0; i < MAX_SCENE; ++i) {
        if (mpModelScenes[i] != NULL) {
            mpModelScenes[i]->CalcView();
        }
    }
}

void RPGrpModelManager::PostCalculate() {
    if (mSkipCalculation) {
        return;
    }

    calcViews();
    if (RPGrpModel::spEntryTail != NULL) {
        RPGrpModel::spEntryTail->mpEntryNext = NULL;
        for (RPGrpModel* model = RPGrpModel::spEntryHead; model != NULL;
             model = model->mpEntryNext) {
            mpModelScenes[model->GetDrawScene()]->appendModel(model);
        }
        RPGrpModel::spEntryHead = RPGrpModel::spEntryTail = NULL;
    }

    for (int i = 0; i < MAX_SCENE; ++i) {
        if (mpModelScenes[i] != NULL) {
            mpModelScenes[i]->CalcDrawList();
        }
    }
}
#endif
