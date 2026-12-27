#include <Pack/RPSports/RPBoxScene/RPBoxDirector.h>
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSlowManager.h>

struct BoxDirectorAction {
    u8 pad[0x3E4];
    int type;
};

struct BoxDirectorPlayer {
    u8 pad[0xC];
    u16 flags;
    u8 padE[0xE8 - 0xE];
    BoxDirectorAction* actions[2];
    u8 padF0[0x3D4 - 0xF0];
    int index;
};

struct BoxDirectorRoster {
    u8 pad[0x414];
    BoxDirectorPlayer* players[2];
    BoxDirectorPlayer* Get(u8 i) const { return players[i]; }
};

extern "C" bool fn_802D98BC(BoxDirectorPlayer* player, int event);

const RPBoxDirector::Handler RPBoxDirector::sHandlers[] = {
    &RPBoxDirector::Idle, &RPBoxDirector::StartSequence,
    &RPBoxDirector::FinishSequence, &RPBoxDirector::OnEvent20,
    &RPBoxDirector::OnEvent25, &RPBoxDirector::OnEvent4,
    &RPBoxDirector::OnEvent21, &RPBoxDirector::OnEvent26,
    &RPBoxDirector::SlowHold, &RPBoxDirector::OnEvent23,
};

RPBoxDirector::~RPBoxDirector() {}

RPBoxDirector::RPBoxDirector() {
    ResetState();
    mOptions = 8;
}

void RPBoxDirector::Reset() {
    ResetState();
    current = next = 0;
    mFlags = 0;
    mEvents = Events();
}

void RPBoxDirector::Calculate() {
    mFlags &= ~0x18;
    ReadEvents();
    mProgress = 1.0f;
    Step();
    (this->*sHandlers[Current()])(Frame());

    if (HasFlag(0x20)) {
        mFlags |= 0x40;
    } else {
        mFlags &= ~0x40;
    }
    if (HasFlag(1)) {
        mFlags |= 2;
    } else {
        mFlags &= ~2;
    }
    mFlags &= ~0x2A5;
    if (current == 9 || current == 5) {
        mFlags |= 0x100;
    } else {
        mFlags &= ~0x100;
    }
}

static inline bool ReadEvent(BoxDirectorPlayer* player, int event, u8& mask, u8 i) {
    if (fn_802D98BC(player, event)) {
        mask |= 1 << i;
        return true;
    } else {
        mask &= ~(1 << i);
        return false;
    }
}

void RPBoxDirector::ReadEvents() {
    status = 0;
    for (int i = 0; i < 2; ++i) {
        BoxDirectorRoster* roster = lbl_804BF958->roster;
        BoxDirectorPlayer* player = roster->Get(i);
        BoxDirectorPlayer* opponent = roster->Get(i == 0 ? 1 : 0);
        if (!(player->flags & 1)) {
            continue;
        }

        ReadEvent(player, 0, mEvents.e0, i);
        if (ReadEvent(player, 16, mEvents.e16, i)) {
            mEvents.frames = 0;
        }
        ReadEvent(player, 20, mEvents.e20, i);
        ReadEvent(player, 21, mEvents.e21, i);
        ReadEvent(player, 24, mEvents.e24, i);
        if (ReadEvent(player, 13, mEvents.e13, i)) {
            mEvents.opponentType = opponent->actions[opponent->index]->type;
        }
        ReadEvent(player, 8, mEvents.e8, i);
        ReadEvent(player, 7, mEvents.e7, i);
        if (fn_802D98BC(player, 7)) {
            ++mEvents.count7;
        }
        ReadEvent(player, 9, mEvents.e9, i);
        ReadEvent(player, 2, mEvents.e2, i);
        ReadEvent(player, 4, mEvents.e4, i);
        ReadEvent(player, 26, mEvents.e26, i);
        ReadEvent(player, 30, mEvents.e30, i);
        ReadEvent(player, 22, mEvents.e22, i);
        ReadEvent(player, 23, mEvents.e23, i);
        ReadEvent(player, 25, mEvents.e25, i);
        ReadEvent(player, 27, mEvents.e27, i);
    }
    if (mEvents.e26) {
        mEvents.last26 = mEvents.e26;
    }
    if (current == 0) {
        if (mFlags & 1) {
            if (!mEvents.e16) {
                mEvents.frames = 0;
            } else {
                ++mEvents.frames;
            }
        } else {
            mEvents.frames = 0;
        }
    } else {
        mEvents.frames = 0;
    }
}

void RPBoxDirector::Idle(f32 time) {
    if ((mOptions & 0x10) && mEvents.e23 && (mFlags & 1)) {
        next = 9;
    } else if (mEvents.e4) {
        next = 5;
    } else if (mEvents.e21) {
        next = 6;
    } else if (mEvents.e20) {
        next = 3;
    } else if (mEvents.e25) {
        next = 4;
    } else if (mEvents.e26) {
        next = 7;
    } else if (!mEvents.e24 && time >= 30.0f) {
        mFlags |= 8;
    }
}

void RPBoxDirector::StartSequence(f32 time) {
    if (0.0f == time) {
        lbl_804BF958->slow->Start(0);
    } else if (time >= 120.0f) {
        next = 2;
    }
    mProgress = time / 120.0f;
    mFlags |= 0x10;
}

void RPBoxDirector::FinishSequence(f32) {
    if ((mEvents.e2 & mEvents.e16) || !mEvents.e2 || lbl_804BF958->slow->IsNormal()) {
        lbl_804BF958->slow->Start(1.0f, 30, 0, 0);
        next = 0;
    }
}

void RPBoxDirector::OnEvent20(f32 time) {
    if (0.0f == time) {
        lbl_804BF958->slow->Start(1);
    } else if (lbl_804BF958->slow->IsNormal()) {
        next = 0;
    }
}

void RPBoxDirector::OnEvent25(f32 time) {
    if (0.0f == time) {
        lbl_804BF958->slow->Start(2);
    } else if (lbl_804BF958->slow->IsNormal()) {
        next = 0;
    }
}

void RPBoxDirector::OnEvent4(f32 time) {
    if (0.0f == time) {
        lbl_804BF958->slow->Start(4);
    } else if (lbl_804BF958->slow->IsNormal()) {
        next = 0;
    }
    if (mEvents.e2 & mEvents.e16) {
        lbl_804BF958->slow->Start(1.0f, 4, 0, 0);
        next = 0;
    }
}

void RPBoxDirector::OnEvent21(f32 time) {
    if (0.0f == time) {
        lbl_804BF958->slow->Start(1);
    } else if (lbl_804BF958->slow->IsNormal()) {
        next = 0;
    }
}

void RPBoxDirector::OnEvent26(f32 time) {
    if (0.0f == time) {
        lbl_804BF958->slow->Start(3);
    } else if (lbl_804BF958->slow->IsNormal()) {
        next = 0;
    }
}

void RPBoxDirector::SlowHold(f32 time) {
    if (0.0f == time) {
        lbl_804BF958->slow->Start(3);
    } else if (lbl_804BF958->slow->IsNormal()) {
        next = 0;
    }
}

void RPBoxDirector::OnEvent23(f32 time) {
    if (0.0f == time) {
        lbl_804BF958->slow->Start(5);
    } else if (mEvents.e8 & mEvents.e9) {
        lbl_804BF958->slow->Start(1.0f, 30, 0, 0);
        next = 0;
    }
}
