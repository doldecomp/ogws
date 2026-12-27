#include <Pack/RPSports/RPGolScene/RPGolCameraChanger.h>
#include <nw4r/math.h>

class RPGolCameraShot {
public:
    u8 unk00[0x40];
    Vec* mpPosition;
};

class RPGolBall {
public:
    u8 unk00[0x4C];
    Vec* mpPosition;
};

class RPGolBallManager {
public:
    u8 unk00[0x6B4];
    RPGolBall* mpCurrentBall;
};

extern RPGolBallManager* lbl_804BF890;
extern "C" bool fn_802C4818(RPGolCameraZoom* camera);

bool RPGolCameraChanger::IsBallDistant(const RPGolCameraShot* camera) const {
    return PSVECSquareDistance(camera->mpPosition,
                               lbl_804BF890->mpCurrentBall->mpPosition) > 2500.0f;
}

bool RPGolCameraChanger::CheckZoom(RPGolCameraZoom* camera) {
    return fn_802C4818(camera);
}
