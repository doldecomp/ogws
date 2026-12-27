#ifndef RP_BSB_LYT_GAME_RESULT_H
#define RP_BSB_LYT_GAME_RESULT_H
#include <Pack/RPSports/RPBsbScene/RPBsbLytCommon.h>

class RPBsbSequenceVs;
class RPSysKokeshiIcon;

class RPBsbLytGameResult : public RPUtlLayoutObjBase {
public:
    RPBsbLytGameResult();
    virtual ~RPBsbLytGameResult();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x1C();
    virtual void Stop();
    virtual void BindTextBoxes();

    void Show(RPBsbSequenceVs* sequence);
    bool IsFinished() const;

private:
    void StartButton();
    void SetScores(RPBsbSequenceVs* sequence) DECOMP_DONT_INLINE;
    void SetScore(int team, int column, s32 value, bool visible);

    f32 mTime;
    int mState;
    RPSysKokeshiIcon* mpIcons[2];
};
#endif
