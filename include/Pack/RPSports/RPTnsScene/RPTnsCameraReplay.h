#ifndef RP_SPORTS_TNS_CAMERA_REPLAY_H
#define RP_SPORTS_TNS_CAMERA_REPLAY_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTnsCameraBase.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Top-down / replay camera for Tennis
 */
class RPTnsCameraReplay : public RPTnsCameraBase {
public:
    RPTnsCameraReplay();
    virtual ~RPTnsCameraReplay() {} // at 0x8

    virtual void OnReset() override;     // at 0xC
    virtual void VF_0x10() override;     // at 0x10
    virtual void VF_0x14() override;     // at 0x14
    virtual void OnCalculate() override; // at 0x1C
};

//! @}

#endif
