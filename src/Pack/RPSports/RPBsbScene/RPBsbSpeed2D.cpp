#include <Pack/RPSports/RPBsbScene/RPBsbSpeed2D.h>
#include <Pack/RPSports/RPBsbScene/RPBsbLytCommon.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>

static f32 sSpeedScale = 1.6f;
static int sDisplayTime = 120;
static f32 sFadeStep = 0.1f;

RPBsbSpeed2D::RPBsbSpeed2D()
    : mpLayout(NULL), mState(0), mTimer(0), mAlpha(0.0f), mSpeed(0),
      mPitchType(0), mFlag(false) {}

RPBsbSpeed2D::~RPBsbSpeed2D() {}

void RPBsbSpeed2D::VF_0xC() {}
void RPBsbSpeed2D::VF_0x10() {}

void RPBsbSpeed2D::Reset() {
    mState = 0;
    mTimer = 0;
    mAlpha = 0.0f;
    mSpeed = 0;
    mPitchType = 0;
    mFlag = false;
    mpLayout->SetDistanceUnit(0x5687, 0);
    mpLayout->SetSpeedUnit(0x5686, 0);
}

void RPBsbSpeed2D::Show(f32 speed, int pitchType) {
    f32 kmh = 3.6f * (6.0f * speed);
    f32 value = (0.5f + kmh) * sSpeedScale;
    if (RPSysProjectLocal::GetInstance()->getRegion() ==
        RPSysProjectLocal::ERegion_NTSC_U) {
        value = 0.62137f * value;
    }
    int duration = sDisplayTime;
    mPitchType = pitchType;
    mState = 0;
    mSpeed = value;
    mTimer = duration;
    mAlpha = 0.0f;

    const int messages[][2] = {
        {0x567C, 0}, {0x567C, 3}, {0x567C, 1}, {0x567C, 2}
    };
    mpLayout->SetPitchName(messages[pitchType][0], messages[pitchType][1]);
    Start(0x4000, 0);
}

int RPBsbSpeed2D::Update() {
    switch (mState) {
    case 0:
        mAlpha += sFadeStep;
        if (mAlpha > 1.0f) {
            mpLayout->ShowSpeed(mSpeed, mFlag);
            ++mState;
            mAlpha = 1.0f;
        }
        break;
    case 1:
        if (mTimer >= 0 && --mTimer < 0) {
            mpLayout->HideSpeed();
            ++mState;
        }
        break;
    case 2:
        mAlpha -= sFadeStep;
        if (mAlpha < 0.0f) {
            mAlpha = 0.0f;
            ++mState;
            RPUtlObjBase::Stop();
        }
        break;
    }
    return 0;
}

int RPBsbSpeed2D::VF_0x1C() {
    return 0;
}

void RPBsbSpeed2D::Stop() {
    RPUtlObjBase::Stop();
}
