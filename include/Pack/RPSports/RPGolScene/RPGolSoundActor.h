#ifndef RP_GOL_SOUND_ACTOR_H
#define RP_GOL_SOUND_ACTOR_H
#include <Pack/RPAudio/RPSndObject.h>

class RPGolSoundActor : public TRPSndAudioActorBaseWithHandles<5, 5> {
public:
    RPGolSoundActor() : TRPSndAudioActorBaseWithHandles<5, 5>(1) {}
    virtual ~RPGolSoundActor();
    virtual void stopSound(u32, int);
    virtual void stopSound(unsigned int, int);
    virtual void stopSound(const char*, int);
    virtual void stopAllSound(int);
    virtual void setActorVolume(f32, int);
    virtual void update();
    virtual void VF_0x38();
    virtual void VF_0x3C();
    virtual void VF_0x40();
    virtual void VF_0x44();
    virtual void VF_0x48();
    virtual void Play(u32 id);
    virtual void VF_0x50();
    virtual void HoldRemote(u32 id, u32 flags);

    void SetRemote(int channel) { remoteFlag = 1 << channel; }
    u32 remoteFlag;
};
#endif
