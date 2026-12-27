#ifndef RP_BSB_SOUND_3D_ACTOR_H
#define RP_BSB_SOUND_3D_ACTOR_H
#include <Pack/types_pack.h>
#include <Pack/RPAudio/RPSndObject.h>

class RPBsbSound3DActor : public TRPSndAudio3DActor<4>,
                          public TRPSndAudioActorBaseWithHandles<4, 4> {
public:
    void PlayBounce(int surface, f32 strength);
    void UpdateRoll(u32 id, f32 strength);
    void PlayCatch(u32 id, u32 remoteFlag, f32 strength);
    void PlayHit(u32 id, u32 remoteFlag, f32 strength);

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

    bool mFlag;
    u32 mRemoteFlag;
};
#endif
