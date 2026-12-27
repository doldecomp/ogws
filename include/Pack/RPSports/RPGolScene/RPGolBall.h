#ifndef RP_GOL_BALL_H
#define RP_GOL_BALL_H
#include <Pack/RPSports/RPGolScene/RPGolModel.h>
#include <nw4r/math.h>

class RPGolBall : public RPGolModel {
public:
    explicit RPGolBall(bool special = false);
    virtual ~RPGolBall();

    u8 mUnk50[0xC];
    bool mMoving;
    bool mUnk5D;
    u8 mUnk5E[0x26];
    f32 mSpeed;
    u8 mUnk88[8];
    u16 mState;
    u8 mUnk92[6];
    int mLieOverride;
    u8 mUnk9C[0x1C];
    bool mUnkB8;
    u8 mUnkB9[0x5B];
    int mUnk114;
    u8 mUnk118[0x20];
    int mUnk138;
    u8 mUnk13C[0x70];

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
