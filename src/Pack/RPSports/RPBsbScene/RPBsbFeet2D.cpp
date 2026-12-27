#include <Pack/RPSports/RPBsbScene/RPBsbFeet2D.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsScore.h>

class RPBsbBall {
public:
    u8 unk_0x0[8];
    nw4r::math::MTX34* mpMtx;
};

extern "C" void fn_80254AD0(EGG::Vector3f*, const nw4r::math::MTX34*);
extern "C" void fn_801BF1CC(EGG::Vector3f*, const EGG::Vector3f*,
                            const EGG::Vector3f*);
extern "C" void fn_8027B998(void*);
extern "C" void fn_8027B970(void*);
extern "C" void fn_8027BB94(void*, int);

static f32 sFadeStep = 0.1f;

RPBsbFeet2D::RPBsbFeet2D(RPBsbBall* pBall, const EGG::Vector3f& origin, f32 scale)
    : mpLayout(NULL), mState(0), mAlpha(0.0f), mScale(scale), mDistance(0),
      mpBall(pBall) {
    mOrigin.x = origin.x;
    mOrigin.y = origin.y;
    mOrigin.z = origin.z;
}

RPBsbFeet2D::~RPBsbFeet2D() {}

void RPBsbFeet2D::VF_0xC() {}
void RPBsbFeet2D::VF_0x10() {}

void RPBsbFeet2D::Reset() {
    mState = 0;
    mAlpha = 0.0f;
    mDistance = 0;
}

void RPBsbFeet2D::Show() {
    Reset();
    if (!IsActive()) {
        fn_8027B998(mpLayout);
        Start(0x4000, 0);
    }
}

void RPBsbFeet2D::SetDistance(int distance) {
    mDistance = distance;
    mState = 1;
}

void RPBsbFeet2D::BeginFade() {
    if (IsActive()) {
        if (mState != 2) {
            fn_8027B970(mpLayout);
        }
        mState = 2;
    }
}

int RPBsbFeet2D::Update() {
    EGG::Vector3f pos;
    fn_80254AD0(&pos, mpBall->mpMtx);

    switch (mState) {
    case 0: {
        pos.y = 0.0f;
        EGG::Vector3f distance;
        EGG::Vector3f delta;
        fn_801BF1CC(&delta, &pos, &mOrigin);
        distance.x = delta.x;
        distance.y = delta.y;
        distance.z = delta.z;
        mDistance = mScale * PSVECMag(distance);
        int converted = RPSportsScore::ConvertMeters(mDistance);
        mAlpha += sFadeStep;
        mDistance = converted;
        if (mAlpha > 1.0f) {
            mAlpha = 1.0f;
        }
        break;
    }
    case 2:
        mAlpha -= sFadeStep;
        if (mAlpha < 0.0f) {
            mAlpha = 0.0f;
            RPUtlObjBase::Stop();
        }
        break;
    }

    fn_8027BB94(mpLayout, mDistance);
    return 0;
}

int RPBsbFeet2D::VF_0x1C() {
    return 0;
}

void RPBsbFeet2D::Stop() {
    RPUtlObjBase::Stop();
}
