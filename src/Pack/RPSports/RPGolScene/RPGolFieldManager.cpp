#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>
#include <Pack/RPSports/RPGolScene/RPGolString.h>
#include <Pack/RPSports/RPGolScene/RPGolTreeWater.h>
#include <Pack/RPSports/RPGolScene/RPGolCup.h>
#include <Pack/RPSports/RPGolScene/RPGolKCol.h>
#include <egg/core/eggController.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathSV.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPSports/RPGolScene/RPGolTree.h>
#include <Pack/RPSports/RPGolScene/RPGolPin.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolLayoutManager.h>
#include <Pack/RPGraphics/RPGrpShadowTexture.h>

using nw4r::math::VEC3;

struct RPGolFieldPoint {
    u8 pad[0x48];
    RPGolFieldPlacement* placement;
    const Vec* position;
    int type;
};

struct RPGolFieldPlacement {
    int type;
    u8 pad[0x14];
    Vec position;
    u8 pad24[0x24];
    s16 index;
};

struct RPGolTarget {
    u8 pad[0x18];
    int type;
    u8 pad1C[4];
    Mtx transform;
};

struct RPGolTargetPin {
    u8 pad[0x70];
};

extern "C" {
void fn_80290DB0(RPGolFieldManager*);
void fn_801C1D04(void*);
void fn_802C6E28(RPGolTargetPin*);
void fn_802C6E84(RPGolTargetPin*, const Vec*, const Mtx);
const Vec* fn_802B6F24(RPGolTarget*);
}

RPGolFieldManager* lbl_804BF868;

void RPGolFieldManager::CreateInstance() {
    lbl_804BF868 = new RPGolFieldManager();
}

void RPGolFieldManager::DestroyInstance() {
    delete lbl_804BF868;
    lbl_804BF868 = NULL;
}

void RPGolFieldManager::ResetPins() {
    for (int i = 0; i < mPinCount; ++i)
        mpPins[i].Reset();
}

void RPGolFieldManager::ResetShadows() {
    if (RPGolConfig::IsAvailable()) {
        for (int i = 0; i < 3; ++i)
            mpShadows[i]->ResetList();
    }
}

void RPGolFieldManager::SelectTreeModels(const RPGolCameraBase* camera) {
    for (int i = 0; i < mTreeCount; ++i)
        mpTrees[i].SelectModel(camera);
}

const Vec* RPGolFieldManager::GetPoint() const {
    return mpPoint->position;
}

const Vec* RPGolFieldManager::GetPlacement() const {
    if (mpPoint->type == 0)
        return &mpPoint->placement->position;
    return NULL;
}

bool RPGolFieldManager::HasPlacement() const {
    return mpPoint->type == 0;
}

const Vec* RPGolFieldManager::GetCup() const {
    if (mTargetCount > 0)
        return fn_802B6F24(mpTargets);
    return mpPin->GetPosition();
}

static inline bool HidePole() {
    bool hidden = false;
    RPGolConfig* cfg = lbl_804BF8C4;
    if (cfg->mode == 5 || cfg->mode == 8)
        hidden = true;
    return hidden;
}

void RPGolFieldManager::DrawPole() {
    if (!HidePole())
        mpPin->DrawPole();
}

void RPGolFieldManager::HideIndicator() {
    mIndicator = false;
    lbl_804BF948->GetArg()->SetIndicator(false);
}

void RPGolFieldManager::GetWindVelocity(VEC3& out, f32 height) const {
    mpWind->GetVelocity(out, height);
}

void RPGolFieldManager::PrepareInset() {}

void RPGolFieldManager::UpdateIndicator() {
    if (!HideInset())
        return;
}

int RPGolFieldManager::CheckTrees(const VEC3& point, f32 radius, VEC3* normal, f32* depth) const {
    int result = 0;
    for (int i = 0; i < mTreeCount; ++i) {
        int hit = mpTrees[i].CheckCollision(point, radius, normal, depth);
        if (hit)
            result = hit;
        if (hit == 1)
            break;
    }
    return result;
}

