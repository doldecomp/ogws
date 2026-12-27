#ifndef RP_GOL_MODEL_H
#define RP_GOL_MODEL_H
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>

class RPGrpModel;

struct RPGolModel {

    u32 mUnk0;
    RPGrpModel* mpModel;
};

extern "C" void fn_80290778(RPGolModel*, void*, void*, RPGrpHandle, const char*,
                            int, int, u8, u32, u32);

#endif
