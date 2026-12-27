#ifndef RP_SPORTS_LINER_ANIM_S32_H
#define RP_SPORTS_LINER_ANIM_S32_H
#include <Pack/types_pack.h>

class RPSportsLinerAnimS32 {
public:
    explicit RPSportsLinerAnimS32(int capacity);

    void Calc();
    s32 GetValue() const;
    void AddKey(int frame, s32 value);
    void Play();

private:
    struct Key {
        bool used;
        int frame;
        s32 value;
    };

    enum PlayMode { Loop, Hold };

    int mCount;
    int mDuration;
    int mFrame;
    Key* mpKeys[100];
    int mPlaying;
    PlayMode mMode;
    int mCapacity;
};

#endif
