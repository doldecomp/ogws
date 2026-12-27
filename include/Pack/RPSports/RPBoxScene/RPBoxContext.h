#ifndef RP_BOX_CONTEXT_H
#define RP_BOX_CONTEXT_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

struct BoxState {
    u8 pad[0x1C];
    int mode;
};

struct BoxRules {
    u8 pad[0x4A];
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
    u8 pad144[0x3E4 - 0x144];
    int type;
};

struct BoxDirectorPlayer {
    u8 pad[0xC];
    u16 flags;
    u8 padE[0xB8 - 0xE];
    void* model;
    u8 padBC[0xE0 - 0xBC];
    BoxDirectorAction* head;
    BoxDirectorAction* body;
    BoxDirectorAction* actions[2];
    u8 padF0[0x11C - 0xF0];
    nw4r::math::MTX34 matrix;
    u8 pad14C[0x3D4 - 0x14C];
    int index;
};

struct BoxDirectorRoster {
    u8 pad[0x414];
    BoxDirectorPlayer* players[2];
    BoxDirectorPlayer* Get(u8 i) const { return players[i]; }
};

struct BoxContext {
    u8 pad[0x9C];
    BoxDirectorRoster* roster;
    u8 padA0[8];
    RPBoxSlowManager* slow;
    u8 padAC[4];
    BoxState* state;
    BoxRules* rules;
};

extern BoxContext* lbl_804BF958;

#endif
