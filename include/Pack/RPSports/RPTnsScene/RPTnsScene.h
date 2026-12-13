#ifndef RP_SPORTS_TNS_SCENE_H
#define RP_SPORTS_TNS_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPSportsCommon.h>

//! @addtogroup rp_tns
//! @{

// Forward declarations
class RPTnsMain;

/**
 * @brief Sports Pack Tennis scene
 */
class RPTnsScene : public RPSportsBaseScene {
public:
    virtual void pauseCallBack(bool enter) override; // at 0x40
    virtual void OnConfigure() override;             // at 0x5C
    virtual void OnLoadResource() override;          // at 0x60
    virtual void OnReset() override;                 // at 0x64
    virtual void OnCalculate() override;             // at 0x68
    virtual void OnUserDraw() override;              // at 0x6C
    virtual void OnDebugDraw() override;             // at 0x70
    virtual void OnExit() override;                  // at 0x74

private:
    RPTnsMain* mpMain; // at 0x9C
};

//! @}

#endif
