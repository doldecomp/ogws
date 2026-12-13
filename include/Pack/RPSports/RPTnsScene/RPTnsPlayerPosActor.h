#ifndef RP_SPORTS_TNS_PLAYER_POS_ACTOR_H
#define RP_SPORTS_TNS_PLAYER_POS_ACTOR_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTnsActorBase.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Tennis player positioning actor subclass
 */
class RPTnsPlayerPosActor : public RPTnsActorBase {
public:
    RPTnsPlayerPosActor();
    virtual ~RPTnsPlayerPosActor() {} // at 0x8

    virtual void OnReset() override; // at 0xC
    virtual void VF_0x18() override; // at 0x18
    virtual void VF_0x1C() override; // at 0x1C
};

//! @}

#endif
