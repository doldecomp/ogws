#include <Pack/RPGraphics.h>

#include <nw4r/g3d.h>

RPGrpProjectionObject::RPGrpProjectionObject(u8 viewNo) : mViewNo(viewNo) {
    mCamera.Identity();
    mCamera.SetCameraType(RPGrpCamera::ECameraType_Anm);
}

void RPGrpProjectionObject::Calc(nw4r::g3d::Camera cam) {
    mCamera.CalcMatrix();
    mCamera.SaveCameraMatrix();

    cam.SetCameraMtxDirectly(mCamera.GetSavedCameraMatrix());
    mScreen.CopyToG3D(cam);
}

static inline void LoadScene(RPGrpCamera& camera, RPGrpScreen& screen,
                             const nw4r::g3d::ResAnmScn& scn, const u8& viewNo, f32 frame) {
    camera.LoadScnCameraMatrix(scn, viewNo, frame);
    screen.LoadScnCamera(scn, viewNo, frame);
}

void RPGrpProjectionObject::LoadScnCamera(RPGrpHandle handle, const char* pName,
                                          f32 frame) {
    const nw4r::g3d::ResFile file =
        RPGrpModelResManager::GetCurrent()
            ->GetData<RPGrpModelResManager::Type_ResFile>(handle);
    const nw4r::g3d::ResAnmScn scn = file.GetResAnmScn(pName);

    LoadScene(mCamera, mScreen, scn, mViewNo, frame);
}
