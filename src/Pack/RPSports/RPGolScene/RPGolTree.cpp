#include <Pack/RPSports/RPGolScene/RPGolTree.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraBase.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolCollisionCone.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolMath.h>
#include <Pack/RPSports/RPGolScene/RPGolModel.h>
#include <Pack/RPSports/RPGolScene/RPGolString.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>

using namespace nw4r::math;
using namespace nw4r::g3d;

extern const u8 lbl_804C3F75;
extern VEC3 lbl_804A89CC;
extern "C" void fn_802902CC(RPGolModel*);
extern "C" void fn_80290304(RPGolModel*);
extern "C" void fn_80290580(RPGolModel*);
extern "C" void fn_80290588(RPGolModel*, RPGrpHandle, int, const char*, int);
extern "C" void fn_80291720(int, RPGrpModel*, int);
extern "C" f32 fn_80295D74(const VEC3&, const VEC3&, const VEC3&);
extern "C" const char* fn_8029D978();
extern "C" int fn_802B66C4(const VEC3&, f32, const VEC3&, f32, f32, VEC3*, f32*);
extern "C" int fn_802B687C(const VEC3&, f32, const VEC3&, f32, VEC3*, f32*);

#pragma auto_inline off

RPGolTree::RPGolTree()
    : mpModel(NULL), mpLod(NULL), mpCurrent(NULL), mpShadow(NULL),
      mpCurrentShadow(NULL) {}

extern "C" VEC3 fn_80296E30(const VEC3& lhs, const VEC3& rhs) {
    return lhs - rhs;
}

void RPGolTree::SelectModel(const RPGolCameraBase* camera) {
    bool near = camera->WithinRange(mPosition, 1300.0f);
    if (camera->mType == 3) {
        const VEC3& forward = *reinterpret_cast<const VEC3*>(camera->mpRotation[2]);
        VEC3 eye = *reinterpret_cast<const VEC3*>(camera->mpPosition);
        f32 distance = 100.0f;
        f32 dx = forward.x;
        eye.x += dx * distance;
        eye.y += forward.y * distance;
        eye.z += forward.z * distance;
        VEC3 delta = fn_80296E30(eye, mPosition);
        f32 angle = fn_80295D74(delta, forward, lbl_804A89CC);
        angle = angle > 0.0f ? angle : -angle;
        const f32 radians = 0.017453292f;
        f32 fov = camera->mFov;
        if (angle < radians * fov) {
            mpCurrent = mpModel;
            mpCurrentShadow = mpShadow;
        } else {
            mpCurrent = NULL;
            mpCurrentShadow = NULL;
        }
    } else if (camera->mType == 9) {
        if (strcmp(fn_8029D978(), "fc16") == 0 && mType == 1 &&
            mPosition.z > 1800.0f) {
            mpCurrent = mpLod;
            mpCurrentShadow = NULL;
        } else {
            mpCurrent = mpModel;
            mpCurrentShadow = mpShadow;
        }
    } else if (near) {
        mpCurrent = mpModel;
        mpCurrentShadow = mpShadow;
    } else {
        mpCurrent = mpLod;
        mpCurrentShadow = NULL;
    }
}


static inline ResFile GetTreeFile(RPGrpHandle handle) {
    return RPGrpModelResManager::GetCurrent()
        ->GetData<RPGrpModelResManager::Type_ResFile>(handle);
}

void RPGolTree::Init(RPGolTreePlacement* placement, void* data, int type) {
    const char* path = RPGolString::GetInstance()->FormatSlot(0, "G3D/glf_tree%d.brres", type);
    const char* name = RPGolString::GetInstance()->FormatSlot(1, "glf_tree%d", type);
    RPGolModel* tree = new RPGolModel;
    RPGrpHandle handle = RPGolResourceManager::createModel(
        path, RPGolResourceManager::EArchive_GameCommon);
    fn_80290778(tree, placement, data, handle, name, 0, 0, 1, 0x204, 0);
    tree->mpModel->SetPriorityOpa(lbl_804C3F75);
    if (GetTreeFile(handle).GetResAnmChr(name).IsValid()) {
        fn_80290588(tree, handle, 0, name, 1);
    }
    if (GetTreeFile(handle).GetResAnmTexSrt(name).IsValid()) {
        fn_80290588(tree, handle, 3, name, 1);
    }
    mpModel = tree;

    name = RPGolString::GetInstance()->FormatSlot(1, "glf_tree%d_LOD", type);
    RPGolModel* lod = new RPGolModel;
    handle = RPGolResourceManager::createModel(path, RPGolResourceManager::EArchive_GameCommon);
    fn_80290778(lod, placement, data, handle, name, 0, 0, 1, 0, 0);
    lod->mpModel->SetPriorityOpa(lbl_804C3F75);
    mpLod = lod;
    mType = type;

    handle = RPGolResourceManager::createModel(path, RPGolResourceManager::EArchive_GameCommon);
    name = RPGolString::GetInstance()->FormatSlot(1, "glf_tree%d_sh", type);
    ResMdl model = GetTreeFile(handle).GetResMdl(name);
    ResTev tev = model.GetResMat(0).GetResTev();
    if (type == 1) {
        tev.GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXA, GX_CC_ONE, GX_CC_ZERO);
    } else {
        tev.GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXA, GX_CC_A0, GX_CC_ZERO);
    }
    tev.DCStore(false);
    name = RPGolString::GetInstance()->FormatSlot(1, "glf_tree%d_sh", type);
    RPGolModel* shadow = new RPGolModel;
    handle = RPGolResourceManager::createModel(path, RPGolResourceManager::EArchive_GameCommon);
    fn_80290778(shadow, placement, data, handle, name, 0, 0, 1, 0, 0);
    shadow->mpModel->SetPriorityOpa(lbl_804C3F75);
    mpShadow = shadow;
    shadow->mpModel->CreateBoundingInfo(RPGrpModel::BoundOption_Sphere);

    VEC3 position = placement->position;
    mPosition.x = position.x;
    mPosition.y = position.y;
    mPosition.z = position.z;
    VEC3 scale = placement->scale;
    mScale.x = scale.x;
    mScale.y = scale.y;
    mScale.z = scale.z;
    if (mType == 1) {
        mTrunkRadius = 6.0f;
        mTrunkHeight = 60.0f;
        mCrownOffset = 100.0f;
        mCrownRadius = 48.0f;
        mCrownHeight = 48.0f;
    } else {
        mTrunkRadius = 4.4f;
        mTrunkHeight = 70.0f;
        mCrownOffset = 40.0f;
        mCrownRadius = 30.0f;
        mCrownHeight = 130.0f;
    }
}

