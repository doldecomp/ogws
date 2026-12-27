#include <Pack/RPSports/RPBoxScene/RPBoxMtxBlend.h>

extern f32 lbl_804BDC30;

RPBoxMtxBlend::RPBoxMtxBlend(int mode) : mMode(mode) {}

void RPBoxMtxBlend::fn_802F5748() {}

void RPBoxMtxBlend::Reset() {
    mWeight = 0.0f;
}

void RPBoxMtxBlend::Advance(f32 rate) {
    mWeight += rate * lbl_804BDC30;
    switch (mMode) {
    case Clamp:
        if (mWeight > 1.0f) {
            mWeight = 1.0f;
        } else if (mWeight < 0.0f) {
            mWeight = 0.0f;
        }
        break;
    case Loop:
        while (mWeight > 1.0f) {
            mWeight -= 1.0f;
        }
        while (mWeight < 0.0f) {
            mWeight += 1.0f;
        }
        break;
    }
}
