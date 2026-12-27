#ifndef RP_GOL_CLUB_H
#define RP_GOL_CLUB_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <nw4r/math.h>

struct RPGolModel;

class RPGolClubBase : public RP_DEBUG_STUB_1 {};

class RPGolClub : public RPGolClubBase {
public:
    explicit RPGolClub(int type);
    virtual ~RPGolClub() = 0;
    virtual UNKTYPE VF_0xC(UNKTYPE) = 0;
    virtual UNKTYPE VF_0x10(UNKTYPE) = 0;
    virtual UNKTYPE VF_0x14(UNKTYPE) = 0;
    virtual UNKTYPE VF_0x18(UNKTYPE) = 0;
    virtual UNKTYPE VF_0x1C(UNKTYPE) = 0;
    virtual f32 VF_0x20() = 0;
    virtual f32 VF_0x24() = 0;
    virtual int VF_0x28() = 0;
    virtual int VF_0x2C() = 0;
    virtual f32 VF_0x30() = 0;
    virtual f32 VF_0x34() = 0;
    virtual f32 VF_0x38() = 0;
    virtual f32 VF_0x3C() = 0;

    void CalcShot(const nw4r::math::VEC2* direction, nw4r::math::VEC3* velocity,
                  f32* spin, f32 power, f32 minSpeed, f32 maxSpeed,
                  f32 loft, f32 maxSpin);
    RPGolModel* GetModel() const;

private:
    int mType;
    RPGolModel* mpModelA;
    RPGolModel* mpModelB;
};

#endif
