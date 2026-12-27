#ifndef RP_BOX_CONTEXT_H
#define RP_BOX_CONTEXT_H
#include <Pack/types_pack.h>

struct BoxState {
    u8 pad[0x1C];
    int mode;
};

struct BoxRules {
    u8 pad[0x4A];
    u16 flags;
};

class RPBoxSlowManager;
struct BoxDirectorRoster;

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
