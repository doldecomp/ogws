#ifndef RP_GOL_PIN_H
#define RP_GOL_PIN_H
#include <Pack/RPSports/RPGolScene/RPGolModel.h>
#include <Pack/RPGraphics/IRPGrpModelCallback.h>

class RPGolPin : public RPGolModel, public IRPGrpModelCallback {
public:
    RPGolPin();
    virtual void EditJointLocalMtx(RPGrpModel*, u16, nw4r::math::MTX34*,
                                   nw4r::math::VEC3*);
    virtual ~RPGolPin();

    void Update();
    void Reset();
    void StartHole();
    void Draw();
    void DrawPole();
    int CheckPole(const nw4r::math::VEC3&, f32, nw4r::math::VEC3*, f32*) const;
    void SetWind(int strength, f32 angle);
    bool CheckFlag(const nw4r::math::VEC3&, nw4r::math::VEC3*, f32*) const;
    void AddImpact(f32 amount);

private:
    void CheckVisibility();
    void ResetVisibility();
    f32 mOpacity;
    f32 mFadeFrames;
    bool mVisible;
    u16 mFlagJoint;
    u16 mNextJoint;
    RPGolModel mBack;
    f32 mWind;
    f32 mImpact;
    nw4r::math::VEC3 mAxes[3];
    nw4r::math::VEC3 mCenter;
};
#endif
