#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit2D.h>

extern "C" void fn_80283AD8(void*);
extern "C" void fn_80283ACC(void*);
extern "C" void fn_802839F4(void*);
extern "C" void fn_80283AA4(void*);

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

void RPBsbAreaHit2D::VF_80283EAC() {
    fn_80283AA4(mpLayout);
}

void RPBsbAreaHit2D::VF_80283EA4() {
    fn_802839F4(mpLayout);
}

void RPBsbAreaHit2D::BeginFade() {
    mState = 2;
}

int RPBsbAreaHit2D::Update() {
    switch (mState) {
    case 0:
        fn_80283AD8(mpLayout);
        ++mState;
        break;
    case 2:
        fn_80283ACC(mpLayout);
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
