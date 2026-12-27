#include <Pack/RPSports/RPBsbScene/RPBsbBatterManager.h>

#include <egg/math/eggMatrix.h>

class RPBsbAvatar {
public:
    u8 unk_0x0[0x7C];
    EGG::Matrix34f mTransform;
};

extern "C" void fn_802589C0(RPBsbAvatar*, int);
extern "C" void fn_802573EC(nw4r::math::VEC3*, RPBsbField*, int);
extern "C" void fn_801BEB18(EGG::Matrix34f*);

// The original translation unit registers an empty startup callback.
extern "C" void fn_8028A2E4() {}

#pragma push
#pragma force_active on
DECL_SECTION(".ctors")
void (*gBatterManagerInit)() = fn_8028A2E4;
#pragma pop

RPBsbBatterManager::RPBsbBatterManager()
    : mState(0), mTeam(0), mUnkC(0.0f), mpField(NULL) {
    for (int i = 0; i < NUM_BATTERS; ++i) {
        mpBatters[i] = NULL;
    }
    mOrder[0] = mOrder[1] = -1;
}

RPBsbBatterManager::~RPBsbBatterManager() {}

void RPBsbBatterManager::SetField(RPBsbField* pField) {
    mpField = pField;
}

void RPBsbBatterManager::SetBatter(int, int index, RPBsbAvatar* pBatter) {
    mpBatters[index] = pBatter;
}

void RPBsbBatterManager::Reset() {
    mState = 0;
    mOrder[0] = mOrder[1] = -1;
}

void RPBsbBatterManager::VF_0xC() {}

void RPBsbBatterManager::VF_0x10() {}

void RPBsbBatterManager::Advance() {
    ++mOrder[mTeam];
    if (mOrder[mTeam] >= NUM_BATTERS) {
        mOrder[mTeam] = 0;
    }
}

RPBsbAvatar* RPBsbBatterManager::GetCurrent() const {
    return mpBatters[mOrder[mTeam]];
}

RPBsbAvatar* RPBsbBatterManager::GetFirst() const {
    return mpBatters[0];
}

void RPBsbBatterManager::UpdateTransform() {
    nw4r::math::VEC3 pos;
    fn_802573EC(&pos, mpField, mTeam);
    EGG::Matrix34f mtx;
    fn_801BEB18(&mtx);
    mtx._03 = pos.x;
    mtx._13 = pos.y;
    mtx._23 = pos.z;
    for (int i = 0; i < NUM_BATTERS; ++i) {
        mpBatters[i]->mTransform = mtx;
    }
}

void RPBsbBatterManager::SetBatterValue(int value) {
    for (int i = 0; i < NUM_BATTERS; ++i) {
        fn_802589C0(mpBatters[i], value);
    }
}
