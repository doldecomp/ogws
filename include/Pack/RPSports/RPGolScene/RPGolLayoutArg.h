#ifndef RP_GOL_LAYOUT_ARG_H
#define RP_GOL_LAYOUT_ARG_H
#include <Pack/types_pack.h>

class RPGolLayoutArg {
public:
    f32 GetWindSpeed() const;
    f32 GetDistance() const;
    f32 GetHeight() const;
    int SetDistance(f32 distance);

private:
    u8 mUnk0[0x4C];
    f32 mWindSpeed;
    f32 mHeight;
    f32 mDistance;
    u8 mUnk58[0x10];
    bool mUseShortDistance;
};

#endif
