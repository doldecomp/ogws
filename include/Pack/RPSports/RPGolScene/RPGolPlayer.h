#ifndef RP_GOL_PLAYER_H
#define RP_GOL_PLAYER_H
#include <Pack/RPSports/RPGolScene/RPGolSwing.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <nw4r/math.h>

namespace EGG { class CoreController; struct ResTIMG; }
class RPGolAvatar;
class RPGolBall;
class RPGolSoundActor;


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
    f32 StartShot();
    bool CanAim() const;
    void UpdateSwing();
    f32 GetDistance() const;
    f32 GetHorizontalDistance() const;
    bool ReachedStrokeLimit() const;
    void Finish();
    void GiveUp();
    void CancelSwing();
    void ResetInput(bool enabled);
    void StartHole(int player);
    void ResetPutt(bool retry, bool straight);
    void PrepareShot(bool resume) DECOMP_DONT_INLINE;
    void UpdateStance(bool reset) DECOMP_DONT_INLINE;
    void UpdateAvatar();
    void AdjustAim(bool left, bool right);
    bool CheckSwing();
    void PlayAmbient() DECOMP_DONT_INLINE;
    void AimAtCup(bool straight);
    void UpdateRight();
    bool IsGreen() const;

    int reactions[8];
    int result;
    RPGolAvatar* avatar;
    EGG::ResTIMG* icon;
    f32 blend;
    bool unk34;
    bool unk35;
    u8 unk36;
    bool finished;
    bool mUnk38;
    u8 pad39[3];
    f32 heading;
    nw4r::math::VEC2 aim;
    nw4r::math::VEC2 rightAxis;
    f32 aimSpeed;
    Vec position;
    Vec lastPosition;
    u16 surface;
    u16 lastSurface;
    int trees;
    f32 mUnk74;
    int strokes;
    int limit;
    bool useModelA;
    u8 pad81[3];
    int controller;
    RPGolBall* ball;
    RPGolShotData* shot;
    f32 swingFrame;
    nw4r::math::VEC3 translation;
    Quaternion rotation, jointRotation;
    f32 tilt;
    RPGolSoundActor* sound;
    bool unkC8;

    bool AtLimit() const { return limit == strokes + 2; }
};

#endif
