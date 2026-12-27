#include <Pack/RPSports/RPGolScene/RPGolModel.h>
#include <Pack/RPSports/RPGolScene/RPGolMath.h>
#include <Pack/RPSports/RPGolScene/RPGolUtlMtx.h>

using namespace nw4r::math;
using nw4r::g3d::ScnObj;

extern const u8 lbl_804C3F77;
extern const u8 lbl_804C3F7B;
static MTX34 sBillboard;

struct RPGolUtlVec : public VEC3 {
    ~RPGolUtlVec() {}
};

struct RPGolBillboard {
    RPGolUtlMtx rotation;
    RPGolUtlVec position;
};

struct RPGolModelPlacement {
    u8 pad[8];
    VEC3 position;
    VEC3 scale;
    VEC3 z, y, x;
};

static inline u8 DrawGroup(int group) {
    switch (group) {
    case 0: return 2;
    case 1: return 0;
    case 2: return 1;
    default: return 0;
    }
}


RPGolModel::RPGolModel() : mpRotation(mRotation), mpPosition(mPosition) {
    mpModel = NULL;
    mpPlacement = NULL;
    mRotation[0][0] = 1.0f;
    mRotation[0][1] = 0.0f;
    mRotation[0][2] = 0.0f;
    mRotation[1][0] = 0.0f;
    mRotation[1][1] = 1.0f;
    mRotation[1][2] = 0.0f;
    mRotation[2][0] = 0.0f;
    mRotation[2][1] = 0.0f;
    mRotation[2][2] = 1.0f;
    mPosition[0] = 0.0f;
    mPosition[1] = 0.0f;
    mPosition[2] = 0.0f;
    mScale[0] = mScale[1] = mScale[2] = 1.0f;
}

void RPGolModel::Create(RPGrpHandle handle, const char* name, int group, int scene,
                        int view, u32 bounds, u32 options, int) {
    mpModel = RPGrpModel::Construct(handle, name, view, options, bounds);
    mpModel->SetDrawGroup(DrawGroup(group));
    mpModel->SetDrawScene(scene);
    mpModel->SetPriorityOpa(lbl_804C3F77);
    mpModel->SetPriorityXlu(lbl_804C3F7B);
    ApplyTransform();
}

void RPGolModel::CreatePlaced(const void* placement, void* data, RPGrpHandle handle,
                              const char* name, int group, int scene, int view,
                              u32 bounds, u32 options) {
    LoadPlacement(placement, data);
    mpModel = RPGrpModel::Construct(handle, name, view, options, bounds);
    mpModel->SetDrawGroup(DrawGroup(group));
    mpModel->SetDrawScene(scene);
    mpModel->SetPriorityOpa(lbl_804C3F77);
    mpModel->SetPriorityXlu(lbl_804C3F7B);
    ApplyTransform();
}

#pragma auto_inline off
void RPGolModel::LoadPlacement(const void* placement, void*) {
    mpPlacement = placement;
    const RPGolModelPlacement* p = static_cast<const RPGolModelPlacement*>(placement);
    *reinterpret_cast<VEC3*>(mpPosition) = VEC3(p->position);
    VEC3* axes = reinterpret_cast<VEC3*>(mpRotation);
    axes[0] = VEC3(p->x);
    axes[1] = VEC3(p->y);
    axes[2] = VEC3(p->z);
    *reinterpret_cast<VEC3*>(mScale) = VEC3(p->scale);
}

#pragma auto_inline reset
void RPGolModel::SetPlacement(const void* placement, void* data) {
    LoadPlacement(placement, data);
}

void RPGolModel::SetModel(RPGrpModel* model) {
    mpModel = model;
}

void RPGolModel::StartAnimation(RPGrpHandle handle, RPGrpModelAnm::Anm anm, const char* name, int play) {
    RPGrpModelAnm* animation = mpModel->GetModelAnm();
    animation->CreateBuffer(anm, 1);
    animation->RegistFromResFile(anm, 0, handle, name);
    animation->Start(anm, 0);
    if (!play) {
        animation->SetUpdateRate(anm, 0, 0.0f);
    }
}

void RPGolModel::UpdateFrame() {
    mpModel->UpdateFrame();
}

