#ifndef RP_GOL_PLAYER_H
#define RP_GOL_PLAYER_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <nw4r/math.h>

namespace EGG { class CoreController; struct ResTIMG; }
class RPGolAvatar;
class RPGolSoundActor;

struct RPGolShotData {
    u8 pad[0xC];
    f32 power;
    u8 pad10[0x194];
    int state;
    u8 pad1A8[0x18];
    RPGolShotData();
};

struct RPGolPlayer : public RP_DEBUG_STUB_1 {
    RPGolPlayer();
    virtual ~RPGolPlayer();
    EGG::CoreController* GetController() const;
    void LoadAvatar(int player);
    bool SetReady(bool ready);
    void ResetAvatar();
    void EndShot();
    void QueueReaction(int index);
    void DelayReaction(int index);
    void PlayReactionNow(int index);
    void PlayReaction(int index) DECOMP_DONT_INLINE;
    void PlayQueuedReactions();
    void PlayDelayedReactions();
    void UpdateModels();
    void UpdateSwingPose();
    void StartShot();
    bool CanAim() const;
    void UpdateSwing();
    f32 GetDistance() const;
    f32 GetHorizontalDistance() const;
    bool ReachedStrokeLimit() const;
    void Finish();
    void GiveUp();
    void CancelSwing();
    void ResetInput(bool enabled);

    int reactions[8];
    u8 pad24[4];
    RPGolAvatar* avatar;
    EGG::ResTIMG* icon;
    u8 pad30[4];
    bool unk34;
    bool unk35;
    u8 unk36;
    bool finished;
    bool mUnk38;
    u8 pad39[3];
    f32 heading;
    nw4r::math::VEC2 aim;
    u8 pad48[0xC];
    Vec position;
    Vec lastPosition;
    u16 surface;
    u16 lastSurface;
    u8 pad70[4];
    f32 mUnk74;
    int strokes;
    int limit;
    bool useModelA;
    u8 pad81[3];
    int controller;
    u8 pad88[4];
    RPGolShotData* shot;
    f32 swingFrame;
    u8 pad94[0x2C];
    f32 tilt;
    RPGolSoundActor* sound;
    bool unkC8;

    bool AtLimit() const { return limit == strokes + 2; }
};

#endif
