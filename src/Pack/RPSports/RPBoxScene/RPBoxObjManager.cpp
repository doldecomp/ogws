#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPSports/RPBoxScene/RPBoxMiiManager.h>

BoxContext* lbl_804BF958;
f32 lbl_804BE8D0 = 1.0f;
extern int lbl_804BDC28;

extern "C" {
void BeginDrawQuad__Q23EGG13ShadowTextureFQ33EGG13ShadowTexture5Blend(int);
void fn_802DBEE8(BoxDirectorPlayer*, BoxDirectorPlayer*, int);
void fn_802F9260(BoxTrainingObject*, BoxDirectorPlayer*);
void fn_802FB884(BoxTrainingObject*, BoxDirectorPlayer*);
void fn_802DBE4C(BoxDirectorPlayer*, BoxManagedObject*);
void fn_802F9354(BoxTrainingObject*, BoxManagedObject*);
void fn_802FB8EC(BoxTrainingObject*, BoxManagedObject*);
void* fn_802E87F4(void*);
BoxManagedObject* fn_802E0C58(void*);
void* fn_802F55F4(void*);
BoxDirectorPlayer* fn_802DDF2C(void*, int);
void* fn_802F4180(void*);
BoxTrainingObject* fn_802FC584(void*);
BoxTrainingObject* fn_802F9CF4(void*);
void fn_801C29F0(void*);
void fn_801C2B04(void*);
void fn_801C2B64(void*);
void fn_801C2BEC(void*);
void fn_801C2C38(void*);
void fn_801C2CD0(void*);
void fn_802D984C(void*);
void fn_802D9850(void*);
void fn_802DBC2C(void*);
void fn_802DC1C4(void*);
void fn_802DC27C(void*);
void fn_802DC458(void*);
void fn_802DD1B8(void*);
void fn_802DF8D8(void*);
void fn_802DFD4C(void*);
void fn_802E02E8(void*);
void fn_802E436C(void*);
void fn_802E8324(void*);
void fn_802E8698(void*);
void fn_802F438C(void*);
void fn_802F4758(void*);
void fn_802F8F10(void*);
void fn_802F90D0(void*);
void fn_802F917C(void*);
void fn_802F9404(void*);
void fn_802FB720(void*);
void fn_802FB7E8(void*);
void fn_802FB958(void*);
}

RPBoxObjManager::~RPBoxObjManager() {}

void RPBoxObjManager::Create() {
    void* p = ::operator new(0x1D0);
    position = p ? fn_802E87F4(p) : static_cast<void*>(p);
    miis = new RPBoxMiiManager();
    p = ::operator new(0xD8);
    field = p ? fn_802E0C58(p) : static_cast<BoxManagedObject*>(p);
    p = ::operator new(0x2EC);
    audience = p ? fn_802F55F4(p) : static_cast<void*>(p);
    for (int i = 0; i < 3; ++i) {
        p = ::operator new(0x43C);
        pool[i] = p ? fn_802DDF2C(p, i) : static_cast<BoxDirectorPlayer*>(p);
    }
    p = ::operator new(0x24);
    camera = p ? fn_802F4180(p) : static_cast<void*>(p);
    p = ::operator new(0x344);
    balls = p ? fn_802FC584(p) : static_cast<BoxTrainingObject*>(p);
    p = ::operator new(0xA8);
    bag = p ? fn_802F9CF4(p) : static_cast<BoxTrainingObject*>(p);
    lbl_804BE8D0 = 1.0f;
}

void RPBoxObjManager::RegisterObjects() {
    players[0] = pool[0];
    players[1] = pool[1];
    switch (lbl_804BF958->match->mode) {
    case 5:
        fn_801C29F0(audience);
        break;
    case 0:
    case 1:
    case 7:
        fn_801C29F0(players[0]);
        fn_801C29F0(players[1]);
        fn_801C29F0(field);
        fn_801C29F0(audience);
        fn_801C29F0(camera);
        break;
    case 2:
    case 3:
    case 4:
        players[1] = pool[2];
        fn_801C29F0(players[0]);
        fn_801C29F0(players[1]);
        if (lbl_804BF958->match->mode == 3) {
            fn_801C29F0(balls);
        }
        if (lbl_804BF958->match->mode == 4) {
            fn_801C29F0(bag);
        }
        fn_801C29F0(field);
        fn_801C29F0(camera);
        break;
    case 6:
        fn_801C29F0(players[0]);
        fn_801C29F0(field);
        fn_801C29F0(camera);
        break;
    }
    fn_801C29F0(miis);
}

