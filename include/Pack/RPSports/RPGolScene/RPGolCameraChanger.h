#ifndef RP_GOL_CAMERA_CHANGER_H
#define RP_GOL_CAMERA_CHANGER_H
#include <Pack/RPSports/RPGolScene/RPGolCameraBase.h>

class RPGolCameraShot;
class RPGolCameraZoom;

class RPGolCameraChanger : public RPGolCameraObject {
public:
    virtual ~RPGolCameraChanger() {}
    bool CheckZoom(RPGolCameraZoom* camera);
    bool IsBallDistant(const RPGolCameraShot* camera) const;
};

#endif
