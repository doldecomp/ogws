#include <Pack/RPSports/RPGolScene/RPGolCameraBase.h>

struct TiltSettings {
    u8 pad[0x24];
    f32 angle;
};

struct TiltContext {
    u8 pad[0x14];
    TiltSettings* settings;
};

extern TiltContext* lbl_804BF870;
extern "C" void fn_80295768(f32 (*)[3], f32);
extern "C" void fn_8029484C(TiltContext*, RPGolCameraBase*);

RPGolCameraTilt::RPGolCameraTilt() {
    mType = 8;
}

static inline void Offset(f32* pos, const f32* axis, f32 distance) {
    pos[0] += axis[0] * distance;
    pos[1] += axis[1] * distance;
    pos[2] += axis[2] * distance;
}

void RPGolCameraTilt::Init() {
    lbl_804BF870->settings->angle = -40.0f;
    fn_80295768(mpRotation, -0.4886922f);

    f32 target[3];
    target[0] = 0.0f;
    target[1] = 30.0f;
    target[2] = 0.0f;
    f32 (*r)[3];
    f32* pos = mpPosition;
    r = mpRotation;
    pos[0] = target[0];
    pos[1] = target[1];
    pos[2] = target[2];
    Offset(pos, r[2], 120.0f);
    mFov = 20.0f;
    fn_8029484C(lbl_804BF870, this);
    Apply();
}

void RPGolCameraTilt::Update() {}
