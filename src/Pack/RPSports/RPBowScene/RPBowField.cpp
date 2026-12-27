#include <Pack/RPSports/RPBowScene/RPBowField.h>

// Lane centers defined by RPBowLaneManager
extern f32 gLaneXOffsets[];

/**
 * @brief Destructor
 */
RPBowField::~RPBowField() {}

/**
 * @brief Sets the primary models for the alley scene
 *
 * @param pLaneModel Regular alley Lanes model
 * @param pPowerThrowsRoomModel Power Throws area model (entire room, no culling)
 * @param pStaticPinsModel Regular alley static pins model (outside of the 7 active lanes)
 * @param pLoungeModel Regular alley lounge area model
 * @param pLeftBumperModel Left Power Throws bumper
 * @param pLeftBumperReflModel Left Power Throws bumper reflection
 * @param pRightBumperModel Right Power Throws bumper
 * @param pRightBumperReflModel Right Power Throws bumper reflection
 */
void RPBowField::setModels(RPGrpModel* pLaneModel, RPGrpModel* pPowerThrowsRoomModel, RPGrpModel* pStaticPinsModel, RPGrpModel* pLoungeModel, RPGrpModel* pLeftBumperModel, RPGrpModel* pLeftBumperReflModel, RPGrpModel* pRightBumperModel, RPGrpModel* pRightBumperReflModel) {
    mModels[0] = pLaneModel;
    mModels[1] = pPowerThrowsRoomModel;
    mModels[2] = pStaticPinsModel;
    mModels[3] = pLoungeModel;
    mBumpers[0][0] = pLeftBumperModel;
    mBumpers[1][0] = pLeftBumperReflModel;
    mBumpers[0][1] = pRightBumperModel;
    mBumpers[1][1] = pRightBumperReflModel;
}

/**
 * @brief Sets a specific model slot for rendering
 *
 * @param index Slot index
 * @param pModel Main model
 * @param pAltModel Alternate model
 */
void RPBowField::setModelSlot(int index, RPGrpModel* pModel, RPGrpModel* pAltModel) {
    mSlotModels[0][index] = pModel;
    mSlotModels[1][index] = pAltModel;
}

/**
 * @brief Resets scene variables to default
 */
void RPBowField::resetScene() {
    mSceneFlags = 1;
    mCurrentSlotIndex = 0;
    mBumperPosition = 0.0f;
}

/**
 * @brief Updates all models bound to the alley manager
 */
void RPBowField::draw(void* /* pCtx */) {
    nw4r::math::MTX34 mtx;
    PSMTXIdentity(mtx.mtx);

    for (int i = 0; i < 4; i++) {
        if (mSceneFlags & (1u << i)) {
            nw4r::g3d::ScnObj* pScnObj = mModels[i]->GetScnObj();
            if (pScnObj != NULL) {
                pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
            }
            mModels[i]->UpdateFrame();
            mModels[i]->Calc();
            mModels[i]->Entry();
        }
    }

    if (mSceneFlags & 1) {
        for (int i = 0; i < 4; i++) {
            u32 selected = i == mCurrentSlotIndex;
            mtx.m[0][3] = gLaneXOffsets[i];

            nw4r::g3d::ScnObj* pScnObj = mSlotModels[selected][i]->GetScnObj();
            if (pScnObj != NULL) {
                pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
            }

            mSlotModels[selected][i]->UpdateFrame();
            mSlotModels[selected][i]->Calc();
            mSlotModels[selected][i]->Entry();
        }
    }

    if (mSceneFlags & 2) {
        for (int pass = 0; pass < 2; pass++) {
            f32 sign = (pass == 0) ? -mBumperPosition : mBumperPosition;
            mtx.m[0][3] = sign;

            nw4r::g3d::ScnObj* pScnObjA = mBumpers[pass][0]->GetScnObj();
            if (pScnObjA != NULL) {
                pScnObjA->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
            }
            mBumpers[pass][0]->UpdateFrame();
            mBumpers[pass][0]->Calc();
            mBumpers[pass][0]->Entry();

            nw4r::math::MTX34 mirrorMtx = mtx;
            mirrorMtx.m[1][0] *= -1.0f;
            mirrorMtx.m[1][1] *= -1.0f;
            mirrorMtx.m[1][2] *= -1.0f;
            mirrorMtx.m[1][3] *= -1.0f;

            nw4r::g3d::ScnObj* pScnObjB = mBumpers[pass][1]->GetScnObj();
            if (pScnObjB != NULL) {
                pScnObjB->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mirrorMtx);
            }
            mBumpers[pass][1]->UpdateFrame();
            mBumpers[pass][1]->Calc();
            mBumpers[pass][1]->Entry();
        }
    }
}

void RPBowField::update() {}
