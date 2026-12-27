#ifndef RP_SPORTS_BOW_FIELD_H
#define RP_SPORTS_BOW_FIELD_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowObjBase.h>

//! @addtogroup rp_bow
//! @{

class RPBowField : public RPBowObjBase {
public:
    virtual ~RPBowField(); // at 0x8
    virtual void resetScene();     // at 0xC
    virtual void draw(void* pCtx); // at 0x10
    virtual void update();         // at 0x14

    RPGrpModel* mSlotModels[4];     // offset 0x4, size 0x10
    RPGrpModel* mSlotAltModels[4];  // offset 0x14, size 0x10
    RPGrpModel* mModels[8];         // offset 0x24, size 0x20
    // mModels[0]: Regular alley Lanes model
    // mModels[1]: Power Throws area model. This is the entire Power Throws room, no culling like with the normal alley.
    // mModels[2]: Regular alley static pins model. Pins that are never interacted with and are outside of the 7 active lanes.
    // mModels[3]: Regular alley lounge area model.
    // mModels[4]: Left Power Throws bumper.
    // mModels[6]: Left Power Throws bumper reflection.
    // mModels[5]: Right Power Throws bumper.
    // mModels[7]: Right Power Throws bumper reflection.
    u32 mSceneFlags;                // offset 0x44, size 0x4
    u32 mCurrentSlotIndex;          // offset 0x48, size 0x4
    f32 mBumperPosition;            // offset 0x4C, size 0x4

    void setModels(RPGrpModel* laneModel, RPGrpModel* powerThrowsRoomModel, RPGrpModel* staticPinsModel, RPGrpModel* loungeModel, RPGrpModel* leftBumperModel, RPGrpModel* leftBumperReflModel, RPGrpModel* rightBumperModel, RPGrpModel* rightBumperReflModel);
    void setModelSlot(int index, RPGrpModel* model, RPGrpModel* altModel) ;
    void updateModelsLoop1(nw4r::math::MTX34* mtx);
    void updateModelsLoop2(nw4r::math::MTX34* mtx);
    void updateModelsLoop3(nw4r::math::MTX34* mtx);
};

//! @}

#endif
