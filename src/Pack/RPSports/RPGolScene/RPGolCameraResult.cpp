#include <Pack/RPSports/RPGolScene/RPGolCameraResult.h>

#include <Pack/RPGraphics/RPGrpCamera.h>

#include <cstring>

using namespace nw4r::math;

struct RPGolCameraTarget {
    u8 unk_0x0[0x4C];
    const VEC3* pPosition;
};

struct GolfDemoContext;
extern GolfDemoContext* lbl_804BF868;
extern "C" const char* fn_8029D978();
extern "C" void fn_80290D50(GolfDemoContext*);
extern "C" void fn_80290B4C(GolfDemoContext*, const VEC3&);
extern "C" void fn_80292678(GolfDemoContext*, RPGolCameraBase*);
extern "C" f32 fn_8029BD90(RPGolCameraBase*, const VEC3*);

RPGolCameraResult::RPGolCameraResult() {
    mType = 3;
    mpCamera->SetCameraType(RPGrpCamera::ECameraType_Orbit);
}

void RPGolCameraResult::VF_0x14() {
    RPGrpCamera* camera = mpCamera;
    const char* course = fn_8029D978();
    fn_80290D50(lbl_804BF868);
    if (std::strcmp(course, "fc8") == 0) {
        camera->SetOrbit(655.0f, -27.0f, -2260.0f, -9.0f, 131.0f, 0.0f, -1.0f);
        fn_80290B4C(lbl_804BF868, VEC3(1245.0f, -700.0f, 93.0f));
    } else if (std::strcmp(course, "fc16") == 0) {
        camera->SetOrbit(-450.0f, 280.0f, -2460.0f, -9.0f, -165.0f, 0.0f, -1.0f);
        fn_80290B4C(lbl_804BF868, VEC3(517.0f, -1670.0f, 3000.0f));
    } else if (std::strcmp(course, "fc13") == 0) {
        camera->SetOrbit(-21.0f, -36.0f, -1980.0f, 18.5f, -167.0f, 0.0f, -1.0f);
        fn_80290B4C(lbl_804BF868, VEC3(1915.0f, 3070.0f, 9450.0f));
    }
}

static inline void SetVector(f32* dst, f32 x, f32 y, f32 z) {
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

void RPGolCameraResult::Update() {
    const MTX34& world = mpCamera->GetWorldMatrix();
    SetVector(mRotation[0], world._00, world._10, world._20);
    SetVector(mRotation[1], world._01, world._11, world._21);
    SetVector(mRotation[2], world._02, world._12, world._22);
    SetVector(mPosition, world._03, world._13, world._23);
    fn_80292678(lbl_804BF868, this);
}

void RPGolCameraResult::VF_0x18() {
    VF_0x14();
}

f32 RPGolCameraResult::VF_0xC(const RPGolCameraTarget& target) {
    return fn_8029BD90(this, target.pPosition);
}
