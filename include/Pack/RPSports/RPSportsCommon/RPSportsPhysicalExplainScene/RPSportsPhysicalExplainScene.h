#ifndef RP_SPORTS_COMMON_PHYSICAL_EXPLAIN_SCENE_H
#define RP_SPORTS_COMMON_PHYSICAL_EXPLAIN_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Sports Pack Wii Fitness game explanation scene
 */
class RPSportsPhysicalExplainScene : public RPSysScene {
public:
    virtual ~RPSportsPhysicalExplainScene() override; // at 0x8

    virtual void Configure() override;    // at 0x44
    virtual void LoadResource() override; // at 0x48
    virtual void Reset() override;        // at 0x4C
    virtual void Calculate() override;    // at 0x50
    virtual void Exit() override;         // at 0x54
    virtual void UserDraw() override;     // at 0x5C

private:
    char unk44[0x60 - 0x44];
};

//! @}

#endif
