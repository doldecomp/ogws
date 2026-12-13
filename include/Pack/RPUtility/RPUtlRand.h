#ifndef RP_UTILITY_RAND_H
#define RP_UTILITY_RAND_H
#include <Pack/types_pack.h>

#include <revolution/OS.h>

//! @addtogroup rp_utility
//! @{

/**
 * @brief Global random seeds which are stirred by player input
 */
class RPUtlRand {
public:
    /**
     * @brief Seeds both generators using the system clock
     */
    static void Initialize() {
        do {
            sLcgSeed = OSGetTick();
        } while (sLcgSeed == 0);

        do {
            sLfsrSeed = OSGetTick();
        } while (sLfsrSeed == 0);
    }

    /**
     * @brief Advances both generators by one step
     */
    static void Advance() {
        sLcgSeed = sLcgSeed * 0x41C64E6D + 12345;

        u32 lfsr = sLfsrSeed;
        if (lfsr & 1) {
            lfsr ^= 0x11020;
        }
        sLfsrSeed = lfsr >> 1;
    }

private:
    static u32 sLcgSeed;  //!< Linear congruential generator seed
    static u32 sLfsrSeed; //!< Linear feedback shift register seed
};

//! @}

#endif
