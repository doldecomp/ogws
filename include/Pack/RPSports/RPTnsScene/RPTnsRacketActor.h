#ifndef RP_SPORTS_TNS_RACKET_ACTOR_H
#define RP_SPORTS_TNS_RACKET_ACTOR_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTnsActorBase.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Tennis racket / replayable actor subclass
 */
class RPTnsRacketActor : public RPTnsActorBase {
public:
    RPTnsRacketActor();
    virtual ~RPTnsRacketActor() {} // at 0x8

    virtual void OnReset() override;       // at 0xC
    virtual void VF_0x1C() override;       // at 0x1C
    virtual void VF_0x28(s32 arg) override; // at 0x28
    virtual void VF_0x2C() override;       // at 0x2C
    virtual void VF_0x30() override;       // at 0x30

private:
    u8* mpReplayBuf; // at 0x4C
};

//! @}

#endif
