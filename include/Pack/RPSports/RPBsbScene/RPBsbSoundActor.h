#ifndef RP_BSB_SOUND_ACTOR_H
#define RP_BSB_SOUND_ACTOR_H
#include <Pack/types_pack.h>
#include <nw4r/snd.h>

// Only the two handle operations used here have known signatures.
class RPBsbSoundActor {
public:
    void PlaySequence(s8 value);
    void UpdateVolume(f32 target);
    nw4r::snd::SoundHandle* Play(int id);

private:
    static const f32 sMaxVolume;
    static const f32 sMinVolume;
    static const f32 sFadeFrames;

    virtual ~RPBsbSoundActor();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28();
    virtual void VF_0x2C();
    virtual void VF_0x30();
    virtual void VF_0x34();
    virtual void VF_0x38();
    virtual nw4r::snd::SoundHandle* StartSound(int id); // at 0x3C
    virtual void VF_0x40();
    virtual void VF_0x44();
    virtual void VF_0x48();
    virtual nw4r::snd::SoundHandle* GetSound(int id); // at 0x4C

    u8 unk_0x4[0x68];
    f32 mTarget;
    f32 mStart;
    int mFrame;
};

#endif
