#ifndef RP_GOL_BALL_H
#define RP_GOL_BALL_H
#include <Pack/RPSports/RPGolScene/RPGolModel.h>
#include <nw4r/math.h>

class RPSysEffect;
struct RPGolShotData;

class RPGolBall : public RPGolModel {
public:
    explicit RPGolBall(bool special = false);
    virtual ~RPGolBall();

    static void CreateSimulation();
    static void InitSurfaceTables();
    void Launch(const nw4r::math::VEC3& velocity, f32 spin, f32 sideSpin);
    void BeginSimulation();
    void UpdateSimulation();
    void DrawMarker();
    static f32 GetRadius();
    static f32 GetCameraRange();
    bool IsAirborne() const;
    void Hit(f32 power, RPGolShotData* shot);
    void Stop();
    void UpdateEffects();
    void UpdateTarget();
    bool IsTimedOut() const;
    bool IsInCup() const;
    bool WasInCup() const;
    bool IsOnGreen() const;
    bool IsSurface15() const;
    f32 GetHorizontalDistance() const;
    void KillStartEffect();

    bool mSpecial;
    int mFrames;
    int mUnk58;
    bool mMoving;
    bool mUnk5D;
    bool mUnk5E;
    u8 mUnk5F[0x19];
    nw4r::math::VEC3 mVelocity;
    f32 mSpeed;
    f32 mSpin;
    f32 mSideSpin;
    u16 mState;
    u16 mInitialState;
    int mUnk94;
    int mLieOverride;
    int mUnk9C;
    u8 mUnkA0[0x18];
    bool mUnkB8;
    int mTarget;
    nw4r::math::VEC3 mTargetPosition;
    u8 mUnkCC[0x18];
    nw4r::math::VEC3 mLastPosition;
    u8 mUnkF0[0x18];
    int mFrame;
    u8 mUnk10C[8];
    int mUnk114;
    int mUnk118, mEndFrame;
    u16 mLastState;
    u8 mUnk122[7];
    bool mUnk129;
    u8 mUnk12A[0xE];
    int mUnk138;
    RPSysEffect* mpTrail;
    RPSysEffect* mpStartEffect;
    void* mpSound;
    bool mUnk148, mUnk149, mUnk14A, mUnk14B;
    u8 mUnk14C[4];
    RPGolModel mShadow;
    nw4r::math::VEC3 mRotationAxis;

    bool IsActive() const { return mUnk138 == 0 && mUnk114 >= 0; }
};

class RPGolBalloon;
class RPGolBallManagerBase : public RP_DEBUG_STUB_1 {};

class RPGolBallManager : public RPGolBallManagerBase {
public:
    static void CreateInstance();
    static void DestroyInstance();
    RPGolBallManager();
    virtual ~RPGolBallManager();
    void LoadResource();
    void Reset();
    void StartHole();
    void UpdateModels();
    void Step(bool last);
    void Update();
    void Draw();
    void ResetBalloons();
    void OnCameraChange();

    RPGolBall mBalls[4];
    RPGolBall* mpCurrentBall;
    RPGolBalloon* mpBalloons;
};

extern RPGolBallManager* lbl_804BF890;

#endif
