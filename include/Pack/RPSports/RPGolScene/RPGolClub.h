#ifndef RP_GOL_CLUB_H
#define RP_GOL_CLUB_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <nw4r/math.h>

struct ClubSettings {
    u8 pad[0x37];
    bool finished;
    u8 pad38[4];
    f32 heading;
    nw4r::math::VEC2 aim;
    u8 pad48[0xC];
    Vec position;
    u8 pad60[0xC];
    u16 surface;
    u8 pad6E[0xA];
    int strokes;
    int limit;
    bool useModelA;
    u8 pad81[3];
    int controller;
    u8 pad88[0x44];

    bool AtLimit() const { return limit == strokes + 2; }
};

struct ClubContext {
    u8 pad[4];
    ClubSettings players[4];
    ClubSettings* settings;
    int playerCount;
    bool mUnk33C;

    int CurrentIndex() const { return settings - players; }
    bool ShowBall(int i) const {
        if (players[i].strokes <= 0) {
            return false;
        }
        if (i == CurrentIndex() && !mUnk33C) {
            return true;
        }
        if (players[i].finished || players[i].AtLimit()) {
            return false;
        }
        return true;
    }
};

extern ClubContext* lbl_804BF8D0;

struct RPGolModel;

class RPGolClubBase : public RP_DEBUG_STUB_1 {};

class RPGolClub : public RPGolClubBase {
public:
    explicit RPGolClub(int type);
    virtual ~RPGolClub() = 0;
    virtual void VF_0xC(const nw4r::math::VEC2* direction, f32 power, int,
                        nw4r::math::VEC3* velocity, f32* spin) = 0;
    virtual void VF_0x10(f32* result, f32 power) = 0;
    virtual f32 VF_0x14(f32 start, f32 end) = 0;
    virtual f32 VF_0x18(f32 power, u16 surface) = 0;
    virtual f32 VF_0x1C(f32 power, u16 surface) = 0;
    virtual f32 VF_0x20(f32 power, u16 surface) = 0;
    virtual f32 VF_0x24(f32 power, u16 surface) = 0;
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

protected:
    static inline f32 Interpolate(f32 x, f32 a, f32 low, f32 high, f32 b) {
        b -= a;
        if (0.0f == b) {
            return low;
        }
        return low + (high - low) * (x - a) / b;
    }

private:
    int mType;
    RPGolModel* mpModelA;
    RPGolModel* mpModelB;
};

#endif