int RPGolFieldManager::CheckPole(const VEC3& point, f32 radius, VEC3* normal, f32* depth) const {
    return mpPin->CheckPole(point, radius, normal, depth);
}

bool RPGolFieldManager::CheckFlag(const VEC3& point, VEC3* normal, f32* depth) const {
    return mpPin->CheckFlag(point, normal, depth);
}

const Vec* RPGolFieldManager::GetNearestTarget(const Vec* position) const {
    f32 best = 3.402823466e+38f;
    int index = 0;
    for (int i = 0; i < mTargetCount; ++i) {
        f32 dist = PSVECSquareDistance(position, fn_802B6F24(&mpTargets[i]));
        bool closer;
        if (dist < best) {
            best = dist;
            closer = true;
        } else {
            closer = false;
        }
        if (closer)
            index = i;
    }
    return fn_802B6F24(&mpTargets[index]);
}

int RPGolFieldManager::CountTrees(const Vec* position, f32 radius) const {
    f32 limit = radius * radius;
    int count = 0;
    for (int i = 0; i < mTreeCount; ++i) {
        const Vec* tree = reinterpret_cast<const Vec*>(mpTrees[i].GetPosition());
        bool nearby = PSVECSquareDistance(tree, position) < limit;
        if (nearby)
            ++count;
    }
    return count;
}

int RPGolFieldManager::GetWindStrength() const {
    return mpWind->GetStrength();
}

void RPGolFieldManager::SetWind(int direction, int speed) {
    mpWind->SetWind(direction, speed);
}

const Vec* RPGolFieldManager::GetDefaultPoint() {
    return lbl_804BF868->mpPoints[lbl_804BF8C4->mDefaultPoint].position;
}

void RPGolFieldManager::RequestUpdate() {
    mUpdate = true;
}

void RPGolFieldManager::PlaceTargetPin(int pin, const Vec* position, int index) {
    RPGolTarget* target = &mpTargets[index];
    if (target->type == 2) {
        f32 (*transform)[4] = target->transform;
        Mtx inverse;
        Vec local;
        PSMTXInverse(transform, inverse);
        PSMTXMultVec(inverse, position, &local);
        fn_802C6E84(&mpTargetPins[pin], &local, transform);
    } else {
        fn_802C6E84(&mpTargetPins[pin], position, NULL);
    }
}

void RPGolFieldManager::ResetTargetPin(int index) {
    fn_802C6E28(&mpTargetPins[index]);
}

void RPGolFieldManager::PlayWindSound() {
    mpWind->PlayDisplaySound();
}

void RPGolFieldManager::SetPinWind(int strength, f32 angle) {
    for (int i = 0; i < mPinCount; ++i)
        mpPins[i].SetWind(strength, angle);
}

void RPGolFieldManager::UpdateLight() {
    fn_801C1D04(mpLight);
}

void RPGolFieldManager::OffsetLight(const VEC3& offset) {
    fn_80290DB0(this);
    mLightPosition += offset;
}

void RPGolFieldManager::AddPinImpact(f32 amount) {
    mpPin->AddImpact(amount);
}

void RPGolFieldManager::EnableVolumes() {
    RPGrpShadowTexture* shadow = mpShadows[1];
    mShadowMode = 2;
    shadow->SHORT_0x70 |= 0x10;
    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathSV()->On();
}

void RPGolFieldManager::DisableVolumes() {
    RPGrpShadowTexture* shadow = mpShadows[1];
    mShadowMode = 2;
    shadow->SHORT_0x70 |= 0x10;
    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathSV()->Off();
}

void RPGolFieldManager::AddShadow(int index, RPGrpModel* model, int useMaterial) {
    if (!RPGolConfig::IsAvailable())
        return;
    RPGrpShadowTexture* shadow = lbl_804BF868->mpShadows[index];
    if (useMaterial)
        shadow->AddModelUseMaterial(model, 1.0f);
    else
        shadow->AddModel(model, 1.0f);
}

static const GXColor sShadowColor = {0, 0, 0, 80};

