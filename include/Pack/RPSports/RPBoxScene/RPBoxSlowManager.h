#ifndef RP_BOX_SLOW_MANAGER_H
#define RP_BOX_SLOW_MANAGER_H
#include <Pack/types_pack.h>

class RPBoxSlowManager {
public:
    RPBoxSlowManager();
    static void SetSteps(int steps);
    void Init();
    static void SetSpeed(f32 speed);
    void Update();
    void Start(int preset);
    void Start(f32 speed, u16 enter, u16 hold, u16 exit);
    bool IsNormal() const { return 1.0f == mSpeed; }

private:
    enum Phase { Normal, Hold, Enter, Exit };
    f32 mSpeed;
    f32 mStartSpeed;
    f32 mTargetSpeed;
    Phase mPhase;
    u16 mFrame;
    u16 mEnter;
    s16 mHold;
    u16 mExit;
    u8 mUnk18[4]; // Scene allocation extends to 0x1C
};

#endif
