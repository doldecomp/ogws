#include <Pack/RPSports/RPGolScene/RPGolBall.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraChanger.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraShot.h>
#include <nw4r/math.h>

extern "C" bool fn_802C4818(RPGolCameraZoom* camera);

bool RPGolCameraChanger::IsBallDistant(const RPGolCameraShot* camera) const {
    return PSVECSquareDistance(camera->GetPosition(),
                               lbl_804BF890->mpCurrentBall->GetPosition()) > 2500.0f;
}

bool RPGolCameraChanger::CheckZoom(RPGolCameraZoom* camera) {
    return fn_802C4818(camera);
}