void RPGolFieldManager::SetShadowAlpha(int index, f32 scale) {
    if (RPGolConfig::IsAvailable())
        lbl_804BF868->mpShadows[index]->UNK_0x72[0] = u8(sShadowColor.a * scale);
}

struct RPGolFieldLight {
    struct Light {
        bool active;
        u8 pad[0x33];
        bool enabled;
    };
    u8 pad[8];
    Light* light;
};

extern "C" void fn_801C1DCC(RPGolFieldLight*, const VEC3*);

static inline bool HideLight() {
    bool hidden = false;
    RPGolConfig* cfg = lbl_804BF8C4;
    if (cfg->mode == 4 || cfg->mode == 7)
        hidden = true;
    return hidden;
}

void RPGolFieldManager::SetLightPosition() {
    if (RPGolCameraManager::IsTracking() || HideLight())
        mpLight->light->enabled = false;
    else
        mpLight->light->enabled = true;
    fn_801C1DCC(mpLight, &mLightPosition);
}

extern "C" {
void fn_802917D4(RPGolFieldManager*);
void fn_80293008(RPGolFieldManager*);
void fn_80292068(RPGolFieldManager*);
void fn_802C7234(RPGolTargetPin*);
void fn_801C2510(RPGolFieldLight*);
void fn_802A7248(RPGolKCol*, void*);
void* fn_801BF658(void*, int, EGG::Heap*);
u16 fn_801BF5E4(void*);
const RPGolFieldPlacement* fn_801BF564(void*, u16);
bool fn_802B5194(RPGolCameraMap*);
void fn_802B701C(RPGolTarget*, bool);
void fn_802C6E70(RPGolTargetPin*);
void fn_802914E4(RPGolFieldManager*);
bool fn_802B6C40(RPGolTarget*, const VEC3&, f32, VEC3*, f32*, int*, VEC3*);
void fn_802B6BD0(RPGolTarget*, const VEC3*, f32*);
}
extern RPGolKCol* lbl_804BF908;
RPGolFieldManager::~RPGolFieldManager() {}
static inline const char* CoursePath(const char* key, const char* extension) {
    const char* course = RPGolConfig::GetCourseName();
    if (extension)
        return RPGolString::GetInstance()->FormatSlot(0, "glf_%s_%s.%s", key,
                                                      course, extension);
    return RPGolString::GetInstance()->FormatSlot(0, "glf_%s_%s", key, course);
}
void RPGolFieldManager::LoadResource() {
    void* file = RPGolResourceManager::hasFile(
        CoursePath("course", "pmp"), RPGolResourceManager::EArchive_GameStage);
    mpPlacement = fn_801BF658(file, 1, EGG::Heap::getCurrentHeap());
    CountObjects();
    fn_802917D4(this);
    file = RPGolResourceManager::hasFile(
        CoursePath("course", "kcl"), RPGolResourceManager::EArchive_GameStage);
    fn_802A7248(lbl_804BF908, file);
    fn_80293008(this);
    fn_80292068(this);
    mpWind->LoadResource();
    mpCup->Init();
    for (int i = 0; i < 10; ++i)
        fn_802C7234(&mpTargetPins[i]);
    fn_801C2510(mpLight);
    mpLight->light->active = false;
}
void RPGolFieldManager::StartHole(int player) {
    if (!player) {
        mIndicator = false;
        mIndicatorBlend = 0.0f;
    }
    mpPin->StartHole();
    for (int i = 0; i < mTreeCount; ++i)
        mpTrees[i].UpdateProximity();
    if (!player) {
        unk88 = false;
        mHideMap = false;
        lbl_804BF870->UpdateMapScreen();
    }
    if (!player) {
        unk6C = false;
        lbl_804BF870->UpdateTiltScreen();
    }
}
bool RPGolFieldManager::HideInset() {
    if (lbl_804BF8D0->firstShot)
        mHideMap = true;
    else if (!lbl_804BF8D0->settings->GetController()->down(0x800))
        mHideMap = false;
    if (mHideMap)
        return true;
    if (lbl_804BF870->HideInset())
        return true;
    if (!fn_802B5194(RPGolCameraManager::GetMap()))
        return true;
    if (lbl_804BF860->IsDemoPlaying())
        return true;
    if (RPGolCameraManager::IsAlternateShot())
        return true;
    bool blending = 0.0f != lbl_804BF8D0->settings->mUnk74;
    if (blending)
        return true;
    return !unk88;
}
inline bool RPGolFieldManager::HideWind() const {
    if (lbl_804BF870->HideInset())
        return true;
    if (lbl_804BF860->IsDemoPlaying())
        return true;
    if (RPGolCameraManager::IsAlternateShot())
        return true;
    bool blending = 0.0f != lbl_804BF8D0->settings->mUnk74;
    if (blending)
        return true;
    return !unk6C;
}
void RPGolFieldManager::Draw() {
    int view = lbl_804BF8C4->mUnkB4;
    mpCourse->CalcAndEntry();
    if (!HideInset()) {
        mpMap->CalcAndEntry();
        if (mpMapOverlay)
            mpMapOverlay->CalcAndEntry();
    }
    if (mpBackdrop)
        mpBackdrop->CalcAndEntry();
    if (view != 6 && mpEnvironment)
        mpEnvironment->CalcAndEntry();
    if (view != 4 && view != 6) {
        for (int i = 0; i < mTreeCount; ++i)
            mpTrees[i].Draw();
        for (int i = 0; i < mWaterCount; ++i)
            mpWaterTrees[i].Draw();
    }
    if (HidePole()) {
        for (int i = 0; i < mTargetCount; ++i)
            fn_802B701C(&mpTargets[i], HideInset());
        for (int i = 0; i < 10; ++i)
            fn_802C6E70(&mpTargetPins[i]);
    }
    if (!HidePole())
        mpPin->Draw();
    mpCup->Draw();
    if (!HideWind())
        mpWind->Draw();
    if (mShadowMode > 0)
        --mShadowMode;
    else
        mpShadows[1]->SHORT_0x70 &= ~0x10;
}
void RPGolFieldManager::CountObjects() {
    int i;
    u16 count = fn_801BF5E4(mpPlacement);
    mTreeCount = 0;
    mWaterCount = 0;
    mPointCount = 0;
    mTargetCount = 0;
    mPinCount = 0;
    for (i = 0; i < count; ++i) {
        const RPGolFieldPlacement* item = fn_801BF564(mpPlacement, i);
        switch (item->type) {
        case 0x10002:
        case 0x10003:
        case 0x10006:
        case 0x1000B:
        case 0x1000D:
            ++mTreeCount;
            break;
        case 0x10004:
        case 0x10005:
        case 0x10007:
        case 0x1000C:
        case 0x1000E:
            ++mWaterCount;
            break;
        case 0x10011:
        case 0x10012:
        case 0x10013:
        case 0x10014:
            if (HidePole())
                ++mTargetCount;
            break;
        case 0x10001:
            lbl_804BF8C4->SetCourse(item->index, mPinCount);
            ++mPinCount;
            break;
        case 0x10000:
            ++mPointCount;
            break;
        }
    }
}
void RPGolFieldManager::RefreshProjection() {
    fn_802914E4(this);
}
bool RPGolFieldManager::CheckTargets(const VEC3& point, f32 radius,
                                     VEC3* normal, f32* depth, int* type,
                                     int* index, VEC3* position) const {
    for (int i = 0; i < mTargetCount; ++i) {
        if (fn_802B6C40(&mpTargets[i], point, radius, normal, depth, type,
                        position)) {
            *index = i;
            return true;
        }
    }
    return false;
}
void RPGolFieldManager::UpdateTarget(int index, const VEC3* point, f32* pos) {
    fn_802B6BD0(&mpTargets[index], point, pos);
}

RPGolCup::~RPGolCup() {}
RPGolTreeWater::RPGolTreeWater() {}
RPGolTreeWater::~RPGolTreeWater() {}
