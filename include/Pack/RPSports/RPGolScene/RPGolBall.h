#ifndef RP_GOL_BALL_H
#define RP_GOL_BALL_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

class RPGolBall {
public:
    u8 unk00[0x4C];
    Vec* mpPosition;
    u8 mUnk50[0x34];
    f32 mSpeed;
    u8 mUnk88[8];
    u16 mState;
    u8 mUnk92[0x82];
    int mUnk114;
    u8 mUnk118[0x20];
    int mUnk138;

    bool IsActive() const { return mUnk138 == 0 && mUnk114 >= 0; }
};

class RPGolBallManager {
public:
    u8 unk00[0x6B4];
    RPGolBall* mpCurrentBall;
};

extern RPGolBallManager* lbl_804BF890;

#endif
