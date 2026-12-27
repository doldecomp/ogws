#ifndef RP_BSB_FEET_2D_H
#define RP_BSB_FEET_2D_H
#include <Pack/RPSports/RPBsbScene/RPBsbObjectBase.h>
#include <egg/math/eggVector.h>

class RPBsbBall;

class RPBsbLytCommon;

class RPBsbFeet2D : public RPUtlObjBase {
public:
    RPBsbFeet2D(RPBsbBall* pBall, const EGG::Vector3f& origin, f32 scale);
    virtual ~RPBsbFeet2D();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x1C();
    virtual void Stop();
    void SetLayout(RPBsbLytCommon* layout) { mpLayout = layout; }

    void Show();
    void SetDistance(int distance);
    void BeginFade();

private:
    RPBsbLytCommon* mpLayout;
    int mState;
    f32 mAlpha;
    f32 mScale;
    int mDistance;
    RPBsbBall* mpBall;
    EGG::Vector3f mOrigin;
};
#endif
