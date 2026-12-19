#ifndef RP_SPORTS_BOW_SCENE_H
#define RP_SPORTS_BOW_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPSportsCommon.h>

//! @addtogroup rp_bow
//! @{

class RPBowScene : public RPSportsBaseScene, public IRPSysHostIOSocket {
public:
    virtual void OnConfigure() override;    // at 0x5C
    virtual void OnLoadResource() override; // at 0x60
    virtual void OnReset() override;        // at 0x64
    virtual void OnCalculate() override;    // at 0x68
    virtual void OnUserDraw() override;     // at 0x6C
    virtual void OnExit() override;         // at 0x74

private:
    char unkA0[0x13C - 0xA0];
};

//! @}

#endif
