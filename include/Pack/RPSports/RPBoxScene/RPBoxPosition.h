#ifndef RP_BOX_POSITION_H
#define RP_BOX_POSITION_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

struct BoxDirectorPlayer;

struct BoxPositionData {
    struct Pose {
        Vec position;
        f32 yaw;
    };
    struct Pair {
        Vec center;
        f32 distance, yaw;
        f32 angles[2];
    };
    struct Player {
        Mtx matrix;
        BoxDirectorPlayer* player;
        Pose pose;
        bool selected;
    };
    Player players[2];
    f32 turnScale, turnRate, moveScale, moveRate, radius;
    f32 turnStep, moveStep, distanceStep;
    Pair normal, opening, result;
    Pose winner, loser;
    Pose training[2][3];
    u16 delay, duration;
    Pair current;
    nw4r::math::VEC3 direction;
    f32 speed, turnProgress, moveProgress, distanceProgress, weight;
    u32 flags, previousFlags;
};

class RPBoxPosition : private BoxPositionData {
public:
    RPBoxPosition();
    virtual ~RPBoxPosition();
    void Reset();
    void Update();
    void BeginIntro();
    void UpdateIntro();
    void UpdateMovement();
    void Unk8098();
    void BeginOpening();
    void BeginResult();
    void SelectPlayer(s8 player);
    void BeginTraining();
    void Unk7B90();
    void Unk7B8C();
    void Unk7B88();

private:
    void Move() DECOMP_DONT_INLINE;
    void Restart() {
        turnProgress = 0;
        moveProgress = 0;
        distanceProgress = 0;
        flags |= 8;
    }
};
#endif
