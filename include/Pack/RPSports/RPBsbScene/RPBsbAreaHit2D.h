#ifndef RP_BSB_AREA_HIT_2D_H
#define RP_BSB_AREA_HIT_2D_H
#include <Pack/RPSports/RPBsbScene/RPBsbObjectBase.h>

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

    void Show();
    void VF_80283EAC();
    void VF_80283EA4();
    void BeginFade();
private:
    void* mpLayout;
    int mState;
    f32 mAlpha;
    int mLayoutId;
};
#endif
