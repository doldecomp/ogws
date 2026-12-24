#ifndef RP_SPORTS_COMMON_NUNCHUK_CHECK_SCENE_H
#define RP_SPORTS_COMMON_NUNCHUK_CHECK_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem/RPSysScene.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Sports Pack Nunchuk check scene
 */
class RPSportsNunchukCheckScene : public RPSysScene, public IRPSysHostIOSocket {
public:
    virtual ~RPSportsNunchukCheckScene() override; // at 0x8

    virtual void Configure() override;    // at 0x44
    virtual void LoadResource() override; // at 0x48
    virtual void Reset() override;        // at 0x4C
    virtual void Calculate() override;    // at 0x50
    virtual void Exit() override;         // at 0x54

    virtual void UserDraw() override; // at 0x70

private:
    char unk48[0x98 - 0x48];
};

//! @}

#endif
