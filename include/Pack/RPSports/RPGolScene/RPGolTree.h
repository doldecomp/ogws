#ifndef RP_GOL_TREE_H
#define RP_GOL_TREE_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <nw4r/math.h>

class RPGolCameraBase;
struct RPGolModel;

struct RPGolTreePlacement {
    u8 pad[8];
    nw4r::math::VEC3 position;
    nw4r::math::VEC3 scale;
};

class RPGolTree : public RP_DEBUG_STUB_1 {
public:
    RPGolTree();
    virtual ~RPGolTree() {}
    void SelectModel(const RPGolCameraBase* camera);
    void Init(RPGolTreePlacement* placement, void* data, int type);
    void Update(const RPGolCameraBase* camera);
    void Draw();
    int CheckCollision(const nw4r::math::VEC3& point, f32 radius,
                       nw4r::math::VEC3* normal, f32* depth) const;
    void UpdateProximity();
    f32* GetPosition() const;

private:
    int CheckRoundTree(const nw4r::math::VEC3& point, f32 radius,
                       nw4r::math::VEC3* normal, f32* depth) const;
    int CheckConeTree(const nw4r::math::VEC3& point, f32 radius,
                      nw4r::math::VEC3* normal, f32* depth) const;

    f32 mTrunkRadius;
    f32 mTrunkHeight;
    f32 mCrownOffset;
    f32 mCrownRadius;
    f32 mCrownHeight;
    int mType;
    RPGolModel* mpModel;
    RPGolModel* mpLod;
    RPGolModel* mpCurrent;
    RPGolModel* mpShadow;
    RPGolModel* mpCurrentShadow;
    nw4r::math::VEC3 mPosition;
    nw4r::math::VEC3 mScale;
    bool mNearby;
    f32 mDistanceSq;
    f32 mFadeDistanceSq;
};

#endif
