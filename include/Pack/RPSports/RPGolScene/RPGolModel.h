#ifndef RP_GOL_MODEL_H
#define RP_GOL_MODEL_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>

class RPGrpModel;

struct RPGolModelBase : public RP_DEBUG_STUB_1 {};

struct RPGolModel : public RPGolModelBase {
    RPGolModel();

    const Vec* GetPosition() const { return reinterpret_cast<const Vec*>(mpPosition); }

    RPGrpModel* mpModel;
    u32 mUnk8;
    f32 mRotation[3][3];
    f32 mPosition[3];
    f32 mScale[3];
    f32 (*mpRotation)[3];
    f32* mpPosition;
};

extern "C" void fn_80290778(RPGolModel*, void*, void*, RPGrpHandle, const char*,
                            int, int, u8, u32, u32);

#endif
