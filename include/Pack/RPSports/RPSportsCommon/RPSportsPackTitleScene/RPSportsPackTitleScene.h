#ifndef RP_SPORTS_COMMON_PACK_TITLE_SCENE_H
#define RP_SPORTS_COMMON_PACK_TITLE_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility.h>

class RPSysSystemWinMgr;
class RPSysMessage;
class RPSportsTitleBgModel;
class RPSportsTitleBgCamera;
class RPSportsLytTitle;
class RPSportsBuildTimeViewer;

//! @addtogroup rp_sports
//! @{

/**
 * @brief Sports Pack title screen scene
 */
class RPSportsPackTitleScene : public RPUtlLoadSaveDataScene {
public:
    virtual void UserDraw() override;     // at 0x5C

    virtual void Configure() override;    // at 0x44
    virtual void LoadResource() override; // at 0x48
    virtual void Reset() override;        // at 0x4C
    virtual void Calculate() override;    // at 0x50
    virtual void Exit() override;         // at 0x54

    virtual void StateLoadFinish() override; // at 0xB4

private:
    struct BatteryCheck {
        int channel;
        int state;
        int timer;

        BatteryCheck() : channel(0), state(0), timer(0) {}
        int Poll() DECOMP_DONT_INLINE;
    };

    enum State {
        WaitForDisplay = 17,
        WaitForBackground,
        WaitForPrompt,
        BatteryWarning,
        WaitForInput,
        LeavingTitle
    };

    void PrepareTitle();
    void ResetBatteryChecks();
    void CheckInput() DECOMP_DONT_INLINE;

    static RPSportsPackTitleScene* spInstance;

    int mState;
    const wchar_t* mpMessage;
    u32 mUnk4C;
    RPSysSystemWinMgr* mpWindow;
    BatteryCheck mBattery[4];
    RPSysMessage* mpCommonMessages;
    RPSysMessage* mpSportsMessages;
    RPSportsTitleBgModel* mpBackground;
    RPSportsTitleBgCamera* mpCamera;
    RPSportsLytTitle* mpTitle;
    int mTimer;
    RPSportsBuildTimeViewer* mpBuildTime;
};

//! @}

#endif