static inline void Configure(BoxDirectorPlayer* p, int view, int shadow,
                             bool controlled, u16 mask) {
    p->view = view;
    p->shadowView = shadow;
    p->controlled = controlled;
    p->mask = mask;
}

void RPBoxObjManager::Reset() {
    fn_801C2CD0(this);
    fn_802E8698(position);
    int mode = lbl_804BF958->match->mode;
    switch (mode) {
    case 0:
    case 1:
    case 7:
        for (int i = 0; i < 2; ++i) {
            int kind = lbl_804BF958->match->mode;
            int view, shadow;
            bool controlled;
            if (kind == 0 || kind == 7) {
                if (i == 0) {
                    view = 2;
                    shadow = 7;
                    controlled = true;
                } else {
                    view = shadow = -1;
                    controlled = false;
                }
            } else {
                view = i + 3;
                shadow = i + 5;
                controlled = true;
            }
            Configure(players[i], view, shadow, controlled, 15);
        }
        players[0]->opponent = players[1];
        players[1]->opponent = players[0];
        break;
    case 2:
    case 3:
    case 4:
        Configure(players[0], 2, 7, true, mode == 3 ? 0xB0 : 0x28);
        if (lbl_804BF958->match->mode == 4) {
            players[0]->bag = bag;
        } else {
            players[0]->opponent = players[1];
        }
        Configure(players[1], -1, -1, false, 0x20);
        players[1]->opponent = players[0];
        if (lbl_804BF958->match->mode == 3) {
            players[1]->balls = balls;
        } else if (lbl_804BF958->match->mode == 4) {
            players[1]->bag = bag;
        }
        break;
    case 5: break;
    case 6:
        Configure(players[0], 2, 7, true, 15);
        break;
    }
    for (int i = 0; i < 2; ++i) {
        if (players[i]->flags & 1) {
            fn_802DD1B8(players[i]);
        }
    }
}

void RPBoxObjManager::BeginFrame() {
    if (lbl_804BF958->state->mode != 1) {
        fn_802E8324(position);
        switch (lbl_804BF958->match->mode) {
        case 0: case 1: case 7: SetMatchStates(); break;
        case 2: case 3: case 4: SetTrainingStates(); break;
        case 5: break;
        }
        fn_801C2C38(this);
    }
}

void RPBoxObjManager::Simulate() {
    fn_801C2BEC(this);
    if (lbl_804BF958->state->mode == 1) {
        return;
    }
    for (int step = 0; step < lbl_804BDC28; ++step) {
        for (int i = 0; i < 2; ++i) {
            if (players[i]->flags & 1) {
                fn_802DC27C(players[i]);
                fn_802DC458(players[i]);
            }
        }
        if (balls->flags & 1) fn_802FB958(balls);
        if (bag->flags & 1) fn_802F9404(bag);
        if (field->flags & 1) fn_802E02E8(field);
        if ((players[0]->flags & 1) && (players[1]->flags & 1)) {
            fn_802DBEE8(players[0], players[1], 1);
            fn_802DBEE8(players[1], players[0], 0);
        }
        for (int i = 0; i < 2; ++i) {
            if (players[i]->flags & 1) {
                if (players[i]->player == 0) {
                    if (bag->flags & 1) fn_802F9260(bag, players[i]);
                    if (balls->flags & 1) fn_802FB884(balls, players[i]);
                }
                if (field->flags & 1) fn_802DBE4C(players[i], field);
                fn_802DBC2C(players[i]);
            }
        }
        if (bag->flags & 1) fn_802F917C(bag);
        if ((balls->flags & 1) && step == lbl_804BDC28 - 1) {
            fn_802FB7E8(balls);
        }
        if (field->flags & 1) {
            if (bag->flags & 1) fn_802F9354(bag, field);
            if (balls->flags & 1) fn_802FB8EC(balls, field);
        }
        for (int i = 0; i < 2; ++i) {
            if (players[i]->flags & 1) fn_802DC1C4(players[i]);
        }
        if (field->flags & 1) fn_802DFD4C(field);
        if (balls->flags & 1) fn_802FB720(balls);
        if (bag->flags & 1) fn_802F90D0(bag);
    }
}

