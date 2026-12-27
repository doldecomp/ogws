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
class RPSportsLytSkillGraph;
class RPSportsLytVsPlayer;
class RPSportsLytTrainingResult;
class RPSportsLytTrainingRanking;
class RPSportsLytReplay;
class RPSportsResultSequence;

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

    void StartResult();
    RPSportsLytSkillGraph* GetSkillGraph() const { return mpSkillGraph; }
    RPSportsWipeText3D* GetWipeText() const { return mpWipeText; }
    RPSportsLytGameStart* GetGameStart() const { return mpGameStart; }
    int GetSport() const { return mSport; }
    RPSportsSkipAButton* GetSkipAButton() const { return mpSkipAButton; }
    RPSportsCpuData* GetCpuData() const { return mpCpuData; }
    RPSportsLytABPress* GetABPress() const { return mpABPress; }
    RPSportsLytPlayerIntro* GetPlayerIntro() const { return mpPlayerIntro; }

    void SetSkipEnabled(bool enabled) {
        if (mMode != 1) {
            mSkipEnabled = enabled;
        }
    }
    RPSportsResultSequence* GetResultSequence() const { return mpResultSequence; }

private:
    void ConfigureCommon() DECOMP_DONT_INLINE;
    void LoadCommon() DECOMP_DONT_INLINE;
    void ResetCommon() DECOMP_DONT_INLINE;
    void CalculateCommon() DECOMP_DONT_INLINE;
    void DrawCommon() DECOMP_DONT_INLINE;
    bool CheckSkip(int channel);
    bool CheckSkip();

    int mMode; // at 0x44
    int mEvent;
    int mBlur;
    f32 mBlurAlpha;
    int mSport; // at 0x54
    int mSkipEnabled;
    int mDrawFade;
    RPSysMessage* mpMessage; // at 0x60
    RPSysMessage* mpCommonMessage;
    RPSportsLytSkillGraph* mpSkillGraph;
    RPSportsWipeText3D* mpWipeText;          // at 0x6C
    RPSportsLytGameStart* mpGameStart;       // at 0x70
    RPSportsLytPlayerIntro* mpPlayerIntro;   // at 0x74
    RPSportsLytVsPlayer* mpVsPlayer;
    RPSportsSkipAButton* mpSkipAButton; // at 0x7C
    RPSportsLytTrainingResult* mpTrainingResult;
    RPSportsLytTrainingRanking* mpTrainingRanking;
    RPSportsLytReplay* mpReplay;
    char unk8C[4];
    RPSportsCpuData* mpCpuData; // at 0x90
    RPSportsResultSequence* mpResultSequence;
    RPSportsLytABPress* mpABPress; // at 0x98

    static RPSportsBaseScene* spInstance;
    static wchar_t sEmptyMessage[4];
};

//! @}

#endif
