#ifndef RP_SPORTS_COMMON_BASE_SCENE_H
#define RP_SPORTS_COMMON_BASE_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem.h>

//! @addtogroup rp_sports
//! @{

class RPSportsWipeText3D;
class RPSportsLytGameStart;
class RPSportsLytPlayerIntro;
class RPSportsSkipAButton;
class RPSportsLytABPress;
class RPSportsCpuData;

/**
 * @brief Base class for Sports Pack scenes
 */
class RPSportsBaseScene : public RPSysScene {
public:
    virtual void Configure() override;
    virtual void LoadResource() override;
    virtual void Reset() override;
    virtual void Calculate() override;
    virtual void Exit() override;

    virtual void OnConfigure();
    virtual void OnLoadResource();
    virtual void OnReset();
    virtual void OnCalculate();
    virtual void OnUserDraw();
    virtual void OnDebugDraw();
    virtual void OnExit();

    virtual void UserDraw() override;
    virtual void DebugDraw() override;

    static const wchar_t* GetEmptyMessage() { return sEmptyMessage; }

    static RPSportsBaseScene* GetInstance() {
        return spInstance;
    }

    RPSysMessage* GetMessage() const {
        return mpMessage;
    }

    RPSportsWipeText3D* GetWipeText() const { return mpWipeText; }
    RPSportsLytGameStart* GetGameStart() const { return mpGameStart; }
    int GetSport() const { return mSport; }
    RPSportsSkipAButton* GetSkipAButton() const { return mpSkipAButton; }
    RPSportsCpuData* GetCpuData() const { return mpCpuData; }
    RPSportsLytABPress* GetABPress() const { return mpABPress; }
    RPSportsLytPlayerIntro* GetPlayerIntro() const { return mpPlayerIntro; }

private:
    char unk44[0x54 - 0x44];
    int mSport; // at 0x54
    char unk58[0x60 - 0x58];
    RPSysMessage* mpMessage; // at 0x60
    char unk64[0x6C - 0x64];
    RPSportsWipeText3D* mpWipeText;          // at 0x6C
    RPSportsLytGameStart* mpGameStart;       // at 0x70
    RPSportsLytPlayerIntro* mpPlayerIntro;   // at 0x74
    char unk78[4];
    RPSportsSkipAButton* mpSkipAButton; // at 0x7C
    char unk80[0x90 - 0x80];
    RPSportsCpuData* mpCpuData; // at 0x90
    char unk94[4];
    RPSportsLytABPress* mpABPress; // at 0x98

    static RPSportsBaseScene* spInstance;
    static wchar_t sEmptyMessage[4];
};

//! @}

#endif
