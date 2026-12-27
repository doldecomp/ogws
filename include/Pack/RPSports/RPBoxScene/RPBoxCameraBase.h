#ifndef RP_BOX_CAMERA_BASE_H
#define RP_BOX_CAMERA_BASE_H
#include <Pack/RPGraphics/RPGrpCamera.h>

struct BoxCurveKeys {
    f32 start, value, slope;
    f32 end, endValue, endSlope;
};

class RPBoxCurve : private BoxCurveKeys {
public:
    RPBoxCurve(f32 slope0, f32 slope1, f32 endpoint = 1.0f) {
        start = 0.0f;
        value = 0.0f;
        slope = slope0;
        end = 1.0f;
        endValue = endpoint;
        endSlope = slope1;
    }
    virtual ~RPBoxCurve();

    f32 Eval(f32 t) const {
        f32 elapsed = t - start;
        f32 x = elapsed / (end - start);
        f32 x2 = x * x;
        f32 d = x2 - x;
        return value + ((x + x) * d - x2) * (value - endValue) -
               elapsed * (x * slope - (slope + slope * d + endSlope * d));
    }
};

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
    virtual ~RPBoxCameraBase() {}
    virtual void Reset();
    virtual void Update();
    bool IsTransitioning() const { return mState == 1; }
    bool IsPaused() const { return mPaused; }
    void SetFov(f32 fov) { mFov = fov; }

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
