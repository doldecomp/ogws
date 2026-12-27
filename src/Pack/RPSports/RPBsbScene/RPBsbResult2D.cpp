#include <Pack/RPSports/RPBsbScene/RPBsbResult2D.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPUtility/RPUtlLayoutSimpleBase.h>

// Partial layout until RPUtlLayoutSimpleInOut is available.
class RPBsbSimpleResultLayout : public RPUtlLayoutSimpleBase {
public:
    u8 unk_0x8[0xAD - 0x8];
    bool mFinished;
};

extern "C" void fn_8027B300(RPUtlLayoutSimpleBase*);
extern "C" void fn_8027B2D4(RPUtlLayoutSimpleBase*);
extern "C" bool fn_8027B6CC(RPUtlLayoutSimpleBase*);
extern "C" void fn_801C33F0(RPBsbSimpleResultLayout*, int);
extern "C" void fn_801C3374(RPBsbSimpleResultLayout*);
extern "C" u8 lbl_804A4830[0x18];

static f32 sDelay = 50.0f;
static f32 sStep = 1.0f;

RPBsbResult2D::RPBsbResult2D()
    : mpResult(NULL), mpSimpleResult(NULL), mState(0), mTimer(0.0f),
      mUnk24(0), mUnk28(0), mUnk2C(0) {}

RPBsbResult2D::~RPBsbResult2D() {}

void RPBsbResult2D::VF_0xC() {}
void RPBsbResult2D::VF_0x10() {}

void RPBsbResult2D::Reset() {
    mState = 0;
    mTimer = 0.0f;
    mUnk24 = 0;
    mUnk28 = 0;
    mUnk2C = 0;
}

int RPBsbResult2D::Update() {
    if (mpResult != NULL) {
        switch (mState) {
        case 0:
            mTimer += sStep;
            if (mTimer > sDelay) {
                fn_8027B300(mpResult);
                ++mState;
            }
            break;
        case 2:
            fn_8027B2D4(mpResult);
            ++mState;
            break;
        case 3:
            if (fn_8027B6CC(mpResult)) {
                RPUtlObjBase::Stop();
            }
            break;
        }
        mpResult->Calculate();
    } else if (mpSimpleResult != NULL) {
        switch (mState) {
        case 0:
            mTimer += sStep;
            if (mTimer > sDelay) {
                fn_801C33F0(mpSimpleResult, 0);
                ++mState;
            }
            break;
        case 2:
            fn_801C3374(mpSimpleResult);
            ++mState;
            break;
        case 3:
            if (mpSimpleResult->mFinished) {
                RPUtlObjBase::Stop();
            }
            break;
        }
        mpSimpleResult->Calculate();
    }

    return 0;
}

int RPBsbResult2D::VF_0x1C() {
    if (lbl_804A4830[0x14] == RPGrpRenderer::sCurrentViewNo &&
        RPGrpRenderer::sRenderPass == RPGrpRenderer::RENDERPASS_DRAW2D) {
        if (mpResult != NULL) {
            mpResult->Draw();
        } else if (mpSimpleResult != NULL) {
            mpSimpleResult->Draw();
        }
    }
    return 0;
}

void RPBsbResult2D::Stop() {
    RPUtlObjBase::Stop();
}
