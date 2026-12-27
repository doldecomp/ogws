#ifndef RP_SPORTS_BOW_PIN_STATUS_H
#define RP_SPORTS_BOW_PIN_STATUS_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

struct PinStatus {
    // total size: 0x14
    u32 pinBits[4]; // 0x0, Bitmask where each bit represents a pin (0=down,
                    // 1=standing)
    s32 pinCount;   // 0x10

    const u32* getPinBits() const {
        const u32* bits = pinBits;
        return bits;
    }

    int getStandingPinCount() const {
        int count = 0;
        for (int i = 0; i < pinCount; ++i) {
            if (pinBits[i / 30] & (1 << (i % 30))) {
                count++;
            }
        }
        return count;
    }
};

//! @}

#endif
