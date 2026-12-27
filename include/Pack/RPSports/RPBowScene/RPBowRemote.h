#ifndef RP_BOW_REMOTE_H
#define RP_BOW_REMOTE_H
#include <Pack/RPKernel/RPSysController.h>

class RPBowRemote {
public:
    RPBowRemote();
    void Init(int player);
    void ReadDirections();
    void RefreshChannel();
    u32 ChannelMask() const;
    bool PressedA() const;
    bool ActivePressedA() const;
    void ClearPlayerFlag();
    bool Confirm() const;
    void WaitForBRelease();
    bool HeldB();
    bool PressedB() const;
    bool PressedOneOrTwo() const;
    bool HeldUp() const;
    bool PressedUp() const;
    bool HeldDown() const;
    bool HeldLeft() const;
    bool HeldRight() const;
    void SetAccParam(f32 radius, f32 sensitivity);
    int ReadLength() const;
    EGG::Vector3f Acceleration(int sample) const;
    void Rumble(f32 power, int frames);

private:
    int mPlayer;
    int mChannel;
    bool mEnabled;
    bool mBReady;
    int mDirections[4];
};
#endif
