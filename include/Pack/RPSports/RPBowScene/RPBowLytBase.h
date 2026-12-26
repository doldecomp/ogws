#ifndef RP_SPORTS_BOW_LYT_BASE_H
#define RP_SPORTS_BOW_LYT_BASE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

struct DummyLayoutBase {
    // total size: 0xC
    virtual void dummy();

    u8 mUnk4;         // offset 0x4, size 0x1
    u8 pad_0x5[0x3];  // offset 0x5, size 0x3
    u8 pad_0x8[0x4];  // offset 0x8, size 0x4
};

//! @}

#endif
