#ifndef RP_BSB_AREA_HIT_2D_H
#define RP_BSB_AREA_HIT_2D_H
#include <Pack/RPSports/RPBsbScene/RPBsbLytAreaHit.h>

class RPBsbAreaHit2D : public RPUtlObjBase {
public:
    RPBsbAreaHit2D();
    virtual ~RPBsbAreaHit2D();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x1C();
    virtual void Stop();

    void SetLayout(RPBsbLytAreaHit* layout) { mpLayout = layout; }
    void Show();
    void HideBall(int index);
    void PlayHit(int index, RPBsbLytAreaHit::HitScore score);
    void BeginFade();
private:
    RPBsbLytAreaHit* mpLayout;
    int mState;
    f32 mAlpha;
    int mLayoutId;
};
#endif
