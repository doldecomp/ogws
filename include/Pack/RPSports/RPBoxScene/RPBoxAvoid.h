#ifndef RP_BOX_AVOID_H
#define RP_BOX_AVOID_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>

class RPBoxAvoidCollider;

class RPBoxAvoid {
    int mState;
    int mNextState;
    int mLastState;
    int mPreviousState;
    f32 mTime;
    f32 mLastTime;
    int mCounter;

public:
    RPBoxAvoid();
    virtual ~RPBoxAvoid() {}
    void Reset();
    void Update(const Vec& position, const Mtx world, const Mtx local,
                bool active);

private:
    void ResetState();
    void AdvanceState(f32 step);
    int GetState() const { return mState; }

    RPBoxAvoidCollider* mpCollider;
    Vec mLocalPosition;
    u8 mUnk30[0x1C];
    bool mEnabled;
};

#endif
