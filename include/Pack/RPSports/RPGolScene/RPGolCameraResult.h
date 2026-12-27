#ifndef RP_GOL_CAMERA_RESULT_H
#define RP_GOL_CAMERA_RESULT_H
#include <Pack/RPSports/RPGolScene/RPGolCameraBase.h>

class RPGolCameraResult : public RPGolCameraBase {
public:
    RPGolCameraResult();
    virtual ~RPGolCameraResult() {}
    virtual f32 VF_0xC(const RPGolCameraTarget& target);
    virtual void VF_0x14();
    virtual void VF_0x18(const RPGolCameraBase& other);
    virtual void Update();
};

#endif
