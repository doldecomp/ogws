#ifndef RP_GOL_CAMERA_DEMO_H
#define RP_GOL_CAMERA_DEMO_H
#include <Pack/RPSports/RPGolScene/RPGolCameraBase.h>

#include <nw4r/g3d.h>

class RPGolCameraDemo : public RPGolCameraBase {
    friend class RPGolCameraManager;
public:
    RPGolCameraDemo();
    virtual ~RPGolCameraDemo() {}
    virtual void VF_0x14();
    virtual void VF_0x18(const RPGolCameraBase& other);
    virtual void Update();

    void SetAnimation(u16 handle, const char* name, int frameCount);

private:
    nw4r::g3d::ResAnmScn mAnimation;
    int mFrame;
    int mFrameCount;
};

#endif
