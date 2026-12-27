#ifndef RP_GOL_CLUB_PT_H
#define RP_GOL_CLUB_PT_H
#include <Pack/RPSports/RPGolScene/RPGolClub.h>

class RPGolClubPT : public RPGolClub {
public:
    RPGolClubPT();
    virtual ~RPGolClubPT() {}
    virtual void VF_0xC(const nw4r::math::VEC2* direction, f32 power, int,
                        nw4r::math::VEC3* velocity, f32* spin);
    virtual void VF_0x10(f32* result, f32 power);
    virtual f32 VF_0x14(f32 start, f32 end);
    virtual f32 VF_0x18(f32 power, u16 surface);
    virtual f32 VF_0x1C(f32 power, u16 surface);
    virtual f32 VF_0x20(f32 power, u16 surface);
    virtual f32 VF_0x24(f32 power, u16 surface);
    virtual int VF_0x28();
    virtual int VF_0x2C();
    virtual f32 VF_0x30();
    virtual f32 VF_0x34();
    virtual f32 VF_0x38();
    virtual f32 VF_0x3C();

private:
    static f32 sScale[17];
};

#endif
