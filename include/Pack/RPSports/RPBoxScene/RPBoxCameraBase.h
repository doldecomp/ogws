#ifndef RP_BOX_CAMERA_BASE_H
#define RP_BOX_CAMERA_BASE_H
#include <Pack/RPGraphics/RPGrpCamera.h>

class RPBoxCameraBase : public RPGrpCamera {
public:
    struct LookAt {
        Vec target, position, up;
    };
    struct Orbit {
        Vec target, rotation;
        f32 distance;
    };
    struct View {
        enum Type { Look, Rotate, Default };
        Type type;
        LookAt look;
        Orbit orbit;
    };

    RPBoxCameraBase();
    virtual ~RPBoxCameraBase();
    virtual void Reset();
    virtual void Update();

    void Start(u16 duration, int curve);
    void CaptureStart();
    void SetStart(const LookAt& look);
    void SetStart(const Orbit& orbit);
    void SetEnd(const LookAt& look);
    void SetEnd(const Orbit& orbit);
    void GetAnchor(u8 player, int type, nw4r::math::VEC3& out) const;
    f32 GetYaw(u8 player) const;
    void Offset(nw4r::math::VEC3& out, const nw4r::math::VEC3& world,
                const nw4r::math::VEC2& offset) const;

private:
    static nw4r::math::MTX34 Blend(f32 t, int curve, const View& start,
                      const View& end) DECOMP_DONT_INLINE;
    int mState;
    int mCurve;
    View mStart, mEnd;
    f32 mProgress;
    f32 mFrame;
    u16 mDuration;
    RPGrpScreen* mpScreen;
    bool mPaused;
    f32 mFov;
};
#endif
