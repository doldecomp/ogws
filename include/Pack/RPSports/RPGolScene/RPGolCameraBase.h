#ifndef RP_GOL_CAMERA_BASE_H
#define RP_GOL_CAMERA_BASE_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

class RPGrpCamera;
struct RPGolCameraTarget;

class RPGolCameraObject : public RP_DEBUG_STUB_1 {};

class RPGolCameraBase : public RPGolCameraObject {
public:
    RPGolCameraBase();
    virtual ~RPGolCameraBase() {}
    virtual f32 VF_0xC(const RPGolCameraTarget& target);
    virtual void Init();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void Update() = 0;

protected:
    void Apply();

    int mType;
    f32 mRotation[3][3];
    f32 mPosition[3];
    f32 mFov;
    f32 (*mpRotation)[3];
    f32* mpPosition;
    RPGrpCamera* mpCamera;
};

class RPGolCameraStatic : public RPGolCameraBase {
public:
    RPGolCameraStatic();
    virtual ~RPGolCameraStatic() {}
    virtual void Update();
};

class RPGolCameraTilt : public RPGolCameraBase {
public:
    RPGolCameraTilt();
    virtual ~RPGolCameraTilt() {}
    virtual void Init();
    virtual void Update();
};

#endif
