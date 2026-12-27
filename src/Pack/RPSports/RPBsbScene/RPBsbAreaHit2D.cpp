#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit2D.h>

static int sLayoutId = 10;
static f32 sFadeStep = 0.1f;

RPBsbAreaHit2D::RPBsbAreaHit2D()
    : mpLayout(NULL), mState(0), mAlpha(0.0f), mLayoutId(0) {}

RPBsbAreaHit2D::~RPBsbAreaHit2D() {}

void RPBsbAreaHit2D::VF_0xC() {}
void RPBsbAreaHit2D::VF_0x10() {}

void RPBsbAreaHit2D::Reset() {
    mState = 0;
    mLayoutId = 0;
    mAlpha = 0.0f;
}

void RPBsbAreaHit2D::Show() {
    Reset();
    if (!IsActive()) {
        mLayoutId = sLayoutId;
        Start(0x4000, 0);
    }
}

void RPBsbAreaHit2D::HideBall(int index) {
    mpLayout->HideBall(index);
}

void RPBsbAreaHit2D::PlayHit(int index, RPBsbLytAreaHit::HitScore score) {
    mpLayout->PlayHit(index, score);
}

void RPBsbAreaHit2D::BeginFade() {
    mState = 2;
}

int RPBsbAreaHit2D::Update() {
    switch (mState) {
    case 0:
        mpLayout->Show();
        ++mState;
        break;
    case 2:
        mpLayout->Hide();
        mAlpha = 1.0f;
        ++mState;
        break;
    case 3:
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

int RPBsbAreaHit2D::VF_0x1C() {
    return 0;
}

void RPBsbAreaHit2D::Stop() {
    RPUtlObjBase::Stop();
}
