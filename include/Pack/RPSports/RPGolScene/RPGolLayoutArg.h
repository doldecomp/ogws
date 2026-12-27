#ifndef RP_GOL_LAYOUT_ARG_H
#define RP_GOL_LAYOUT_ARG_H
#include <Pack/types_pack.h>

class RPGolLayoutArg {
    friend class RPGolLayoutManager;
    friend class RPGolPlayerManager;
public:
    RPGolLayoutArg() : mUnkBC(false), mUnkC0(1), mUnkC4(true),
                       mUnkC5(false), mUnkC8(0), mUnkCC(true) {}

    f32 GetWindSpeed() const;
    f32 GetDistance() const;
    f32 GetHeight() const;
    int SetDistance(f32 distance);

private:
    u8 mUnk0[0x38];
    bool mUnk38;
    int mClubIndex;
    u8 mClub;
    u8 mUnk41[0xB];
    f32 mWindSpeed;
    f32 mHeight;
    f32 mDistance;
    u8 mUnk58[0x10];
    bool mUseShortDistance;
    u8 mUnk69[0x53];
    bool mUnkBC;
    int mUnkC0;
    bool mUnkC4;
    bool mUnkC5;
    int mUnkC8;
    bool mUnkCC;
};

#endif
