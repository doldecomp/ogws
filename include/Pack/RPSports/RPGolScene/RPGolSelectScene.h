#ifndef RP_SPORTS_GOL_COURSE_SELECT_SCENE_H
#define RP_SPORTS_GOL_COURSE_SELECT_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem.h>

//! @addtogroup rp_gol
//! @{

/**
 * @brief Sports Pack golf course select scene
 */
class RPGolCourseSelectScene : public RPSysScene {
public:
    virtual void UserDraw() override;     // at 0x5C

    virtual void Configure() override;    // at 0x44
    virtual void LoadResource() override; // at 0x48
    virtual void Reset() override;        // at 0x4C
    virtual void Calculate() override;    // at 0x50
    virtual void Exit() override;         // at 0x54

private:
    char unk44[0xE4 - 0x44];
};

//! @}

#endif