#pragma push
#pragma dont_inline on
extern "C" f32 fn_8029683C(f32 value, f32 low, f32 high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

#pragma pop

static inline f32 Fade(f32 value, f32 begin, f32 end, f32 low, f32 high) {
    end -= begin;
    if (end == 0.0f) {
        return low;
    }
    return low + (high - low) * (value - begin) / end;
}

void RPGolTree::Update(const RPGolCameraBase* camera) {
    if (mpCurrent == NULL) {
        return;
    }
    fn_80290580(mpModel);
    fn_80290580(mpLod);
    fn_80290580(mpShadow);
    mDistanceSq = camera->ScaledDistanceSq(mPosition);
    if (mDistanceSq < 0.0f) {
        return;
    }
    mFadeDistanceSq = camera->ScaledDistanceSq(mPosition);
    mpModel->mpModel->SetDrawGroup(2);
    if (mNearby) {
        if (lbl_804BF870->treeOpacity > 180) {
            lbl_804BF870->treeOpacity = 180;
        }
        mpModel->mpModel->SetDrawGroup(1);
    }
    if (mFadeDistanceSq < 4900.0f) {
        const f32 distance = FSqrt(mFadeDistanceSq);
        f32 opacity = Fade(distance, 30.0f, 70.0f, 64.0f, 255.0f);
        f32 clamped = fn_8029683C(opacity, 64.0f, 255.0f);
        if (static_cast<int>(clamped) < lbl_804BF870->treeOpacity) {
            lbl_804BF870->treeOpacity = static_cast<int>(clamped);
        }
        mpModel->mpModel->SetDrawGroup(1);
    }
}

void RPGolTree::Draw() {
    if (mpCurrent == NULL) {
        return;
    }
    if (mDistanceSq < 0.0f) {
        return;
    }
    if (lbl_804BF8C4->mUnkB4 != 3 && mpCurrentShadow != NULL) {
        fn_80291720(1, mpCurrentShadow->mpModel, 1);
        mpCurrentShadow->mpModel->Calc();
    }
    if (mpCurrent == mpLod) {
        fn_80290304(mpCurrent);
    }
    fn_802902CC(mpCurrent);
}

int RPGolTree::CheckCollision(const VEC3& point, f32 radius, VEC3* normal,
                              f32* depth) const {
    VEC2 delta;
    RPGolMath::Difference(delta, mPosition, point);
    f32 limit = mCrownRadius * mScale.x + radius;
    if (delta.x * delta.x + delta.y * delta.y > limit * limit) {
        return 0;
    }
    if (mType == 1) {
        return CheckRoundTree(point, radius, normal, depth);
    }
    return CheckConeTree(point, radius, normal, depth);
}


int RPGolTree::CheckRoundTree(const VEC3& point, f32 radius, VEC3* normal,
                              f32* depth) const {
    f32 trunkRadius = mTrunkRadius * mScale.x;
    f32 height = mTrunkHeight * mScale.y;
    if (fn_802B66C4(point, radius, mPosition, 3.0f + trunkRadius, height, NULL, NULL)) {
        return fn_802B66C4(point, radius, mPosition, trunkRadius, height, normal, depth) != 0;
    }
    VEC3 center = mPosition;
    center.y += mCrownOffset * mScale.y;
    if (!fn_802B687C(point, radius, center, mCrownRadius * mScale.x, normal, depth)) {
        return 0;
    }
    return 2;
}

int RPGolTree::CheckConeTree(const VEC3& point, f32 radius, VEC3* normal,
                             f32* depth) const {
    f32 trunkRadius = mTrunkRadius * mScale.x;
    f32 height = mTrunkHeight * mScale.y;
    if (fn_802B66C4(point, radius, mPosition, 3.0f + trunkRadius, height, NULL, NULL)) {
        return fn_802B66C4(point, radius, mPosition, trunkRadius, height, normal, depth) != 0;
    }
    VEC3 center = mPosition;
    center.y += mCrownOffset * mScale.y;
    if (!RPGolCollisionCone::Contains(point, center, mCrownRadius * mScale.x,
                                     mCrownHeight * mScale.y)) {
        return 0;
    }
    return 3;
}

void RPGolTree::UpdateProximity() {
    mNearby = PSVECSquareDistance(mPosition, &lbl_804BF8D0->settings->position) < 1600.0f;
}

f32* RPGolTree::GetPosition() const {
    return mpModel->mpPosition;
}
