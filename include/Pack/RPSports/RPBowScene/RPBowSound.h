#ifndef RP_BOW_SOUND_H
#define RP_BOW_SOUND_H
#include <Pack/RPAudio/RPSndObject.h>

class RPBowSound : public TRPSndAudio3DActor<4>,
                   public TRPSndAudioActorBaseWithHandles<4, 4> {
public:
    static void SetMuted(bool muted);
    void PlayDamped(u32 id, int count, f32 strength);
    void PlayEffect(u32 id, int lane, f32 strength);
    void UpdateRoll(u32 id, int lane, f32 strength);
    void PlayFootstep(f32 strength);
    void PlayWall(int lane, f32 strength);
    void PlayPinFloor(int lane, f32 strength);
    void PlayPinPin(int lane, f32 strength, f32);
    void PlayBallPin(int lane, f32 strength, f32);

private:
    // Partial TRPSndObject interface. Only the slots used here are identified.
    virtual void VF_0x40();
    virtual void VF_0x44();
    virtual void VF_0x48();
    virtual void VF_0x4C();
    virtual void VF_0x50();
    virtual void VF_0x54();
    virtual void VF_0x58();
    virtual nw4r::snd::SoundHandle* startSound(u32, u32);
    virtual nw4r::snd::SoundHandle* startSoundByIndex(unsigned int, u32);
    virtual void VF_0x64();
    virtual void VF_0x68();
    virtual void VF_0x6C();
    virtual void VF_0x70();
    virtual void VF_0x74();
    virtual void VF_0x78();
    virtual nw4r::snd::SoundHandle* holdSound(u32, u32);
    virtual nw4r::snd::SoundHandle* holdSoundByIndex(unsigned int, u32);

    bool mFlag;
    u32 mRemoteFlag;
    int mStep;
    int mLastLeft;
    int mLastRight;
};
#endif
