#ifndef RP_BOX_CONTEXT_H
#define RP_BOX_CONTEXT_H
#include <Pack/types_pack.h>
#include <Pack/RPSports/RPBoxScene/RPBoxObjManager.h>
#include <nw4r/math.h>

struct BoxState {
    u8 pad[0xC];
    f32 frameRate;
    u8 pad10[0xC];
    int mode;
};

struct BoxRules {
    u8 pad[0x44];
    u32 audienceFlags;
    u8 pad48[2];
    u16 flags;
};

class RPBoxSlowManager;
struct BoxCameraAnchor {
    u8 pad[0x68];
    nw4r::math::VEC3 position;
};

struct BoxDirectorAction {
    u8 pad[0x108];
    nw4r::math::MTX34 matrix;
    u8 pad138[8];
    BoxCameraAnchor* anchor;
    u8 pad144[4];
    nw4r::math::MTX34 local;
    u8 pad178[0x3E4 - 0x178];
    int type;
    u8 pad3E8[0x498 - 0x3E8];
    nw4r::math::VEC3 handAxis;
};

struct BoxMovement {
    u8 pad[0x38];
    f32 turn;
};

struct BoxPostureInput {
    u8 pad[0x1C];
    f32 weight;
};

class RPBoxGlove;
class RPBoxPosture;
struct BoxDirectorPlayer {
    u8 pad[0xC];
    u16 flags;
    u8 padE[6];
    int player;
    u8 pad18[2];
    s8 view, shadowView;
    bool controlled;
    u8 pad1D;
    u16 mask;
    u8 pad20[0x34];
    int next;
    u8 pad58[0xB4 - 0x58];
    BoxTarget* target;
    RPBoxGlove* model;
    u8 padBC[8];
    RPBoxPosture* posture;
    u8 padC8[4];
    BoxMovement* movement;
    u8 padD0[8];
    BoxPostureInput* postureInput;
    u8 padDC[4];
    BoxDirectorAction* head;
    BoxDirectorAction* body;
    BoxDirectorAction* actions[2];
    u8 padF0[0xC];
    BoxDirectorPlayer* opponent;
    RPBoxSandbag* bag;
    RPBoxBallManager* balls;
    u8 pad108[0x10];
    f32 motionWeight;
    nw4r::math::MTX34 matrix;
    nw4r::math::MTX34 localMatrix;
    u8 pad17C[0x3C4 - 0x17C];
    f32 movementSpeed;
    u8 pad3C8[0xC];
    int index;
};

typedef RPBoxObjManager BoxDirectorRoster;

struct BoxMatch {
    int mode;
    u8 phase;
    u8 next;
    u8 last;
    u8 previous;
    f32 frame;
    f32 priorFrame;
    int counter;
    const void* phaseTable;
    u8 subphase;
    u8 subnext;
    u8 sublast;
    u8 subprevious;
    f32 subframe;
    f32 subpriorFrame;
    int subcounter;
    const void* subphaseTable;
    f32 timerA;
    f32 timerB;
    u8 pad34[2];
    u16 flags;
    int result;
    int roundResult[12];
    f32 scores[2][12];
    u8 round;
    s8 lastRound;
    f32 roundTime;
    u8 decidingRound;
    u8 padD5[5];
    u16 countA, countB;
    u8 padDE[2];
    int unkE0, unkE4, unkE8;
    bool IsDefeatChampion(int player) const;
    bool CheckStatus() const;
};

class RPSportsCpuData;

class RPBoxSound;
struct BoxCameraChanger {
    int mode;
    int type;
    u8 pad[0x70 - 8];
};

struct BoxContext {
    u8 pad[0x68];
    void* skill;
    u8 pad6C[0x90 - 0x6C];
    RPSportsCpuData* cpuData;
    u8 pad94[8];
    BoxDirectorRoster* roster;
    BoxCameraChanger* cameraChanger;
    RPBoxSound* sound;
    RPBoxSlowManager* slow;
    BoxMatch* match;
    BoxState* state;
    BoxRules* rules;
};

extern BoxContext* lbl_804BF958;

#endif
