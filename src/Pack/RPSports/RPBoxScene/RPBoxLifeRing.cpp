#include <Pack/RPSports/RPBoxScene/RPBoxLifeRing.h>
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPKernel/RPSysEffectBase.h>

using namespace nw4r::math;
extern "C" void fn_802ECAEC(void*, int);

class RPBoxLifeSegment : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPBoxLifeSegment();
    virtual void Create(u32 scene, int color);
    void Reset() DECOMP_DONT_INLINE;
    void Update();
    void Change(int next) {
        if (current == next) return;
        if (current != 2) rings[current]->forceKill();
        if (next != 2) rings[next]->create();
        if (next == 0) effects[0]->create();
        else if (next == 2) effects[1]->create();
        current = next;
    }
    void SetVisible(bool value) {
        for (u8 j = 0; j < 2; ++j) {
            rings[j]->setDisableDraw(
                !((current == j) * (value * visible)));
        }
        for (u8 j = 0; j < 2; ++j) {
            effects[j]->setDisableDraw(!(value * visible));
        }
    }
    void SetAlpha(u8 value) {
        alpha = value;
        for (u8 j = 0; j < 2; ++j) {
            effects[j]->setColor(255, 255, 255, value);
        }
    }
    MTX34 matrix;
    bool visible;
    VEC3 position, offset;
    u8 alpha;
    f32 scale;
    int current;
    f32 unknown;
    VEC3 end;
    RPSysEffect** rings;
    RPSysEffect** effects;
};

RPBoxLifeRing::~RPBoxLifeRing() {}
RPBoxLifeSegment::~RPBoxLifeSegment() {}

void RPBoxLifeSegment::Create(u32 scene, int color) {
    rings = new RPSysEffect*[2];
    effects = new RPSysEffect*[2];
    if (color == 1) {
        const char* names[] = {"Box_life_ring_red", "Box_life_ring_blink_red"};
        for (int i = 0; i < 2; ++i) {
            rings[i] = new RPSysEffect(names[i], scene, 0);
        }
        const char* transitions[] = {"Box_turnon_red", "Box_turnoff_red"};
        for (int i = 0; i < 2; ++i) {
            effects[i] = new RPSysEffect(transitions[i], scene, 0);
        }
    } else {
        const char* names[] = {"Box_life_ring_blue", "Box_life_ring_blink_blue"};
        for (int i = 0; i < 2; ++i) {
            rings[i] = new RPSysEffect(names[i], scene, 0);
        }
        const char* transitions[] = {"Box_turnon_blue", "Box_turnoff_blue"};
        for (int i = 0; i < 2; ++i) {
            effects[i] = new RPSysEffect(transitions[i], scene, 0);
        }
    }
}

void RPBoxLifeSegment::Reset() {
    position.x = 0;
    position.y = 0;
    position.z = 0;
    offset.x = 0;
    offset.y = 0;
    offset.z = 0;
    alpha = 255;
    current = 2;
    scale = 1;
    visible = false;
    PSMTXIdentity(matrix);
    for (u8 i = 0; i < 2; ++i) rings[i]->forceKill();
}

void RPBoxLifeSegment::Update() {
    for (u8 i = 0; i < 2; ++i) {
        if (i == 0) {
            f32 s = 55 * scale;
            effects[i]->setScale(VEC3(s, s, s));
        } else {
            f32 s = 50 * scale;
            effects[i]->setScale(VEC3(s, s, s));
        }
        if (i == 0) effects[i]->setPos(position);
        else effects[i]->setPos(end);
        effects[i]->setDisableDraw(!visible);
        effects[i]->update();
    }
}

void RPBoxLifeRing::Create(u32 scene, int team) {
    color = team;
    base = new RPSysEffect("Box_life_base02", scene, 0);
    for (int i = 0; i < 10; ++i) {
        segments[i] = new RPBoxLifeSegment;
        segments[i]->Create(scene, team);
    }
}

inline void RPBoxLifeRing::Enable(bool value) {
    visible = value;
    base->setDisableDraw(!visible);
    for (int i = 0; i < 10; ++i) segments[i]->visible = value;
}

void RPBoxLifeRing::Reset() {
    PSMTXIdentity(world);
    timer = -1;
    state = 0;
    Enable(false);
    clipped = false;
    right = false;
    visible = false;
    base->forceKill();
    base->create();
    base->setDisableDraw(!visible);
    for (int i = 0; i < 10; ++i) segments[i]->Reset();
}

void RPBoxLifeRing::Draw() {}

