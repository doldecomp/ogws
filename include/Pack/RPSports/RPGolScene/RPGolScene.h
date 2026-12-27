#ifndef RP_SPORTS_GOL_SCENE_H
#define RP_SPORTS_GOL_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPSportsCommon.h>

//! @addtogroup rp_gol
//! @{

class RPGolMain;

/**
 * @brief Sports Pack Golf scene
 */
class RPGolScene : public RPSportsBaseScene {
public:
    virtual ~RPGolScene() override; // at 0x8

    virtual void OnConfigure() override;    // at 0x5C
    virtual void OnLoadResource() override; // at 0x60
    virtual void OnReset() override;        // at 0x64
    virtual void OnCalculate() override;    // at 0x68
    virtual void OnUserDraw() override;     // at 0x6C
    virtual void OnDebugDraw() override;    // at 0x70
    virtual void OnExit() override;         // at 0x74

private:
    RPGolMain* mpMain; // at 0x9C
};

//! @}

#endif
