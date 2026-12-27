#ifndef RP_BSB_SPEED_2D_H
#define RP_BSB_SPEED_2D_H
#include <Pack/RPSports/RPBsbScene/RPBsbObjectBase.h>

class RPBsbLytCommon;

class RPBsbSpeed2D : public RPUtlObjBase {
public:
    RPBsbSpeed2D();
    virtual ~RPBsbSpeed2D();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x1C();
    virtual void Stop();
    void SetLayout(RPBsbLytCommon* layout) { mpLayout = layout; }

    void Show(f32 speed, int pitchType);

private:
    RPBsbLytCommon* mpLayout;
    int mState;
    int mTimer;
    f32 mAlpha;
    int mSpeed;
    int mPitchType;
    bool mFlag;
};
#endif
