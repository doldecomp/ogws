#include <Pack/RPSports/RPGolScene/RPGolCameraBase.h>

RPGolCameraStatic::RPGolCameraStatic() {
    mType = 7;
    f32 (*r)[3] = mpRotation;
    r[0][0] = 1.0f;
    r[0][1] = 0.0f;
    r[0][2] = 0.0f;
    r[1][0] = 0.0f;
    r[1][1] = 1.0f;
    r[1][2] = 0.0f;
    r[2][0] = 0.0f;
    r[2][1] = 0.0f;
    r[2][2] = 1.0f;
    f32* pos = mpPosition;
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 100.0f;
    Apply();
}

void RPGolCameraStatic::Update() {}
