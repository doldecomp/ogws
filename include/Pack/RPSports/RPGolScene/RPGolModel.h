#ifndef RP_GOL_MODEL_H
#define RP_GOL_MODEL_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>

class RPGrpModel;

struct RPGolModelBase : public RP_DEBUG_STUB_1 {};

struct RPGolModel : public RPGolModelBase {
    RPGolModel();
    virtual ~RPGolModel() {}
    void SetReverseCulling(int reverse);
    void SetZUpdate(bool enable);
    void ReplaceTexture(const char* name, const EGG::ResTIMG* image);
    void CopyTransform(const RPGolModel& other);
    void SetTevColor(const char* name, int index, const GXColorS10& color);
    void SetTevColor(int index, const GXColorS10& color);
    void SetTevKColor(int index, const GXColor& color);
    void CalcAndEntry();
    void ApplyBillboard();
    static void SetBillboardRotation(const f32 rotation[][3]);
    void ApplyTransform();
    void UpdateFrame();
    void StartAnimation(RPGrpHandle handle, RPGrpModelAnm::Anm anm, const char* name, int play);
    void SetModel(RPGrpModel* model);
    void SetPlacement(const void* placement, void* data);
    void LoadPlacement(const void* placement, void* data);
    void CreatePlaced(const void* placement, void* data, RPGrpHandle handle,
                      const char* name, int group, int scene, int view, u32 bounds, u32 options);
    void Create(RPGrpHandle handle, const char* name, int group, int scene,
                int view, u32 bounds, u32 options, int);


    const Vec* GetPosition() const { return reinterpret_cast<const Vec*>(mpPosition); }

    RPGrpModel* mpModel;
    const void* mpPlacement;
    f32 mRotation[3][3];
    f32 mPosition[3];
    f32 mScale[3];
    f32 (*mpRotation)[3];
    f32* mpPosition;
};

#endif
