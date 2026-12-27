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
    u8 pad[0x18];
    Vec position;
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
bool fn_8029256C(RPGolFieldManager*);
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
    if (lbl_804BF8C4->mode == 5 || lbl_804BF8C4->mode == 8)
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
    if (!fn_8029256C(this))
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
        u8 pad[0x34];
        bool enabled;
    };
    u8 pad[8];
    Light* light;
};

extern "C" void fn_801C1DCC(RPGolFieldLight*, const VEC3*);

static inline bool HideLight() {
    bool hidden = false;
    if (lbl_804BF8C4->mode == 4 || lbl_804BF8C4->mode == 7)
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