void RPBoxObjManager::Entry() {
    fn_801C2B64(this);
}

void RPBoxObjManager::Exit() {
    fn_801C2B04(this);
}

void RPBoxObjManager::SetMatchStates() {
    BoxMatch* match = lbl_804BF958->match;
    int frame = match->frame;
    int state[2] = {-1, -1};
    switch (match->phase) {
    case 0: state[0] = state[1] = 1; break;
    case 1: state[0] = state[1] = 2; break;
    case 2: state[0] = state[1] = 3; break;
    case 3:
    case 4: state[0] = state[1] = 4; break;
    case 6:
        state[0] = 5;
        state[1] = 5;
        break;
    case 5: state[0] = state[1] = 6; break;
    case 8: state[0] = state[1] = 7; break;
    case 9:
        if (match->previous == 8 && match->result == 3) {
            break;
        }
        switch (match->result) {
        case 1: state[0] = 8; state[1] = 9; break;
        case 2: state[0] = 9; state[1] = 8; break;
        case 3: state[0] = 8; state[1] = 8; break;
        }
        break;
    }
    if (frame == 0) {
        for (int i = 0; i < 2; ++i) {
            if (state[i] != -1) players[i]->next = state[i];
        }
    }
}

static inline int GetMode() { return lbl_804BF958->match->mode; }

void RPBoxObjManager::SetTrainingStates() {

    int frame = lbl_804BF958->match->frame;
    int state[2] = {-1, -1};
    switch (lbl_804BF958->match->phase) {
    case 0:
        state[0] = 1;
        state[1] = 14;
        break;
    case 1:
        state[0] = 4;
        switch (lbl_804BF958->match->mode) {
        case 2: state[1] = 10; break;
        case 3: state[1] = 11; break;
        case 4: state[1] = 12; break;
        }
        if (frame == 0) GetTarget(u8(GetMode()))->Reset();
        break;
    case 2:
        if (frame == 0) {
            state[0] = 13;
            if (lbl_804BF958->match->mode == 4) state[1] = 14;
        }
        break;
    }
    if (frame == 0) {
        for (int i = 0; i < 2; ++i) {
            if (state[i] != -1) players[i]->next = state[i];
        }
    }
}

void RPBoxObjManager::Draw() {
    fn_802F4758(audience);
    switch (lbl_804BF958->match->mode) {
    case 5: fn_802F438C(audience); break;
    case 0: case 1: case 2: case 3: case 4: case 6: case 7:
        DrawPlayers();
        break;
    }
    fn_802DF8D8(field);
}

void RPBoxObjManager::DrawPlayers() {
    switch (RPGrpRenderer::sCurrentViewNo) {
    case 2: case 3: case 4:
        switch (RPGrpRenderer::sRenderPass) {
        case RPGrpRenderer::RENDERPASS_3DXLU:
            BeginDrawQuad__Q23EGG13ShadowTextureFQ33EGG13ShadowTexture5Blend(0);
            for (int i = 0; i < 2; ++i) {
                if (players[i]->flags & 1) fn_802E436C(players[i]->model);
            }
            if (bag->flags & 1) fn_802F8F10(bag);
            break;
        case RPGrpRenderer::RENDERPASS_SVBEFORE: break;
        case RPGrpRenderer::RENDERPASS_SV: break;
        default: break;
        }
        if (RPGrpRenderer::sCurrentViewNo == 4) {
            fn_802D9850(players[0]);
            fn_802D9850(players[1]);
        } else {
            fn_802D9850(players[1]);
            fn_802D9850(players[0]);
        }
        break;
    case 5: case 6: case 7:
        for (int i = 0; i < 2; ++i) {
            fn_802D984C(players[i]);
        }
        break;
    }
}

BoxTarget* RPBoxObjManager::GetTarget(int mode) {
    switch (mode) {
    case 2: return players[1]->target;
    case 3: return balls;
    case 4: return bag;
    }
    return NULL;
}
