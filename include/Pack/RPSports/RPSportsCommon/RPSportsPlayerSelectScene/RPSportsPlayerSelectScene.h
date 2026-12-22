#ifndef RP_SPORTS_COMMON_PLAYER_SELECT_SCENE_H
#define RP_SPORTS_COMMON_PLAYER_SELECT_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem/RPSysScene.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Sports Pack player select scene
 */
class RPSportsPlayerSelectScene : public RPSysScene {
public:
    /**
     * @brief Destructor
     */
    virtual ~RPSportsPlayerSelectScene() override; // at 0x8

    /**
     * @brief Setup scene members
     */
    virtual void Configure() override; // at 0x44

    /**
     * @brief Setup scene assets
     */
    virtual void LoadResource() override; // at 0x48

    /**
     * @brief Resets the scene
     */
    virtual void Reset() override; // at 0x4C

    /**
     * @brief Updates the scene
     */
    virtual void Calculate() override; // at 0x50

    /**
     * @brief Exits the scene
     */
    virtual void Exit() override; // at 0x54

    /**
     * @brief Draws the scene
     */
    virtual void UserDraw() override; // at 0x5C

private:
    char unk44[0x8C - 0x44];
};

//! @}

#endif
