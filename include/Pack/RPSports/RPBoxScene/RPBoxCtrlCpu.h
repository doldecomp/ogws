#ifndef RP_BOX_CTRL_CPU_H
#define RP_BOX_CTRL_CPU_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

struct BoxDirectorPlayer;
struct BoxCpuInput {
    u8 pad[0x10];
    BoxDirectorPlayer* player;
    u8 pad14[0x10];
    u8 hand[2][0x30];
};

struct BoxCpuOpponent {
    int unk0, mode;
    u8 pad8[0xfc - 8];
};

struct BoxCpuPhase {
    int current, next, last, previous;
    f32 frame, oldFrame;
    int count;
    BoxCpuPhase() {
        next = -1;
        current = last = previous = -1;
        frame = oldFrame = 0.0f;
        count = 0;
    }
    void Clear() {
        last = previous = -1;
        frame = oldFrame = 0.0f;
        count = 0;
        current = next = 0;
    }
};

struct BoxCpuMovement : BoxCpuPhase {
    virtual ~BoxCpuMovement();
};

struct BoxCpuAttack : BoxCpuPhase {
    virtual ~BoxCpuAttack();
};

struct BoxCpuProfile {
    u8 values[19];
    void Interpolate(const BoxCpuProfile& a, const BoxCpuProfile& b, f32 t) DECOMP_DONT_INLINE;
};

struct BoxCpuParameters {
    u8 values[3];
};

struct BoxCpuData {
    BoxCpuInput* input;
    void* hands[2];
    BoxCpuOpponent* opponent;
    BoxCpuMovement move;
    BoxCpuAttack attack;
    u8 phase, next, last, previous;
    f32 frame, oldFrame;
    int count;
    const void* table;
    BoxCpuProfile profile;
    BoxCpuParameters parameters;
    f32 timer, rate, delay;
    u16 rank;
    f32 strength, progress, weight;
    bool active, ready;
    f32 unk9C, unkA0, unkA4;
    int hand, otherHand;
    nw4r::math::VEC2 controls[3], targets[3], positions[3];
    nw4r::math::VEC2 direction[2], motion[2], offset[2], velocity[2], limit[2];

    BoxCpuData(BoxCpuInput* owner);
};

class RPBoxCtrlCpu : public BoxCpuData {
public:
    explicit RPBoxCtrlCpu(BoxCpuInput* owner);
    virtual ~RPBoxCtrlCpu();
    void Reset();
    void ResetInput() DECOMP_DONT_INLINE;
    void UpdateProfile() DECOMP_DONT_INLINE;
    void SetMode3();
    void SetMode0();
    void MoveHorizontal(int speed, f32 target, int mode);
    void MoveVertical(int speed, f32 target, int mode);
    void Randomize(f32, f32);
    void RaiseBoth(f32, f32);
    void Circle(f32, f32);
    void RaiseHand(f32, f32);
};
#endif
