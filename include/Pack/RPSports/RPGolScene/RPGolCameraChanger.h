#ifndef RP_GOL_CAMERA_CHANGER_H
#define RP_GOL_CAMERA_CHANGER_H
#include <Pack/types_pack.h>

class RPGolCameraShot;
class RPGolCameraZoom;

class RPGolCameraChanger {
public:
    bool CheckZoom(RPGolCameraZoom* camera);
    bool IsBallDistant(const RPGolCameraShot* camera) const;
};

#endif
