#ifndef RP_BOX_AUDIENCE_H
#define RP_BOX_AUDIENCE_H
#include <Pack/RPSports/RPBoxScene/RPBoxMiiManager.h>

class RPGrpCaptureTexture;

struct RPBoxAudienceState {
    int state, next, last, previous;
    f32 time, lastTime;
    int counter;

    RPBoxAudienceState() {
        next = -1;
        state = last = previous = -1;
        time = lastTime = 0.0f;
        counter = 0;
    }
    virtual ~RPBoxAudienceState();
};

class RPBoxAudience : public RPUtlDohObjBase {
public:
    RPBoxAudience();
    virtual ~RPBoxAudience();
    virtual void Create();
    virtual void LoadResource();
    virtual void Reset();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    void UpdateVisibility();

private:
    struct Pair {
        RPSysKokeshiIcon* icons[2];
    };
    u8 mPad10[4];
    RPGrpCaptureTexture* mCapture;
    RPGrpModel* mModels[3];
    Pair mFront[16];
    Pair mBack[64];
    int mLevel;
    s16 mIndex, mTimer;
    u8 mPad2AC[4];
    f32 mUnk2B0, mUnk2B4;
    f32 mUnk2B8, mUnk2BC, mUnk2C0, mUnk2C4;
    int mUnk2C8;
    RPBoxAudienceState mState;
};
#endif
