#ifndef RP_BOX_SOUND_3D_ACTOR_H
#define RP_BOX_SOUND_3D_ACTOR_H
#include <Pack/types_pack.h>
#include <Pack/RPAudio/RPSndObject.h>

class RPBoxSound3DActor : public TRPSndAudio3DActor<4>,
                          public TRPSndAudioActorBaseWithHandles<4, 8> {
public:
    void Play(u32 id);
    void HoldScaled(u32 id, f32 strength);
    void PlayScaled(u32 id, f32 strength);
    void PlayFootstep(int surface, f32 strength);
    void PlayImpact(u32 id, f32 strength);
    void HoldImpact(u32 id, f32 strength);
    static void EnableSlowMotion();
    static void DisableSlowMotion();

private:
    typedef nw4r::snd::SoundHandle Handle;
    Handle* FindPlaying(u32 id);
    Handle* FindFree();
    Handle* FindReplacement(u32 id, const nw4r::snd::SoundArchive& archive);
    void ApplyRemoteSend(Handle* handle, u32 id);

    // Partial TRPSndObject interface. Only the slots used here are identified.
    virtual ~RPBoxSound3DActor() {}
    virtual const nw4r::math::VEC3* get3DPosition(int index);
    virtual void set3DPosition(const nw4r::math::VEC3& pos);
    virtual void update();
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

    virtual void VF_0x80();
    virtual void VF_0x84();
    virtual void VF_0x88();
    virtual void VF_0x8C();
    virtual void VF_0x90();
    virtual void VF_0x94();
    virtual void VF_0x98();
    virtual void VF_0x9C();
    virtual void VF_0xA0();
public:
    virtual void stopSound(u32 id, int frames);
    virtual void stopSound(unsigned int id, int frames);
    virtual void stopSound(const char* name, int frames);
    virtual void stopAllSound(int frames);
private:
    virtual void setActorVolume(f32 volume, int frames);
    virtual f32 getOuterVolume();
    virtual void StartHandle(Handle*, u32, u32);
    virtual void HoldHandle(Handle*, u32, u32);

    bool mAllowOverlap; // at 0x8C
    u32 mRemoteFlag;
    int mStep;
    int mLastLeft;
    int mLastRight;
};
#endif
