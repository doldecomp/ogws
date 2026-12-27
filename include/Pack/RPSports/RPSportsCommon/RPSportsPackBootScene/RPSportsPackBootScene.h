#ifndef RP_SPORTS_COMMON_PACK_BOOT_SCENE_H
#define RP_SPORTS_COMMON_PACK_BOOT_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem/RPSysScene.h>

//! @addtogroup rp_sports
//! @{

class RPSysProjectLocal;
class RPSysLayout;
class RPSysLytAnmObj;

/**
 * @brief Sports Pack bootup scene
 */
class RPSportsPackBootScene : public RPSysScene {
public:
    virtual ~RPSportsPackBootScene() override; // at 0x8

    virtual void Configure() override;    // at 0x44
    virtual void LoadResource() override; // at 0x48
    virtual void Reset() override;        // at 0x4C
    virtual void Calculate() override;    // at 0x50
    virtual void Exit() override;         // at 0x54
    virtual void taskAsync() override;    // at 0x58

    virtual void UserDraw() override; // at 0x5C

private:
    enum State { WaitForDisplay, Delay, WaitForInput, Leaving };

    void CheckInput() DECOMP_DONT_INLINE;

    RPSysProjectLocal* mpLocal; // at 0x44
    RPSysLayout* mpLayout;      // at 0x48
    RPSysLytAnmObj* mpAnimation; // at 0x4C
    State mState;                // at 0x50
    int mTimer;                  // at 0x54
};

//! @}

#endif
