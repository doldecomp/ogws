#ifndef RP_GOL_LAYOUT_ARG_H
#define RP_GOL_LAYOUT_ARG_H
#include <Pack/types_pack.h>

class RPGolLayoutArg {
    friend class RPGolLayoutManager;
    friend class RPGolLytHoleDemo;
    friend class RPGolLytHoleOut;
    friend class RPGolLytTargetPoint;
    friend class RPGolLytShotNumber;
    friend class RPGolLytStartPoint;
    friend class RPGolLytGiveUp;
    friend class RPGolLytLiePin;
    friend class RPGolPlayerManager;
    friend struct RPGolPlayer;
    friend class RPGolClubManager;
    friend class RPGolSequenceOnepat;
public:
    RPGolLayoutArg() : mUnkBC(false), mUnkC0(1), mUnkC4(true),
                       mUnkC5(false), mUnkC8(0), mUnkCC(true) {}

    void SetHole(int hole, int par) {
        mHole = hole;
        mPar = par;
        mMode = 3;
    }
    void SetPlayer(int player) { mPlayer = player; }
    void SetShotNumber(int shot) { mShotNumber = shot; }
    void SetGiveUpScore(int score) { mGiveUpScore = score; }
    void SetIndicator(bool visible) { mUnkC5 = visible; }
    void SetStartPoint(int point) { mStartPoint = point; }
    void SetHintVisible(bool visible) { mHintVisible = visible; }
    f32 GetWindSpeed() const;
    f32 GetDistance() const;
    f32 GetHeight() const;
    int SetDistance(f32 distance);

private:
    int mPlayer;
    u8 mUnk4[0x30];
    int mMode;
    bool mUnk38;
    int mClubIndex;
    u8 mClub;
    u8 mUnk41[0xB];
    f32 mWindSpeed;
    f32 mHeight;
    f32 mDistance;
    int mHoleResult;
    int mHole;
    int mPar;
    int mTargetPoints;
    bool mUseShortDistance;
    u8 mUnk69[3];
    int mShotNumber;
    int mStartPoint;
    int mGiveUpScore;
    bool mTryAgain;
    int mLie;
    bool mUnk80;
    u8 mUnk81[0xB4 - 0x81];
    bool mHintVisible;
    u8 mUnkB5[7];
    bool mUnkBC;
    int mUnkC0;
    bool mUnkC4;
    bool mUnkC5;
    int mUnkC8;
    bool mUnkCC;
};

#endif
