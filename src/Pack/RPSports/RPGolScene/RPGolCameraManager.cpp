#include <Pack/RPSports/RPGolScene/RPGolBall.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolCup.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraChanger.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraDemo.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraResult.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraShot.h>

class RPGolCameraZoom : public RPGolCameraBase {
public:
    RPGolCameraZoom();
private:
    u8 mUnk48[0x20];
};

class RPGolCameraPlace : public RPGolCameraBase {
public:
    RPGolCameraPlace();
private:
    u8 mUnk48[0x38];
};

class RPGolCameraPursuit : public RPGolCameraBase {
public:
    RPGolCameraPursuit();
private:
    u8 mUnk48[0x70];
};

class RPGolCameraMap : public RPGolCameraBase {
public:
    RPGolCameraMap();
private:
    u8 mUnk48[0x18];
};

RPGolCameraManager* lbl_804BF860;

extern "C" void fn_80294A08(TiltContext*, RPGolCameraBase*);
extern "C" void fn_802949EC(TiltContext*, RPGolCameraMap*);
extern "C" void fn_802949D0(TiltContext*, RPGolCameraStatic*);
extern "C" void fn_802949B4(TiltContext*, RPGolCameraTilt*);
extern "C" void fn_8029B240(RPGolBallManager*);
extern "C" bool fn_8029C178(RPGolCameraShot*);
extern "C" void fn_8029C180(RPGolCameraShot*);
extern "C" void fn_802B51D0(RPGolCameraMap*, int);
extern "C" void fn_802C441C(RPGolCameraPlace*, int);
extern "C" int fn_802C5B18(RPGolCameraShot*);
extern "C" bool fn_802C5A14(RPGolCameraPursuit*);

#pragma push
#pragma dont_inline on
void RPGolCameraManager::CreateInstance() {
    lbl_804BF860 = new RPGolCameraManager();
}

#pragma pop

void RPGolCameraManager::DestroyInstance() {
    delete lbl_804BF860;
    lbl_804BF860 = NULL;
}

RPGolCameraManager::RPGolCameraManager() {
    mpChanger = new RPGolCameraChanger();
    mpPrimary = NULL;
    mpActive = NULL;
    mpShot = new RPGolCameraShot();
    mpZoom = new RPGolCameraZoom();
    mpResult = new RPGolCameraResult();
    mpPlace = new RPGolCameraPlace();
    mpPursuit = new RPGolCameraPursuit();
    mpDemo = new RPGolCameraDemo();
    mpMap = new RPGolCameraMap();
    mpStatic = new RPGolCameraStatic();
    mpTilt = new RPGolCameraTilt();
}

RPGolCameraManager::~RPGolCameraManager() {}

inline void RPGolCameraManager::Select(RPGolCameraBase* next) {
    if (mpPrimary != NULL) {
        next->VF_0x18(*mpPrimary);
    } else {
        next->VF_0x14();
    }
    if (mpActive == mpPrimary) {
        mpPrimary = next;
        mpActive = next;
        fn_80294A08(lbl_804BF870, next);
    } else {
        mpPrimary = next;
    }
    fn_8029B240(lbl_804BF890);
    RPGolCameraBase::ResetOffset();
    mOffsetTimer = 0;
}

void RPGolCameraManager::CheckTransition() {
    int type = mpPrimary->mType;
    switch (type) {
    case 1: {
        int state = fn_802C5B18(mpShot);
        if (state == 1) {
            Select(mpPursuit);
        } else if (state == 2 && mpChanger->IsBallDistant(mpShot)) {
            Select(mpZoom);
        }
        break;
    }
    case 2:
        if (mpChanger->CheckZoom(mpZoom)) {
            Select(mpPlace);
        }
        break;
    case 5:
        if (fn_802C5A14(mpPursuit)) {
            Select(mpPlace);
        }
        break;
    }
    if ((type == 1 || type == 2 || type == 5) &&
        mpPrimary->mpRotation[1][1] < 0.87f) {
        Select(mpPlace);
    }
}

void RPGolCameraBase::Update() {}

struct RPGolVector2 {
    f32 x;
    f32 z;

    RPGolVector2(f32 dx, f32 dz) : x(dx), z(dz) {}
    ~RPGolVector2();
    f32 LengthSq() const { return x * x + z * z; }
};

RPGolVector2::~RPGolVector2() {}

struct GolfDemoContext;
extern GolfDemoContext* lbl_804BF868;
extern "C" const Vec* fn_80292294(GolfDemoContext*);
extern "C" bool fn_802970BC(RPGolBall*);
extern "C" void fn_80294900(TiltContext*, RPGolCameraBase*);
extern "C" void fn_80290390(f32 (*)[3]);

static inline bool Beyond(const Vec& a, const Vec& b, f32 radius) {
    return RPGolVector2(a.x - b.x, a.z - b.z).LengthSq() > radius * radius;
}

