#ifndef RP_BSB_TRAINING_BALL_H
#define RP_BSB_TRAINING_BALL_H
#include <Pack/types_pack.h>

#include <egg/math.h>

#include <nw4r/math.h>
class RPSysEffect;
class RPBsbSound3DActor;
struct RPBsbPitchResult {
    RPBsbPitchResult() : time(-1.0f) {
        a.x = a.y = a.z = 0.0f;
        b.x = b.y = b.z = 0.0f;
        c.x = c.y = c.z = 0.0f;
        d.x = d.y = d.z = 0.0f;
        e.x = e.y = e.z = 0.0f;
    }
    EGG::Vector3f a, b, c, d, e;
    f32 time;
    int type;
};

struct RPBsbTrainingBallData {
    void Reset() DECOMP_DONT_INLINE;
    void MarkHit();
    void SetSpin(const nw4r::math::VEC3& normal, f32 scale);
    void Update(f32 step) DECOMP_DONT_INLINE;
    nw4r::math::VEC3 GetVelocity() const DECOMP_DONT_INLINE;
    EGG::Matrix34f transform, previous;
    EGG::Vector3f gravity, velocity, spin, field84, field90, field9C;
    bool held, flagA9;
    bool contact;
    bool landed;
    bool hit;
    bool inPlay;
    f32 slowTime, slowRate;
    f32 distance, time;
    int owner;
};

class RPBsbTrainingBall {
public:
    RPBsbTrainingBall();
    virtual ~RPBsbTrainingBall();
    virtual void Create();
    virtual void Load();
    virtual void Reset();
    virtual void Update(f32 step);
    virtual void Draw();

    void Activate();
    void ApplyPitch(const RPBsbPitchResult&);
    void RandomizeRotation();
    void SetPlayer(int player);
    void PlayGloveCatch();
    void PlayBounce();
    void ShowTrails(bool enable);
    void PlayImpact(int surface);
    u8 unk4[4];
    RPBsbTrainingBallData* data;
    bool unkC;
    bool active;
    bool flagE;
    u8 unkF[5];
    f32 radius;
    nw4r::math::VEC3 scale;
    u8 unk24[0x6c - 0x24];
    RPSysEffect *trail, *ballEffect, *glow;
    f32 lifetime;
    struct Collision {
        EGG::Vector3f normal;
        int type, material;
        bool enabled, flag15;
    };
    Collision* collision;
    void* shadow;
    RPBsbSound3DActor* sound;
    void* unk88;
    int player, unk90;
};

#endif
