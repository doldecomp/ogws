#ifndef RP_BSB_LYT_PLAYER_INFO_H
#define RP_BSB_LYT_PLAYER_INFO_H
#include <Pack/RPSports/RPBsbScene/RPBsbLytCommon.h>

class RPBsbAvatar;

class RPBsbLytPlayerInfo : public RPUtlLayoutObjBase {
public:
    RPBsbLytPlayerInfo();
    virtual ~RPBsbLytPlayerInfo();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x1C();
    virtual void Stop();
    virtual void BindTextBoxes();

    void Show(RPBsbAvatar* avatar, f32 duration);

private:
    void SetPlayer(RPBsbAvatar* avatar) DECOMP_DONT_INLINE;
    void UpdateLEDs() DECOMP_DONT_INLINE;
    void BindPane(int animation, int pane);

    f32 mTime;
    int mState;
    int mPlayer;
    bool mIsCpu;
    bool mFirstBat;
};
#endif
