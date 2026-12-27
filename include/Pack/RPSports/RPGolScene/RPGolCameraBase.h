#ifndef RP_GOL_CAMERA_BASE_H
#define RP_GOL_CAMERA_BASE_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <nw4r/math.h>

class RPGrpCamera;
struct RPGolCameraTarget;

struct TiltSettings {
    u8 pad[0x24];
    f32 angle;
};

struct TiltContext {
    u8 pad_0x0[8];
    TiltSettings* view;
    u8 pad_0xC[8];
    TiltSettings* settings;
    u8 pad_0x18[4];
    int treeOpacity;
};

extern TiltContext* lbl_804BF870;

class RPGolCameraObject : public RP_DEBUG_STUB_1 {};

class RPGolCameraBase : public RPGolCameraObject {
    friend class RPGolCameraManager;
    friend class RPGolBallManager;
    friend class RPGolTree;
    friend class RPGolWind;
public:
    RPGolCameraBase();
    virtual ~RPGolCameraBase() {}
    virtual f32 VF_0xC(const RPGolCameraTarget& target);
    virtual void Init();
    virtual void VF_0x14();
    virtual void VF_0x18(const RPGolCameraBase& other);
    virtual void Update();
    RPGrpCamera* GetCamera() const { return mpCamera; }

    f32 ScaledDistanceSq(const nw4r::math::VEC3& point) const;
    bool WithinRange(const nw4r::math::VEC3& point, f32 range) const;
    f32 ScaledDepth(const nw4r::math::VEC3& point) const;
    void GetAngles(nw4r::math::VEC2& angles) const;

    static void ResetOffset();
    static void StartOffset(f32 amount, f32 first, f32 second, f32 limit);
    static void UpdateOffset();
    static void EnableOffset();
    static bool IsOffsetReturning();

protected:
    void Apply();
    void ResetTransform();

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
    RPGrpCamera* GetCamera() const { return mpCamera; }
};

class RPGolCameraTilt : public RPGolCameraBase {
public:
    RPGolCameraTilt();
    virtual ~RPGolCameraTilt() {}
    virtual void Init();
    virtual void Update();
    RPGrpCamera* GetCamera() const { return mpCamera; }
};

#endif
