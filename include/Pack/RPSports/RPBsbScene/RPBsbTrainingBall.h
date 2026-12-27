#ifndef RP_BSB_TRAINING_BALL_H
#define RP_BSB_TRAINING_BALL_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

struct RPBsbTrainingBallData {
    u8 unk0[0xAA];
    bool contact;
    bool landed;
    bool hit;
    bool inPlay;
    u8 unkAE[0xB8 - 0xAE];
    f32 distance;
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

    u8 unk4[4];
    RPBsbTrainingBallData* data;
    bool unkC;
    bool active;
    u8 unkE[0x18 - 0xE];
    nw4r::math::VEC3 scale;
    u8 unk24[0x78 - 0x24];
    f32 lifetime;
    struct Collision {
        u8 unk0[0xC];
        int type;
    };
    Collision* collision;
    u8 unk80[0x94 - 0x80];
};

#endif
