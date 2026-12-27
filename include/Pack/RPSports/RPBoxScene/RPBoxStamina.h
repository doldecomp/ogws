#ifndef RP_BOX_STAMINA_H
#define RP_BOX_STAMINA_H
#include <Pack/types_pack.h>

class RPBoxStamina {
    enum State { Normal, Exhausted };

    State mState;
    f32 mDelta;
    f32 mStamina;
    f32 mStrength;
    f32 mStrengthSq;
    u16 mFlags;

public:
    RPBoxStamina();
    virtual ~RPBoxStamina() {}
    void Reset();
    void Update(bool enabled, bool reset);
    void Add(int action, f32 amount);
    bool IsDepleted() const;
};

#endif
