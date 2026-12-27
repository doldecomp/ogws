#include <Pack/RPSports/RPSportsCommon/RPSportsBuildTimeViewer.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPadCommand.h>
#include <egg/core.h>

namespace {
const u16 sSequence[] = {
    EGG::cCORE_BUTTON_A,    EGG::cCORE_BUTTON_UP, EGG::cCORE_BUTTON_2,
    EGG::cCORE_BUTTON_DOWN, EGG::cCORE_BUTTON_B,  EGG::cCORE_BUTTON_1,
    EGG::cCORE_BUTTON_1,    EGG::cCORE_BUTTON_B,  EGG::cCORE_BUTTON_LEFT,
    EGG::cCORE_BUTTON_A,    EGG::cCORE_BUTTON_RIGHT, 0
};
}

RPSportsBuildTimeViewer::RPSportsBuildTimeViewer()
    : mpCommand(new RPSportsPadCommand(0, sSequence)) {}

RPSportsBuildTimeViewer::~RPSportsBuildTimeViewer() {}

bool RPSportsBuildTimeViewer::IsVisible() const {
    return mpCommand->IsComplete();
}

void RPSportsBuildTimeViewer::Update() {
    mpCommand->Update();
}
