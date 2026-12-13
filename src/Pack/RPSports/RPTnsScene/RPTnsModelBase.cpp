#include <Pack/RPSports/RPTnsScene/RPTnsModelBase.h>

RPTnsModelBase::RPTnsModelBase() : mIsActive(FALSE) {}

void RPTnsModelBase::OnReset() {}

void RPTnsModelBase::Reset() {
    OnReset();
}
