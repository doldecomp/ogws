#ifndef RP_SPORTS_BSB_SCENE_H
#define RP_SPORTS_BSB_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPSportsCommon.h>

//! @addtogroup rp_bsb
//! @{

class RPUtlObjBase;
class RPBsbMain;
class RPBsbSound;

/**
 * @brief Sports Pack Baseball scene
 */
class RPBsbScene : public RPSportsBaseScene {
public:
    virtual void OnConfigure() override;    // at 0x5C
    virtual void OnLoadResource() override; // at 0x60
    virtual void OnReset() override;        // at 0x64
    virtual void OnCalculate() override;    // at 0x68
    virtual void OnUserDraw() override;     // at 0x6C
    virtual void OnDebugDraw() override;    // at 0x70
    virtual void OnExit() override;         // at 0x74

private:
    RPUtlObjBase* mpRoot; // at 0x9C
    RPBsbMain* mpMain;    // at 0xA0
    RPBsbSound* mpSound;  // at 0xA4
};

//! @}

#endif
