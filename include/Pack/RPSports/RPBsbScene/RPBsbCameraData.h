#ifndef RP_BSB_CAMERA_DATA_H
#define RP_BSB_CAMERA_DATA_H
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpScreen.h>

class RPBsbCameraData {
    friend class RPBsbCamera;
public:
    RPBsbCameraData();
    RPBsbCameraData(int id, const nw4r::math::VEC3& position,
                    const nw4r::math::VEC3& target, f32 fovy);
    virtual ~RPBsbCameraData();
    void Apply(f32 scale);

private:
    int mId;
    nw4r::math::VEC3 mPosition;
    nw4r::math::VEC3 mUp;
    nw4r::math::VEC3 mTarget;
    f32 mFovy;
    RPGrpCamera* mpCamera;
    RPGrpScreen* mpScreen;
};

#endif
