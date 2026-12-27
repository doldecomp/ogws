#ifndef RP_BSB_LYT_HOMERUN_H
#define RP_BSB_LYT_HOMERUN_H
#include <Pack/RPSports/RPBsbScene/RPBsbLytCommon.h>

class RPBsbLytHomerun : public RPUtlLayoutObjBase {
public:
    RPBsbLytHomerun();
    virtual ~RPBsbLytHomerun();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual void Stop();
    virtual void BindTextBoxes();

    void Show();
    void Hide();
    void HideBall(int index);
    void PlayHit(int index);
    void PlayBigHit(int index);

private:
    enum { BALL_COUNT = 10 };
    f32 mUnk2C;
};
#endif