void RPGolModel::ApplyTransform() {
    MTX34 mtx(mRotation[0][0], mRotation[1][0], mRotation[2][0], mPosition[0],
              mRotation[0][1], mRotation[1][1], mRotation[2][1], mPosition[1],
              mRotation[0][2], mRotation[1][2], mRotation[2][2], mPosition[2]);
    ScnObj* obj = mpModel->GetScnObj();
    if (obj) {
        obj->SetMtx(ScnObj::MTX_LOCAL, &mtx);
    }
    mpModel->SetBaseScale(*reinterpret_cast<const VEC3*>(mScale));
}

void RPGolModel::SetBillboardRotation(const f32 rotation[][3]) {
    VEC2 axis;
    fn_802A39E0(&axis.x, rotation[2]);
    RPGolMath::Normalize(axis);
    RPGolBillboard billboard;
    RPGolUtlMtx& heading = billboard.rotation;
    heading.SetHeading(axis);
    billboard.position.z = billboard.position.y = billboard.position.x = 0.0f;
    sBillboard._00 = heading.x.x;
    sBillboard._01 = heading.y.x;
    sBillboard._02 = heading.z.x;
    sBillboard._03 = billboard.position.x;
    sBillboard._10 = heading.x.y;
    sBillboard._11 = heading.y.y;
    sBillboard._12 = heading.z.y;
    sBillboard._13 = billboard.position.y;
    sBillboard._20 = heading.x.z;
    sBillboard._21 = heading.y.z;
    sBillboard._22 = heading.z.z;
    sBillboard._23 = billboard.position.z;
}

void RPGolModel::ApplyBillboard() {
    sBillboard._03 = mpPosition[0];
    sBillboard._13 = mpPosition[1];
    sBillboard._23 = mpPosition[2];
    ScnObj* obj = mpModel->GetScnObj();
    if (obj) {
        obj->SetMtx(ScnObj::MTX_LOCAL, &sBillboard);
    }
    mpModel->SetBaseScale(*reinterpret_cast<const VEC3*>(mScale));
}

void RPGolModel::CalcAndEntry() {
    mpModel->Calc();
    mpModel->Entry();
}

void RPGolModel::SetTevKColor(int index, const GXColor& color) {
    int count = mpModel->GetMaterialNum();
    for (int i = 0; i < count; ++i) {
        RPGrpModelMaterial* mat = mpModel->GetMaterialByIndex(i);
        mat->GetMatTevColor()->kColors[index] = color;
        mat->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_ResMatTev);
    }
}

void RPGolModel::SetTevColor(int index, const GXColorS10& color) {
    int count = mpModel->GetMaterialNum();
    for (int i = 0; i < count; ++i) {
        RPGrpModelMaterial* mat = mpModel->GetMaterialByIndex(i);
        mat->GetMatTevColor()->colors[index] = color;
        mat->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_ResMatTev);
    }
}

void RPGolModel::SetTevColor(const char* name, int index, const GXColorS10& color) {
    RPGrpModelMaterial* mat = mpModel->GetMaterial(name);
    mat->GetMatTevColor()->colors[index] = color;
    mat->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_ResMatTev);
}

void RPGolModel::CopyTransform(const RPGolModel& other) {
    const VEC3& x = *reinterpret_cast<const VEC3*>(other.mRotation[0]);
    const VEC3& y = *reinterpret_cast<const VEC3*>(other.mRotation[1]);
    const VEC3& z = *reinterpret_cast<const VEC3*>(other.mRotation[2]);
    const VEC3& position = *reinterpret_cast<const VEC3*>(other.mPosition);
    const VEC3& scale = *reinterpret_cast<const VEC3*>(other.mScale);
    *reinterpret_cast<VEC3*>(mRotation[0]) = x;
    *reinterpret_cast<VEC3*>(mRotation[1]) = y;
    *reinterpret_cast<VEC3*>(mRotation[2]) = z;
    *reinterpret_cast<VEC3*>(mPosition) = position;
    *reinterpret_cast<VEC3*>(mScale) = scale;
}

void RPGolModel::ReplaceTexture(const char* name, const EGG::ResTIMG* image) {
    RPGrpTexture texture(image);
    mpModel->ReplaceTexture(name, texture, true);
}

void RPGolModel::SetZUpdate(bool enable) {
    int count = mpModel->GetMaterialNum();
    for (int i = 0; i < count; ++i) {
        mpModel->GetMaterialByIndex(i)->SetZUpdate(enable);
    }
}

void RPGolModel::SetReverseCulling(int reverse) {
    mpModel->SetReverseCulling(reverse != 0);
}
