#include <Pack/RPGraphics.h>

RPGrpDrawPathLightMap::RPGrpDrawPathLightMap(EGG::ScnRenderer* pRenderer)
    : RPGrpDrawPath(pRenderer) {
    mpLightTextureManager = pRenderer->getLightManager()->GetLightTextureManager();
}

u16 RPGrpDrawPathLightMap::ReplaceModelTexture(u16 index, RPGrpModel* pModel) {
    if (pModel->GetKind() != RPGrpModel::Kind_RFL) {
        return mpLightTextureManager->replaceModelTexture(index,
                                                          pModel->GetModelEx());
    }

    RPGrpTexture texture(mpLightTextureManager->getTexture(index));
    return pModel->ReplaceTexture(mpLightTextureManager->getTexture(index)->getName(),
                                  texture, true);
}
