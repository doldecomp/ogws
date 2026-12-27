#ifndef RP_GOL_CAMERA_SHOT_H
#define RP_GOL_CAMERA_SHOT_H
#include <Pack/RPSports/RPGolScene/RPGolCameraBase.h>

class RPGolCameraShot : public RPGolCameraBase {
    friend class RPGolCameraManager;

public:
    RPGolCameraShot();
    const Vec* GetPosition() const {
        return reinterpret_cast<const Vec*>(mpPosition);
    }

private:
    u8 mUnk48[8];
    f32 mWeight;
    bool mFlag;
    bool mAlternate;
};
#endif
