#ifndef RP_BSB_RESULT_2D_H
#define RP_BSB_RESULT_2D_H
#include <Pack/RPSports/RPBsbScene/RPBsbObjectBase.h>

class RPUtlLayoutSimpleBase;
class RPBsbSimpleResultLayout;

class RPBsbResult2D : public RPUtlObjBase {
public:
    RPBsbResult2D();
    virtual ~RPBsbResult2D();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x1C();
    virtual void Stop();
    void SetLayout(RPUtlLayoutSimpleBase* layout) { mpResult = layout; }

private:
    RPUtlLayoutSimpleBase* mpResult;
    RPBsbSimpleResultLayout* mpSimpleResult;
    int mState;
    f32 mTimer;
    int mUnk24;
    int mUnk28;
    int mUnk2C;
};

#endif
