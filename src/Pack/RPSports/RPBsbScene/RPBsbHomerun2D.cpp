#include <Pack/RPSports/RPBsbScene/RPBsbHomerun2D.h>

extern "C" void fn_8027C034(void*);
extern "C" void fn_8027C028(void*);
extern "C" void fn_8027BF9C(void*, int);
extern "C" void fn_8027BF34(void*, int);
extern "C" void fn_8027C000(void*, int);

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
        fn_8027C000(mpLayout, value);
    }
}

void RPBsbHomerun2D::VF_80274A24(int side, int value) {
    if (mLayoutId == sLayoutId) {
        if (side == 0) {
            fn_8027BF9C(mpLayout, value);
        } else {
            fn_8027BF34(mpLayout, value);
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
            fn_8027C034(mpLayout);
        }
        ++mState;
        break;
    case 2:
        if (mLayoutId == sLayoutId) {
            fn_8027C028(mpLayout);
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
