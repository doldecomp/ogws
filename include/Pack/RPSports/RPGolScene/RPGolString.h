#ifndef RP_GOL_STRING_H
#define RP_GOL_STRING_H
#include <Pack/RPSingleton.h>

class RPGolString {
    RP_SINGLETON_DECL(RPGolString);

public:
    void Reset() { mCount = 0; }
    const char* Format(const char* format, ...);
    const char* FormatSlot(int slot, const char* format, ...);

private:
    char mBuffers[32][48];
    int mCount;
    char mSlots[2][48];
};

#endif
