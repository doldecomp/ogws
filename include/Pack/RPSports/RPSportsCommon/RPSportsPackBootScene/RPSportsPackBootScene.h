#ifndef RP_SPORTS_COMMON_PACK_BOOT_SCENE_H
#define RP_SPORTS_COMMON_PACK_BOOT_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem/RPSysScene.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Sports Pack bootup scene
 */
class RPSportsPackBootScene : public RPSysScene {
public:
    /**
     * @brief Destructor
     */
    virtual ~RPSportsPackBootScene() override; // at 0x8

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
     * @brief Asynchronous task
     */
    virtual void taskAsync() override; // at 0x58

    /**
     * @brief Draws the scene
     */
    virtual void UserDraw() override; // at 0x5C

private:
    char unk44[0x58 - 0x44];
};

//! @}

#endif
