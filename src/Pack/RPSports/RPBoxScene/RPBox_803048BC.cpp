#include <Pack/RPSports/RPBoxScene/RPBoxBoxerMatrix.h>

RPBoxBoxerMatrix::RPBoxBoxerMatrix() {}

void RPBoxBoxerMatrix::Reset() {
    nw4r::math::MTX34Identity(&mMatrix);
}

void RPBoxBoxerMatrix::Update(RPBoxBoxer*) {}
