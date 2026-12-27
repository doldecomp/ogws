#include <Pack/RPSports/RPGolScene/RPGolBall.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPGraphics/IRPGrpModelCallback.h>

class RPGolBalloon : public RPGolModel, public IRPGrpModelCallback {
public:
    RPGolBalloon() {}
    virtual ~RPGolBalloon() {}
    virtual void EditJointLocalMtx(RPGrpModel*, u16, nw4r::math::MTX34*,
                                   nw4r::math::VEC3*);

private:
    u8 mUnk54[0xC];
};

RPGolBallManager* lbl_804BF890;
struct GolfDemoContext;
extern GolfDemoContext* lbl_804BF868;
extern "C" const Vec* fn_80292294(GolfDemoContext*);
extern "C" void fn_80296FD8(RPGolBall*);
extern "C" bool fn_80297088(RPGolBall*);
extern "C" void fn_802972E0(RPGolBall*);
extern "C" void fn_802973DC(RPGolBall*);
extern "C" void fn_802973F4(RPGolBall*);
extern "C" void fn_80297934(RPGolBall*);
extern "C" void fn_80299890(RPGolBall*, bool);
extern "C" void fn_80299ACC(RPGolBall*);
extern "C" void fn_80299BE4(RPGolBall*);
extern "C" void fn_8029A038();
extern "C" void fn_8029A2D0(RPGolBall*, bool);
extern "C" void fn_8029A724(RPGolBall*);
extern "C" void fn_8029A898(RPGolBall*);
extern "C" void fn_8029AA00(RPGolBall*, int);
extern "C" void fn_8029ADBC();
extern "C" void fn_802B020C(RPGolBalloon*);
extern "C" void fn_802B02A8(RPGolBalloon*, bool);
extern "C" void fn_802B02F8(RPGolBalloon*);
extern "C" void fn_802B0394(RPGolBalloon*, int);
extern "C" void fn_802B03B8(RPGolBalloon*, RPGolBall*);
extern "C" void fn_802B0798(RPGolBalloon*, int);

void RPGolBallManager::CreateInstance() {
    lbl_804BF890 = new RPGolBallManager();
}

void RPGolBallManager::DestroyInstance() {
    delete lbl_804BF890;
    lbl_804BF890 = NULL;
}

inline RPGolBallManager::RPGolBallManager() {
    fn_8029ADBC();
    fn_8029A038();
    mpBalloons = new RPGolBalloon[4];
}

RPGolBallManager::~RPGolBallManager() {}

void RPGolBallManager::LoadResource() {
    for (int i = 0; i < 4; ++i) {
        fn_8029AA00(&mBalls[i], i);
    }
    for (int i = 0; i < lbl_804BF8D0->playerCount; ++i) {
        fn_802B0798(&mpBalloons[i], i);
    }
}

void RPGolBallManager::Reset() {
    for (int i = 0; i < 4; ++i) {
        fn_8029A898(&mBalls[i]);
    }
    mpCurrentBall = mBalls;
}

void RPGolBallManager::StartHole() {
    for (int i = 0; i < 4; ++i) {
        fn_80296FD8(&mBalls[i]);
    }
    mpCurrentBall = &mBalls[lbl_804BF8D0->CurrentIndex()];
    fn_8029A724(mpCurrentBall);
    for (int i = 0; i < 4; ++i) {
        fn_802B02F8(&mpBalloons[i]);
        fn_802B02A8(&mpBalloons[i], false);
    }
}

static inline bool SetMax(f32& max, f32 value) {
    if (value > max) {
        max = value;
        return true;
    }
    return false;
}

void RPGolBallManager::UpdateModels() {
    RPGolCameraBase* active = lbl_804BF860->GetActive();
    const Vec* camera = reinterpret_cast<const Vec*>(active->mpPosition);
    int count = lbl_804BF8D0->playerCount;
    int order[4];
    f32 distance[4];
    for (int i = 0; i < count; ++i) {
        distance[i] = PSVECSquareDistance(camera, mpBalloons[i].GetPosition());
    }
    for (int i = 0; i < count; ++i) {
        f32 max = -1.0f;
        int farthest = -1;
        for (int j = 0; j < count; ++j) {
            f32 value = distance[j];
            if (value != -1.0f && SetMax(max, value)) {
                farthest = j;
            }
        }
        order[farthest] = i;
        distance[farthest] = -1.0f;
    }
    for (int i = 0; i < count; ++i) {
        if (lbl_804BF8D0->ShowBall(i)) {
            bool hidden = i != lbl_804BF8D0->CurrentIndex() && fn_80297088(&mBalls[i]);
            fn_8029A2D0(&mBalls[i], hidden);
            if (i != lbl_804BF8D0->CurrentIndex()) {
                fn_802B0394(&mpBalloons[i], order[i]);
                fn_802B03B8(&mpBalloons[i], &mBalls[i]);
            }
        }
    }
}

void RPGolBallManager::Step(bool) {
    if (mpCurrentBall->mMoving && mpCurrentBall->mUnk138 == 0) {
        fn_80299890(mpCurrentBall, false);
    }
}

void RPGolBallManager::Update() {
    RPGolBall* ball = mpCurrentBall;
    if (ball->mMoving) {
        if (ball->mUnk138 != 0) {
            fn_80299ACC(ball);
        } else {
            fn_80299BE4(ball);
        }
    } else if (!ball->mUnk5D && ball->mUnkB8) {
        fn_802973DC(ball);
    }
    fn_802972E0(mpCurrentBall);
    fn_802973F4(mpCurrentBall);
    if (!RPGolCameraManager::IsTracking()) {
        const Vec* cup = fn_80292294(lbl_804BF868);
        int near = PSVECSquareDistance(mpCurrentBall->GetPosition(), cup) < 10000.0f;
        for (int i = 0; i < 4; ++i) {
            fn_802B02A8(&mpBalloons[i], fn_80297088(&mBalls[i]) && near);
        }
    }
}

void RPGolBallManager::Draw() {
    int count = lbl_804BF8D0->playerCount;
    for (int i = 0; i < count; ++i) {
        if (lbl_804BF8D0->ShowBall(i)) {
            bool hidden = i != lbl_804BF8D0->CurrentIndex() && fn_80297088(&mBalls[i]);
            if (!hidden) {
                fn_80297934(&mBalls[i]);
            }
        }
    }
}

void RPGolBallManager::ResetBalloons() {
    for (int i = 0; i < 4; ++i) {
        fn_802B02A8(&mpBalloons[i], false);
    }
}

void RPGolBallManager::OnCameraChange() {
    for (int i = 0; i < 4; ++i) {
        fn_802B020C(&mpBalloons[i]);
    }
}
