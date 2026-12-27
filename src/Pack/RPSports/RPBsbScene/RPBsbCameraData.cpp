#include <Pack/RPSports/RPBsbScene/RPBsbCameraData.h>

RPBsbCameraData::RPBsbCameraData() : mpCamera(NULL), mpScreen(NULL) {
    mPosition.x = mPosition.y = mPosition.z = 0.0f;
    mTarget.x = 1.0f;
    mTarget.y = 0.0f;
    mTarget.z = 1.0f;
    mUp.x = 0.0f;
    mUp.y = 1.0f;
    mUp.z = 0.0f;
    mFovy = 1.0f;
}

RPBsbCameraData::RPBsbCameraData(int id, const nw4r::math::VEC3& position,
                                 const nw4r::math::VEC3& target, f32 fovy)
    : mId(id) {
    mPosition = position;
    mTarget = target;
    mFovy = fovy;
    mUp.x = 0.0f;
    mUp.y = 1.0f;
    mUp.z = 0.0f;
}

RPBsbCameraData::~RPBsbCameraData() {}

void RPBsbCameraData::Apply(f32 scale) {
    mpCamera->SetPosition(mPosition);
    mpCamera->SetTarget(mTarget);
    mpCamera->SetUp(mUp);
    mpScreen->SetFovy(mFovy * scale);
}