void RPBoxLifeRing::SetVisible(bool value) {
    for (int i = 0; i < 10; ++i) {
        segments[i]->SetVisible(value);
    }
}

inline void RPBoxLifeRing::SetAlpha(u8 value) {
    base->setColor(value);
    for (int i = 0; i < 10; ++i) {
        segments[i]->SetAlpha(value);
    }
}

void RPBoxLifeRing::Show(f32 life, f32 previous) {
    SetAlpha(255);
    SetLife(life, previous);
    if (!visible) {
        base->create();
        Enable(true);
    }
}

void RPBoxLifeRing::Hide(int hideMode) {
    state = 0;
    if (hideMode == 1) {
        if (visible) {
            state = 4;
            timer = 25;
        }
    } else if (visible) {
        Enable(false);
    }
}

void RPBoxLifeRing::SetPosition(RPGrpView* view, const VEC2& input, f32 offset) {
    VEC2 pos = input;
    VEC2 size, halfScreen;
    camera = view->GetEnableCamera();
    world = view->GetEnableCamera()->GetWorldMatrix();
    if (offset > 0) {
        right = true;
        size.x = 0.85f * (110 * (1.1f * scale));
        size.y = 0.85f * (110 * (1.1f * scale));
        pos.x += offset + 0.5f * size.x;
    } else {
        right = false;
        size.x = 121 * scale;
        size.y = 121 * scale;
        pos.x += offset - 0.5f * size.x;
    }
    RPGrpScreen* screen = view->GetEnableScreen();
    halfScreen.x = 0.5f * screen->GetWidth();
    halfScreen.y = 0.5f * screen->GetHeight();
    clipped = Clamp(pos, size, halfScreen);
    view->GetScreenToWorld(&position, pos);
}

bool RPBoxLifeRing::Clamp(VEC2& pos, const VEC2& size, const VEC2& halfScreen) const {
    f32 left = 10 + -halfScreen.x + 0.5f * size.x;
    f32 rightEdge = -1.0f * left;
    f32 top = halfScreen.y - 3 - 0.5f * size.y;
    f32 bottom = 60 + -halfScreen.y + 0.5f * size.y;
    bool changed;
    if (pos.x > rightEdge) {
        pos.x = rightEdge;
        changed = true;
    } else if (pos.x < left) {
        pos.x = left;
        changed = true;
    } else {
        changed = false;
    }
    if (pos.y > top) {
        pos.y = top;
        changed = true;
    } else if (pos.y < bottom) {
        pos.y = bottom;
        changed = true;
    }
    return changed;
}

void RPBoxLifeRing::SetScale(f32 value) {
    scale = value;
    for (int i = 0; i < 10; ++i) segments[i]->scale = value;
}

void RPBoxLifeRing::RemoveSegment() {
    if (timer != 0) return;
    if (index < 5.0) {
        switch (mode) {
        case 0:
            if (color == 0) {
                if (right) fn_802ECAEC(lbl_804BF958->fieldCamera, 1);
                else fn_802ECAEC(lbl_804BF958->fieldCamera, 3);
            } else {
                if (right) fn_802ECAEC(lbl_804BF958->fieldCamera, 0);
                else fn_802ECAEC(lbl_804BF958->fieldCamera, 4);
            }
            break;
        case 1:
            if (right) fn_802ECAEC(lbl_804BF958->fieldCamera, 2);
            else fn_802ECAEC(lbl_804BF958->fieldCamera, 5);
            break;
        case 3: fn_802ECAEC(lbl_804BF958->fieldCamera, 0); break;
        case 4: fn_802ECAEC(lbl_804BF958->fieldCamera, 1); break;
        }
    }
    segments[index]->Change(2);
    if (--index <= goal) {
        state = 1;
        timer = 16;
    } else {
        timer = 0;
    }
}

void RPBoxLifeRing::AddSegment() {
    if (timer != 0) return;
    if (index >= 0) segments[index]->Change(0);
    ++index;
    switch (mode) {
    case 0:
        if (right) fn_802ECAEC(lbl_804BF958->fieldCamera, 6);
        else fn_802ECAEC(lbl_804BF958->fieldCamera, 7);
        break;
    case 1: fn_802ECAEC(lbl_804BF958->fieldCamera, 8); break;
    case 3: fn_802ECAEC(lbl_804BF958->fieldCamera, 6); break;
    case 4: fn_802ECAEC(lbl_804BF958->fieldCamera, 7); break;
    }
    if (index > goal) {
        state = 1;
        timer = 30;
    } else {
        timer = 10;
    }
}
