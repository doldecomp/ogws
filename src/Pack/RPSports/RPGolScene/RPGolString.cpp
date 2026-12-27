#include <Pack/RPSports/RPGolScene/RPGolString.h>

#include <cstdio>

RP_SINGLETON_IMPL(RPGolString);

inline RPGolString::RPGolString() : mCount(0) {}

RPGolString::~RPGolString() {}

const char* RPGolString::Format(const char* format, ...) {
    if (mCount >= 32) {
        return "バッファが足りません";
    }

    std::va_list args;
    va_start(args, format);
    std::vsnprintf(mBuffers[mCount], sizeof(mBuffers[0]), format, args);
    va_end(args);
    return mBuffers[mCount++];
}

const char* RPGolString::FormatSlot(int slot, const char* format, ...) {
    std::va_list args;
    va_start(args, format);
    std::vsnprintf(mSlots[slot], sizeof(mSlots[0]), format, args);
    va_end(args);
    return mSlots[slot];
}
