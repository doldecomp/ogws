#ifndef RP_BOX_COMBINATION_H
#define RP_BOX_COMBINATION_H
#include <Pack/types_pack.h>

class RPBoxCombination {
    u16 mChain;
    f32 mTimeLeft;
    u16 mDuration;
    f32 mRemainingRatio;
    u16 mTotal;
    int mSide;

public:
    RPBoxCombination();
    virtual ~RPBoxCombination() {}
    void Init();
    void Reset();
    void Update();
    void ResetForSide(int side);
    void Add(int side);
};

#endif
