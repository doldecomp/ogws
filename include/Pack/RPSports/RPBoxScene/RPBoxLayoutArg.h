#ifndef RP_BOX_LAYOUT_ARG_H
#define RP_BOX_LAYOUT_ARG_H
#include <Pack/types_pack.h>

struct RPBoxLayoutArg {
    RPBoxLayoutArg();

    u32 unk00;
    u8 unk04;
    s32 unk08;
    struct Pair {
        f32 values[2];
        Pair() {}
        Pair(f32 x, f32 y) {
            values[0] = x;
            values[1] = y;
        }
    } unk0C;
    struct Words {
        u32 values[2];
    } unk14;
    u32 unk1C;
    u32 unk20;
    f32 unk24;
    u32 unk28;
    u32 unk2C;
    u32 unk30;
    u32 unk34;
    Words unk38;
    u32 unk40;
    u32 unk44;
};

#endif
