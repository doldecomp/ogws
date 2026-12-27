#ifndef RP_SPORTS_PAD_COMMAND_H
#define RP_SPORTS_PAD_COMMAND_H
#include <Pack/types_pack.h>

class RPSportsPadCommand {
public:
    RPSportsPadCommand(int channel, const u16* sequence);
    void Update();
    bool IsComplete() const;

private:
    int mChannel;
    const u16* mpSequence; // Zero terminates the sequence
    int mIndex;
};

#endif
