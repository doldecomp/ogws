#include <Pack/RPSports/RPSportsCommon/RPSportsPadCommand.h>
#include <Pack/RPKernel/RPSysController.h>

RPSportsPadCommand::RPSportsPadCommand(int channel, const u16* sequence)
    : mChannel(channel), mpSequence(sequence), mIndex(0) {}

void RPSportsPadCommand::Update() {
    if (mpSequence[mIndex] == 0) {
        return;
    }

    u32 pressed = RP_GET_CORE_CTRL(mChannel)->getCoreStatus()->getTrigger();
    if (pressed != 0) {
        if (pressed & mpSequence[mIndex]) {
            ++mIndex;
        } else {
            mIndex = 0;
        }
    }
}

bool RPSportsPadCommand::IsComplete() const {
    return mpSequence[mIndex] == 0;
}
