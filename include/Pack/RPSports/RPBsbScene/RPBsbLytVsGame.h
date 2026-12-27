#ifndef RP_BSB_LYT_VS_GAME_H
#define RP_BSB_LYT_VS_GAME_H
#include <Pack/RPSports/RPBsbScene/RPBsbLytCommon.h>

class RPSysKokeshiIcon;

class RPBsbLytVsGame : public RPUtlLayoutObjBase {
public:
    RPBsbLytVsGame();
    virtual ~RPBsbLytVsGame();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x1C();
    virtual void Stop();
    virtual void BindTextBoxes();
    virtual void VF_0x2C();

    void SetCpuIndex(int team, int index);
    void SetCpu(int team, int cpu);
    void Show();
    void Hide();
    void PlayScore(int team);
    int IsScoreReady(int team);
    void SetInning(int inning);
    void SetScore(int team, int score);
    void SetBattingTeam(int team);
    void SetBalls(int count);
    void SetStrikes(int count);
    void SetOuts(int count);
    void ShowRunner(int base);
    void HideRunner(int base);

private:
    void CreateIcons();
    f32 mTime;
    bool mRunner[3];
    int mBalls;
    int mStrikes;
    int mOuts;
    int mCpuIndex[2];
    int mCpu[2];
    RPSysKokeshiIcon* mpIcons[2];
};
#endif
