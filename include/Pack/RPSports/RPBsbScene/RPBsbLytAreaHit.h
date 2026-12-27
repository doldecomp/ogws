#ifndef RP_BSB_LYT_AREA_HIT_H
#define RP_BSB_LYT_AREA_HIT_H
#include <Pack/RPSports/RPBsbScene/RPBsbLytCommon.h>

class RPBsbLytAreaHit : public RPUtlLayoutObjBase {
public:
    RPBsbLytAreaHit();
    virtual ~RPBsbLytAreaHit();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual void Stop();
    virtual void BindTextBoxes();

    void Show();
    void Hide();
    void HideBall(int index);
    enum HitScore { MISS, HIT_1, HIT_2, HIT_3 };
    void PlayHit(int index, HitScore score);

private:
    enum { BALL_COUNT = 10 };
    f32 mUnk2C;
};
#endif
