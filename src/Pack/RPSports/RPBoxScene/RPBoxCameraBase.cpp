#include <Pack/RPSports/RPBoxScene/RPBoxCameraBase.h>
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>
#include <egg/gfxe/eggScreen.h>

using namespace nw4r::math;
extern f32 lbl_804BDC30;
extern "C" void fn_802E4270(void* model, MTX34& out);

struct BoxCurveKeys {
    f32 start, value, slope;
    f32 end, endValue, endSlope;
};

class RPBoxCurve : private BoxCurveKeys {
public:
    RPBoxCurve(f32 slope0, f32 slope1) {
        start = 0.0f;
        value = 0.0f;
        slope = slope0;
        end = 1.0f;
        endValue = 1.0f;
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

static RPBoxCurve sSmooth(0.0f, 0.0f);
static RPBoxCurve sEaseOut(1.0f, 0.0f);
static RPBoxCurve sEaseIn(0.0f, 1.0f);

RPBoxCameraBase::~RPBoxCameraBase() {}

RPBoxCameraBase::RPBoxCameraBase() : mpScreen(NULL), mFov(45.0f) {}

void RPBoxCameraBase::Reset() {
    Identity();
    mStart.type = mEnd.type = View::Default;
    Start(0, 0);
    mPaused = false;
    mFov = EGG::Screen::GetTVMode() == EGG::Screen::TV_MODE_STD ? 50.0f : 45.0f;
}

void RPBoxCameraBase::Update() {
    switch (mState) {
    case 0:
        break;
    case 1:
        if (!mPaused) {
            SetCameraType(ECameraType_Anm);
            const f32 speed = lbl_804BDC30;
            mFrame += speed;
            if (mFrame >= mDuration) {
                mState = 0;
                mFrame = mDuration;
                mProgress = 1.0f;
            } else {
                mProgress = mFrame / mDuration;
            }
            SetAnmViewMatrix(Blend(mProgress, mCurve, mStart, mEnd));
        }
        break;
    }
    mPaused = false;
    RPGrpCamera::CalcMatrix();
}

void RPBoxCameraBase::Start(u16 duration, int curve) {
    mCurve = curve;
    mFrame = 0.0f;
    mDuration = duration;
    mProgress = 0.0f;
    mState = 1;
}

void RPBoxCameraBase::CaptureStart() {
    GetLookAt(mStart.look.target, mStart.look.position, mStart.look.up);
    mStart.type = View::Look;
}

void RPBoxCameraBase::SetStart(const LookAt& look) {
    mStart.look = look;
    mStart.type = View::Look;
}

void RPBoxCameraBase::SetStart(const Orbit& orbit) {
    mStart.orbit = orbit;
    mStart.type = View::Rotate;
}

void RPBoxCameraBase::SetEnd(const LookAt& look) {
    mEnd.look = look;
    mEnd.type = View::Look;
}

void RPBoxCameraBase::SetEnd(const Orbit& orbit) {
    mEnd.orbit = orbit;
    mEnd.type = View::Rotate;
}

MTX34 RPBoxCameraBase::Blend(f32 t, int curve, const View& start,
                            const View& end) {
    MTX34 out;
    const View* views[] = {&start, &end};
    MTX34 matrices[2];
    for (int i = 0; i < 2; ++i) {
        RPGrpCamera camera;
        switch (views[i]->type) {
        case View::Look:
            camera.SetCameraType(ECameraType_LookAt);
            camera.SetPosition(views[i]->look.position);
            camera.SetTarget(views[i]->look.target);
            camera.SetUp(0.0f, 1.0f, 0.0f);
            break;
        case View::Rotate:
            camera.SetCameraType(ECameraType_Orbit);
            camera.SetTarget(views[i]->orbit.target);
            camera.SetRotation(views[i]->orbit.rotation.x, views[i]->orbit.rotation.y,
                               views[i]->orbit.rotation.z);
            camera.SetDistance(views[i]->orbit.distance);
            break;
        case View::Default:
            camera.Identity();
            break;
        }
        camera.CalcMatrix();
        PSMTXCopy(camera.GetViewMatrix(), matrices[i]);
    }
    switch (curve) {
    case 0: break;
    case 1: t = sSmooth.Eval(t); break;
    case 2: t = sEaseOut.Eval(t); break;
    case 3: t = sEaseIn.Eval(t); break;
    }
    if (t <= 0.0f) {
        PSMTXCopy(matrices[0], out);
    } else if (t >= 1.0f) {
        PSMTXCopy(matrices[1], out);
    } else {
        Quaternion q[2], result;
        VEC3 p((1.0f - t) * matrices[0]._03 + t * matrices[1]._03,
               (1.0f - t) * matrices[0]._13 + t * matrices[1]._13,
               (1.0f - t) * matrices[0]._23 + t * matrices[1]._23);
        C_QUATMtx(&q[0], matrices[0]);
        C_QUATMtx(&q[1], matrices[1]);
        C_QUATSlerp(&q[0], &q[1], &result, t);
        PSMTXQuat(out, &result);
        out._03 = p.x;
        out._13 = p.y;
        out._23 = p.z;
    }
    return out;
}

static inline void OffsetAnchor(VEC3& out, const MTX34& m, VEC3& axis, f32 distance) {
    out.x = m._03;
    out.y = m._13;
    out.z = m._23;
    axis.x = m._01;
    axis.y = m._11;
    axis.z = m._21;
    out.x = axis.x * distance + out.x;
    out.y = axis.y * distance + out.y;
    out.z = axis.z * distance + out.z;
}

void RPBoxCameraBase::GetAnchor(u8 player, int type, VEC3& out) const {
    BoxDirectorPlayer* boxer = lbl_804BF958->roster->Get(player);
    switch (type) {
    case 0: {
        VEC3 axis;
        out = boxer->head->anchor->position;
        OffsetAnchor(out, boxer->head->matrix, axis, -2.0f);
        break;
    }
    case 1: {
        VEC3 offset(0.0f, 8.2f, 0.0f);
        PSMTXMultVec(boxer->matrix, offset, out);
        break;
    }
    case 2: {
        MTX34 matrix;
        fn_802E4270(boxer->model, matrix);
        VEC3 axis;
        OffsetAnchor(out, matrix, axis, -2.0f);
        break;
    }
    case 5: out = boxer->actions[0]->anchor->position; break;
    case 6: out = boxer->actions[1]->anchor->position; break;
    case 7: out = boxer->body->anchor->position; break;
    case 3: {
        VEC3 a, b;
        GetAnchor(0, 0, a);
        GetAnchor(1, 0, b);
        VEC3Add(&out, &a, &b);
        VEC3Scale(&out, &out, 0.5f);
        break;
    }
    case 4: {
        VEC3 a, b;
        GetAnchor(0, 1, a);
        GetAnchor(1, 1, b);
        VEC3Add(&out, &a, &b);
        VEC3Scale(&out, &out, 0.5f);
        break;
    }
    }
}

f32 RPBoxCameraBase::GetYaw(u8 player) const {
    const MTX34& m = lbl_804BF958->roster->Get(player)->matrix;
    return 180.0f * (Atan2Rad(m._02, m._22) / 3.1415927f);
}

void RPBoxCameraBase::Offset(VEC3& out, const VEC3& world, const VEC2& offset) const {
    VEC3 screen;
    GetWorldToScreen(&screen, world, mpScreen);
    screen.x += offset.x;
    screen.y += offset.y;
    GetScreenToWorld(&out, screen, mpScreen);
}
