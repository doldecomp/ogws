#include <Pack/RPSystem.h>

RP_SINGLETON_IMPL_EX(RPSysGameOption);

RPSysGameOption::RPSysGameOption(EGG::Heap* pHeap) : mpParentHeap(pHeap) {
    mNextSceneID = -1;
}

void RPSysGameOption::reset() {
    mNextSceneID = -1;
}

RPSysGameOption::~RPSysGameOption() {}
