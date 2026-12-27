#ifndef RP_BOX_SOUND_ACTOR_H
#define RP_BOX_SOUND_ACTOR_H
#include <Pack/RPAudio/RPSndObject.h>

class RPBoxSoundActor : public TRPSndAudioActorBaseWithHandles<8, 8> {
public:
    virtual void setActorVolume(f32 volume, int frames);
    virtual void update();
    virtual void stopSound(u32 id, int frames);
    virtual void stopSound(unsigned int id, int frames);
    virtual void stopSound(const char* name, int frames);
    virtual void stopAllSound(int frames);
    enum Pan { Center, Left, Right };

    void Play(u32 id);
    void FadeAll(unsigned int id);
    void HoldVolume(u32 id, f32 strength);
    void Hold(u32 id);
    void PlayPanned(u32 id, Pan pan);
    void HoldScaled(u32 id, Pan pan, f32 strength);
    void PlayScaled(u32 id, Pan pan, f32 strength);
    void PlayFootstep(Pan pan, int surface, f32 strength);
    void HoldPanned(u32 id, Pan pan, f32 strength);
    static void EnableSlowMotion();
    static void DisableSlowMotion();

private:
    typedef nw4r::snd::SoundHandle Handle;
    Handle* FindPlaying(u32 id);
    Handle* FindFree();
    void ApplyRemoteSend(Handle* handle, u32 id);
    void SetVolume(Handle* handle, f32 volume);
    void SetPitch(Handle* handle, f32 pitch);

    virtual void VF_0x38();
    virtual Handle* startSound(u32 id);
    virtual void VF_0x40();
    virtual void VF_0x44();
    virtual Handle* holdSound(u32 id);

    u32 mRemoteFlag; // at 0x88
    int mStep;
    int mLastLeft;
    int mLastRight;
};
#endif
