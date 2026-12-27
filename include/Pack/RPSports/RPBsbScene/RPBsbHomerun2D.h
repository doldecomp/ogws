#ifndef RP_BSB_HOMERUN_2D_H
#define RP_BSB_HOMERUN_2D_H
#include <Pack/RPSports/RPBsbScene/RPBsbObjectBase.h>

class RPBsbLytHomerun;

class RPBsbHomerun2D : public RPUtlObjBase {
public:
    RPBsbHomerun2D();
    virtual ~RPBsbHomerun2D();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x1C();
    virtual void Stop();
    void SetLayout(RPBsbLytHomerun* layout) { mpLayout = layout; }

    void Show(int id);
    void VF_80274A58(int value);
    void VF_80274A24(int side, int value);
    void BeginFade();
private:
    RPBsbLytHomerun* mpLayout;
    int mState;
    f32 mAlpha;
    int mLayoutId;
};
#endif
