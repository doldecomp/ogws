#include <Pack/RPSports/RPTnsScene/RPTnsUiBase.h>

RPTnsUiBase::RPTnsUiBase() {}

void RPTnsUiBase::OnCreate() {}

void RPTnsUiBase::Create() {
    OnCreate();
}

void RPTnsUiBase::OnReset() {}

void RPTnsUiBase::Reset() {
    mIsVisible = TRUE;
    OnReset();
}

void RPTnsUiBase::OnCalculate() {}

void RPTnsUiBase::Calculate() {
    if (mIsVisible) {
        OnCalculate();
    }
}

void RPTnsUiBase::OnDraw() {}

void RPTnsUiBase::Draw() {
    if (mIsVisible) {
        OnDraw();
    }
}

void RPTnsUiBase::OnPause() {}

void RPTnsUiBase::Pause() {
    if (mIsVisible) {
        OnPause();
    }
}
