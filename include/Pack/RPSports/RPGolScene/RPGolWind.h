#ifndef RP_GOL_WIND_H
#define RP_GOL_WIND_H
#include <Pack/RPSports/RPGolScene/RPGolModel.h>

class RPSysEffect;
class RPGolSoundActor;

class RPGolWindBase : public RP_DEBUG_STUB_1 {};

class RPGolWind : public RPGolWindBase {
public:
    RPGolWind();
    virtual ~RPGolWind();
    void SetWind(int direction, int speed);
    void LoadResource();
    void Update();
    void Draw();
    void GetVelocity(nw4r::math::VEC3& out, f32 height) const;
    static u32 RandomLight();
    static u32 RandomModerate();
    static u32 RandomStrong();
    void PlayDisplaySound();
    int GetStrength() const { return mStrength; }

private:
    f32 mDirection;
    f32 mAngle;
    f32 mSpeed;
    int mStrength;
    RPGolModel mGround;
    RPGolModel mArrow;
    RPSysEffect* mpEffect;
    RPGolSoundActor* mpSound;
};
#endif
