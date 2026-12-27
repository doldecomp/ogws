#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraDemo.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>


RPGolCameraDemo::RPGolCameraDemo() {
    mType = 9;
    mFrameCount = 0;
}

void RPGolCameraDemo::VF_0x14() {
    mFrame = 0;
    Update();
    lbl_804BF870->ResetTreeOpacity();
    lbl_804BF868->SelectTreeModels(this);
    lbl_804BF868->DisableVolumes();
}

void RPGolCameraDemo::SetAnimation(u16 handle, const char* name, int frameCount) {
    mFrameCount = frameCount;
    const nw4r::g3d::ResFile file =
        RPGrpModelResManager::GetCurrent()
            ->GetData<RPGrpModelResManager::Type_ResFile>(handle);
    mAnimation = file.GetResAnmScn(name);
}

void RPGolCameraDemo::VF_0x18(const RPGolCameraBase&) {
    VF_0x14();
}

static inline void SetVector(f32* dst, f32 x, f32 y, f32 z) {
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

void RPGolCameraDemo::Update() {
    if (mFrame < mFrameCount) {
        mpCamera->LoadScnCameraMatrix(mAnimation, 0, mFrame++);
        const nw4r::math::MTX34& world = mpCamera->GetWorldMatrix();
        SetVector(mRotation[0], world._00, world._10, world._20);
        SetVector(mRotation[1], world._01, world._11, world._21);
        SetVector(mRotation[2], world._02, world._12, world._22);
        SetVector(mPosition, world._03, world._13, world._23);
    }
}
