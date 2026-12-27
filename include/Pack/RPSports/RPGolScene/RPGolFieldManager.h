#ifndef RP_GOL_FIELD_MANAGER_H
#define RP_GOL_FIELD_MANAGER_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <nw4r/math.h>

class RPGolPin;
class RPGolWind;
class RPGolTree;
class RPGolCameraBase;
struct RPGolTarget;
struct RPGolTargetPin;
struct RPGolFieldPoint;
struct RPGolFieldPlacement;
class RPGrpShadowTexture;
class RPGrpModel;
struct RPGolFieldLight;

class RPGolTreeWater;
class RPGolCup;
struct RPGolModel;
class RPGolFieldManagerBase : public RP_DEBUG_STUB_1 {};
class RPGolFieldManager : public RPGolFieldManagerBase {
public:
    RPGolFieldManager();
    virtual ~RPGolFieldManager();
    static void CreateInstance();
    static void DestroyInstance();
    void LoadResource();
    void StartHole(int player);
    bool HideInset() DECOMP_DONT_INLINE;
    bool HideWind() const;
    void Draw();
    void CountObjects() DECOMP_DONT_INLINE;
    void RefreshProjection();
    bool CheckTargets(const nw4r::math::VEC3&, f32, nw4r::math::VEC3*, f32*, int*, int*, nw4r::math::VEC3*) const;
    void UpdateTarget(int index, const nw4r::math::VEC3* point, f32* pos);
    void ResetPins();
    void ResetShadows();
    void SelectTreeModels(const RPGolCameraBase* camera);
    const Vec* GetPoint() const;
    const Vec* GetPlacement() const;
    bool HasPlacement() const;
    const Vec* GetCup() const;
    void DrawPole();
    void EnableVolumes();
    void DisableVolumes();
    void SetLightPosition();
    static void AddShadow(int index, RPGrpModel* model, int useMaterial);
    static void SetShadowAlpha(int index, f32 scale);
    void HideIndicator();
    void GetWindVelocity(nw4r::math::VEC3& out, f32 height) const;
    void UpdateIndicator();
    void PrepareInset();
    int CheckTrees(const nw4r::math::VEC3& point, f32 radius, nw4r::math::VEC3* normal, f32* depth) const;
    int CheckPole(const nw4r::math::VEC3& point, f32 radius, nw4r::math::VEC3* normal, f32* depth) const;
    bool CheckFlag(const nw4r::math::VEC3& point, nw4r::math::VEC3* normal, f32* depth) const;
    const Vec* GetNearestTarget(const Vec* position) const;
    int CountTrees(const Vec* position, f32 radius) const;
    int GetWindStrength() const;
    void SetWind(int direction, int speed);
    static const Vec* GetDefaultPoint();
    void RequestUpdate();
    void PlaceTargetPin(int pin, const Vec* position, int index);
    void ResetTargetPin(int index);
    void PlayWindSound();
    void SetPinWind(int strength, f32 angle);
    void UpdateLight();
    void OffsetLight(const nw4r::math::VEC3& offset);
    void AddPinImpact(f32 amount);

    RPGrpShadowTexture* mpShadows[3];
    int mShadowMode;
    u8 pad14[4];
    void* mpPlacement;
    int mTreeCount;
    RPGolTree* mpTrees;
    int mWaterCount;
    RPGolTreeWater* mpWaterTrees;
    RPGolModel* mpBackdrop;
    int mTargetCount;
    RPGolTarget* mpTargets;
    RPGolModel* mpEnvironment;
    int mPinCount;
    RPGolPin* mpPins;
    RPGolPin* mpPin;
    int mPointCount;
    RPGolFieldPoint* mpPoints;
    RPGolFieldPoint* mpPoint;
    RPGolCup* mpCup;
    RPGolFieldLight* mpLight;
    nw4r::math::VEC3 mLightPosition;
    RPGolWind* mpWind;
    bool unk6C;
    RPGolModel* mpCourse;
    RPGolModel* mpMap;
    RPGolModel* mpMapOverlay;
    bool mIndicator;
    f32 mIndicatorBlend;
    RPGolTargetPin* mpTargetPins;
    bool unk88;
    bool mHideMap;
    u8 pad8A[0x1A];
    bool mUpdate;
};

extern RPGolFieldManager* lbl_804BF868;
#endif
