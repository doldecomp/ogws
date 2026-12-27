#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolModel.h>

struct ClubSettings {
    u8 pad[0x80];
    bool useModelA;
};

struct ClubContext {
    u8 pad[0x334];
    ClubSettings* settings;
};

extern ClubContext* lbl_804BF8D0;
extern const f32 lbl_804C4390 = 0.2f;
extern "C" void fn_802A3758(const nw4r::math::VEC2*, nw4r::math::VEC3*, f32);

RPGolClub::RPGolClub(int type) : mType(type) {
    mpModelA = new RPGolModel;
    mpModelB = new RPGolModel;
}

RPGolClub::~RPGolClub() {}

void RPGolClub::CalcShot(const nw4r::math::VEC2* direction,
                         nw4r::math::VEC3* velocity, f32* spin, f32 power,
                         f32 minSpeed, f32 maxSpeed, f32 loft, f32 maxSpin) {
    const f32 angle = NW4R_MATH_DEG_TO_RAD(loft);
    fn_802A3758(direction, velocity, angle);
    const f32 speed = power * (maxSpeed - minSpeed) + minSpeed;
    *velocity *= speed;
    *spin = maxSpin * power;
}

RPGolModel* RPGolClub::GetModel() const {
    if (lbl_804BF8D0->settings->useModelA) {
        return mpModelA;
    }
    return mpModelB;
}
