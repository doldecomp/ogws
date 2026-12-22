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
    /**
     * @brief Destructor
     */
    virtual ~RPSportsNunchukCheckScene() override; // at 0x8

    /**
     * @brief Setup scene members
     */
    virtual void Configure() override; // at 0x44
    /**
     * @brief Setup scene assets
     */
    virtual void LoadResource() override; // at 0x48
    /**
     * @brief Setup scene state
     */
    virtual void Reset() override; // at 0x4C
    /**
     * @brief Run scene logic
     */
    virtual void Calculate() override; // at 0x50
    /**
     * @brief Exit scene
     */
    virtual void Exit() override; // at 0x54

    /**
     * @brief Draws the scene
     */
    virtual void UserDraw() override; // at 0x70

private:
    char unk48[0x98 - 0x48];
};

//! @}

#endif
