#ifndef RP_SPORTS_BSB_REMOTE_H
#define RP_SPORTS_BSB_REMOTE_H
#include <Pack/types_pack.h>

#include <egg/core/eggController.h>

class RPBsbAccAnalyzer;

class RPBsbRemote {
public:
    RPBsbRemote();
    virtual ~RPBsbRemote();

    void SetChannel(s32 channel) { mChannel = channel; }
    void Reset();
    void Update();
    u32 GetHold() const;
    u32 GetTrigger() const;
    EGG::Vector3f GetAccel(int index) const;
    void Rumble(int frames);

private:
    friend class RPBsbTrainingInput;
    int mChannel;                  // at 0x4
    RPBsbAccAnalyzer* mpAnalyzer;  // at 0x8
    s32 mReadLength;               // at 0xC
};

#endif
