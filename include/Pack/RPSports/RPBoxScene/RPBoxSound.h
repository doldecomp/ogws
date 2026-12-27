#ifndef RP_BOX_SOUND_H
#define RP_BOX_SOUND_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

class RPBoxSoundActor;
class RPBoxSound3DActor;
class RPBoxSoundSettings;

class RPBoxSoundData {
protected:
    RPBoxSoundData() : mpSettings(NULL), mpCrowd(NULL) {}
    struct Player {
        RPBoxSound3DActor* spatial[3];
        RPBoxSoundActor* actor;
        nw4r::math::VEC3 position[3];
    };
    RPBoxSoundSettings* mpSettings;
    Player mPlayers[2];
    RPBoxSoundActor* mpCrowd;
    int mMode;
};

class RPBoxSound : private RPBoxSoundData {
public:
    RPBoxSound();
    virtual ~RPBoxSound();
    void Exit();
    void Reset();
    void HoldTraining();
    void PlayMeter(int index);
    void PlayCrowd(int index);
    void HoldCrowd(u8 index, f32 volume);
    void PlayFootstep(int player, int surface, f32 strength);
    void FadeCrowd();
    void SetMode(int mode) { mMode = mode; }
    void StopWave(int frames);
    void StopStream(int frames);
};

#endif
