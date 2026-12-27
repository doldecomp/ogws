#ifndef RP_GOL_MAIN_H
#define RP_GOL_MAIN_H
#include <Pack/types_pack.h>

class RPGolScene;

class RPGolMain {
public:
    u32 mUnk0;
    RPGolScene* mpScene;
    u8 mUnk8[8];
    bool mUnk10;
    bool mUnk11;
};

extern RPGolMain* lbl_804BF850;

#endif