static inline bool Within(const Vec& a, const Vec& b, f32 radius) {
    return RPGolVector2(a.x - b.x, a.z - b.z).LengthSq() < radius * radius;
}

static inline bool IsInsideCup(const Vec& position, const Vec& cup) {
    f32 radius = RPGolCup::GetRadius();
    return RPGolVector2(position.x - cup.x, position.z - cup.z).LengthSq() < radius * radius;
}

void RPGolCameraManager::Update() {
    RPGolBall* ball = lbl_804BF890->mpCurrentBall;
    const Vec* position = ball->mpPosition;
    const Vec* cup = fn_80292294(lbl_804BF868);
    ClubSettings* settings = lbl_804BF8D0->settings;

    if (IsTracking()) {
        f32 radius = RPGolCup::GetRadius();
        if (Beyond(*position, *cup, radius) &&
            Within(*position, *cup, 5.0f) &&
            Beyond(settings->position, *cup, 10.0f) &&
            ball->mSpeed < 0.05f) {
            RPGolCameraBase::EnableOffset();
        }
    }

    if (ball->IsActive() && fn_802970BC(ball) && position->y < cup->y &&
        IsInsideCup(*position, *cup) && IsTracking()) {
        RPGolCameraBase::StartOffset(0.18f, 0.2f, 0.4f, 4.712389f);
    } else if (ball->mState == 10) {
        if (++mOffsetTimer >= 8 &&
            Beyond(settings->position, *cup, 10.0f)) {
            RPGolCameraBase::EnableOffset();
        }
    } else if (--mOffsetTimer < 0) {
        mOffsetTimer = 0;
    }

    if (!RPGolCameraBase::IsOffsetReturning()) {
        mpPrimary->Update();
    }
    mpActive->Apply();
    fn_80294900(lbl_804BF870, mpActive);
    fn_80290390(mpActive->mpRotation);
    mpMap->Update();
    mpMap->Apply();
    RPGolCameraBase::UpdateOffset();
}

void RPGolCameraManager::Reset() {
    mpShot->Init();
    mpZoom->Init();
    mpResult->Init();
    mpPlace->Init();
    mpPursuit->Init();
    mpDemo->Init();
    fn_802949EC(lbl_804BF870, mpMap);
    fn_802949D0(lbl_804BF870, mpStatic);
    mpTilt->Init();
    fn_802949B4(lbl_804BF870, mpTilt);
    mpPrimary = NULL;
    mpActive = NULL;
    Select(mpShot);
}

void RPGolCameraManager::StartHole(int player) {
    Select(mpShot);
    fn_802B51D0(mpMap, player);
}

void RPGolCameraManager::LoadResource() {}

void RPGolCameraManager::SetAnimation(u16 handle, const char* name, int frames) {
    mpDemo->SetAnimation(handle, name, frames);
}

void RPGolCameraManager::SelectResult() {
    Select(mpResult);
}

void RPGolCameraManager::UpdateShot() {
    fn_8029C180(lbl_804BF860->mpShot);
}

void RPGolCameraManager::ClearShotFlag() {
    lbl_804BF860->mpShot->mFlag = false;
}

bool RPGolCameraManager::IsShot() {
    return lbl_804BF860->mpActive->mType == 1;
}

bool RPGolCameraManager::IsTracking() {
    int type = lbl_804BF860->mpActive->mType;
    bool tracking = true;
    bool shot = type == 1 || type == 2;
    if (!shot && type != 5) {
        tracking = false;
    }
    return tracking;
}

RPGolCameraMap* RPGolCameraManager::GetMap() {
    return lbl_804BF860->mpMap;
}

f32 RPGolCameraManager::GetShotWeight() {
    if (lbl_804BF860->mpActive->mType != 1) {
        return 0.0f;
    }
    return 1.0f - lbl_804BF860->mpShot->mWeight;
}

bool RPGolCameraManager::IsDemoPlaying() const {
    bool playing = false;
    RPGolCameraDemo* demo = mpDemo;
    if (mpActive == demo && demo->mFrame < demo->mFrameCount) {
        playing = true;
    }
    return playing;
}

void RPGolCameraManager::SelectDemo() {
    Select(mpDemo);
}

void RPGolCameraManager::SelectShotAlternate() {
    RPGolCameraManager* manager = lbl_804BF860;
    manager->Select(manager->mpShot);
    manager->mpShot->mAlternate = true;
}

void RPGolCameraManager::SelectShot() {
    RPGolCameraManager* manager = lbl_804BF860;
    manager->Select(manager->mpShot);
}

bool RPGolCameraManager::IsAlternateShot() {
    RPGolCameraManager* manager = lbl_804BF860;
    RPGolCameraBase* active = manager->mpActive;
    RPGolCameraShot* shot = manager->mpShot;
    if (active != shot) {
        return false;
    }
    return fn_8029C178(shot);
}

void RPGolCameraManager::SetPlaceTarget(int target) {
    if (mpActive == mpPlace) {
        fn_802C441C(mpPlace, target);
    }
}
