#ifndef RP_SPORTS_BOW_LANE_NAGITAOSHI_H
#define RP_SPORTS_BOW_LANE_NAGITAOSHI_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowLane.h>

class RPBowPinModelNagitaoshi;

//! @addtogroup rp_bow
//! @{

struct RPBowLaneNagitaoshi : public RPBowLane {
    // RPBowLane laneContext                          // offset 0x4, size 0x2080
    float field_0x2080;                                 // offset 0x2080, size 0x4
    float field_0x2084;                                 // offset 0x2084, size 0x4
    float field_0x2088;                                 // offset 0x2088, size 0x4
    float field_0x208C;                                 // offset 0x208C, size 0x4
    float field_0x2090;                                 // offset 0x2090, size 0x4
    float field_0x2094;                                 // offset 0x2094, size 0x4
    float field_0x2098;                                 // offset 0x2098, size 0x4
    float field_0x209C;                                 // offset 0x209C, size 0x4
    float field_0x20A0;                                 // offset 0x20A0, size 0x4
    float field_0x20A4;                                 // offset 0x20A4, size 0x4
    float field_0x20A8;                                 // offset 0x20A8, size 0x4
    float field_0x20AC;                                 // offset 0x20AC, size 0x4
    float field_0x20B0;                                 // offset 0x20B0, size 0x4
    float field_0x20B4;                                 // offset 0x20B4, size 0x4
    float field_0x20B8;                                 // offset 0x20B8, size 0x4
    float field_0x20BC;                                 // offset 0x20BC, size 0x4
    float field_0x20C0;                                 // offset 0x20C0, size 0x4
    float field_0x20C4;                                 // offset 0x20C4, size 0x4
    RPBowPinModelNagitaoshi* powerThrowsPinManager;  // offset 0x20C8, size 0x4
    u8 pad_0x20CC[0x4];                                 // offset 0x20CC, size 0x4
    u8 flag_0x20D0;                                     // offset 0x20D0, size 0x1
    u8 flag_0x20D1;                                     // offset 0x20D1, size 0x1
    u8 flag_0x20D2;                                     // offset 0x20D2, size 0x1
    u8 flag_0x20D3;                                     // offset 0x20D3, size 0x1
    u8 pad_0x20D4[0x878];                               // offset 0x20D4, size 0x878
    int field_0x294C;                                   // offset 0x294C, size 0x4
};

//! @}

#endif
