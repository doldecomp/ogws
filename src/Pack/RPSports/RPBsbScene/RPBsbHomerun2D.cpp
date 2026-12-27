#include <Pack/RPSports/RPBsbScene/RPBsbHomerun2D.h>
#include <Pack/RPSports/RPBsbScene/RPBsbLytHomerun.h>

static int sLayoutId = 10;
static f32 sFadeStep = 0.1f;

RPBsbHomerun2D::RPBsbHomerun2D()
    : mpLayout(NULL), mState(0), mAlpha(0.0f), mLayoutId(0) {}

RPBsbHomerun2D::~RPBsbHomerun2D() {}

void RPBsbHomerun2D::VF_0xC() {}
void RPBsbHomerun2D::VF_0x10() {}

void RPBsbHomerun2D::Reset() {
    mState = 0;
    mLayoutId = 0;
    mAlpha = 0.0f;
}

void RPBsbHomerun2D::Show(int id) {
    Reset();
    if (!IsActive()) {
        mLayoutId = id;
        Start(0x4000, 0);
    }
}

void RPBsbHomerun2D::VF_80274A58(int value) {
    if (mLayoutId == sLayoutId) {
        mpLayout->HideBall(value);
    }
}

void RPBsbHomerun2D::VF_80274A24(int side, int value) {
    if (mLayoutId == sLayoutId) {
        if (side == 0) {
            mpLayout->PlayHit(value);
        } else {
            mpLayout->PlayBigHit(value);
        }
    }
}

void RPBsbHomerun2D::BeginFade() {
    mState = 2;
}

int RPBsbHomerun2D::Update() {
    switch (mState) {
    case 0:
        if (mLayoutId == sLayoutId) {
            mpLayout->Show();
        }
        ++mState;
        break;
    case 2:
        if (mLayoutId == sLayoutId) {
            mpLayout->Hide();
        }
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

int RPBsbHomerun2D::VF_0x1C() {
    return 0;
}

void RPBsbHomerun2D::Stop() {
    RPUtlObjBase::Stop();
}
