#include <Pack/RPSports/RPBowScene/RPBowObjBase.h>
#include <Pack/RPSports/RPBowScene/RPBowObjManager.h>

extern "C" void fn_801C3574(nw4r::math::MTX34* pMtx, CameraProjection* pProj,
                            RPBowCamera* pCamera);

void RPBowObjBase::resetScene() {}

/**
 * @brief Resets all registered objects and restores the initial draw groups.
 */
void RPBowObjManager::resetAllEntities() {
    for (int i = 0; i < OBJECT_COUNT; i++) {
        if (objects[i] != NULL) {
            objects[i]->resetScene();
        }
    }

    isAlternateMode = false;
    bDrawPropsActive = false;
    bDrawGroupA = false;
    bDrawGroupB = true;
    bDrawGroupC = true;
}

nw4r::math::MTX34* RPBowObjManager::processCamera(CameraProjection* pProj,
                                                  RPBowCamera* pCamera) {
    fn_801C3574(renderMatrix, pProj, pCamera);
    return renderMatrix;
}

void RPBowObjBase::draw(void* /* pCtx */) {}

void RPBowObjBase::update() {}

/**
 * @brief Updates each occupied slot in scene order.
 */
void RPBowObjManager::updateAllEntities() {
    for (int i = 0; i < OBJECT_COUNT; i++) {
        if (objects[i] != NULL) {
            objects[i]->update();
        }
    }
}

void RPBowObjBase::VF_0x1C(int /* flag */) {}

void RPBowObjBase::VF_0x20(int /* flag */) {}

void RPBowObjBase::VF_0x18() {}
