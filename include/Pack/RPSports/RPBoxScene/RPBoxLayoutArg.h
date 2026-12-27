#ifndef RP_BOX_LAYOUT_ARG_H
#define RP_BOX_LAYOUT_ARG_H
#include <Pack/types_pack.h>

struct RPBoxLayoutArg {
    RPBoxLayoutArg();

    u32 unk00;
    u8 unk04;
    s32 unk08;
    f32 unk0C;
    f32 unk10;
    u8 unk14[0xC];
    u32 unk20;
    f32 unk24;
    u32 unk28;
    u8 unk2C[4];
    u32 unk30;
    u32 unk34;
    u8 unk38[8];
    u32 unk40;
    u32 unk44;
};

#endif
