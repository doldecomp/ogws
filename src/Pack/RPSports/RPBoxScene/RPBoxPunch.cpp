#include <Pack/RPSports/RPBoxScene/RPBoxPunch.h>
#include <Pack/RPSports/RPBoxScene/RPBoxCameraBase.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

using namespace nw4r::math;
extern f32 lbl_804BDC2C;
extern f32 lbl_804BDC30;

static const s8 sHand[2] = {1, -1};
static const f32 sParams[6][14] = {
    {5, 0.5f, 1, 1, 1.5f, 5, 0.4f, 0, 0.1f, 0, 0, 0, 0, 1},
    {10, 4, 1, 1, 1, 1, 0.4f, 0, 0.1f, 0, 0, -0.15f, -0.15f, 1},
    {6, 4, 1, 0.8f, 1.3f, 1, 0.4f, -1, 0, -1, -1, 0.8f, 0.8f, 2},
    {15, 5, 1, 0.5f, 0.7f, 0.5f, 0.08f, -1, 1, 1, 1.2f, 1.1f, 0.8f, 0.5f},
    {15, 5, 1, 0.5f, 0.6f, 0.8f, 0.08f, -1, 1, -0.8f, -0.2f, 0.3f, -0.3f, 0.7f},
    {0, 0, 0, 0.3f, 0.3f, 1, 1, -1, 1, 1.4f, 1.7f, 0.37f, -0.37f, 0.8f}
};

static RPBoxCurve sSmooth(0, 0);
static RPBoxCurve sReturn(0, 0);
static RPBoxCurve sArc(1, -1, 0);
static RPBoxCurve sAccelerate(0, 1);
static RPBoxCurve sReach[] = {
    RPBoxCurve(1, 1), RPBoxCurve(0.01f, 3), RPBoxCurve(0, 1),
    RPBoxCurve(0.3f, 3), RPBoxCurve(0, 3), RPBoxCurve(1, 1)
};
static RPBoxCurve sTurn[] = {
    RPBoxCurve(1, 1), RPBoxCurve(0, 1), RPBoxCurve(1, 0),
    RPBoxCurve(1, 2), RPBoxCurve(1, 0), RPBoxCurve(1, 1)
};
static RPBoxCurve sShift[] = {
    RPBoxCurve(1, 1), RPBoxCurve(1, 1), RPBoxCurve(2, -2, 0),
    RPBoxCurve(50, -30, -15), RPBoxCurve(50, -40, 0), RPBoxCurve(15, -10)
};

BoxPunchState::~BoxPunchState() {}

RPBoxPunch::RPBoxPunch(int hand) : hand(hand) {}

void RPBoxPunch::Reset() {
    state.current = state.previous = state.last = state.next = -1;
    state.frame = state.oldFrame = 0;
    state.counter = 0;
    state.current = state.next = 1;
    type = 0;
    power = 0;
    direction = RPUtlDohMath::AXIS_ZP;
    position = end = RPUtlDohMath::VEC3_ZERO;
    length = 0;
    PSMTXIdentity(basis);
    offset = 0;
    rotation = 0;
    velocity = RPUtlDohMath::VEC3_ZERO;
    delay = 0;
    force = 0;
    speed = 0;
    reach = 0;
    scale = 0;
    bonus = 0;
    rate = 0;
    weight = 0;
    rebound = 0;
    strength = 0;
    factor = 1;
    shift.x = 0;
    shift.y = 0;
    shift.z = 0;
    progress = 0;
    recovery = 0;
    flags = 0;
    options = 0;
    duration = 0;
    hitType = 0;
    severity = 0;
    hitPos = hitNormal = RPUtlDohMath::VEC3_ZERO;
    impulse = RPUtlDohMath::VEC3_ZERO;
    origin = RPUtlDohMath::VEC3_ZERO;
    target = NULL;
    twist = 0;
    angle = 0;
}

void RPBoxPunch::UpdateState() {
    state.Step(lbl_804BDC2C * lbl_804BDC30);
    f32 frame = state.Frame();
    switch (state.Current()) {
    case 4:
        break;
    case 0:
        if (frame >= delay) state.next = 1;
        break;
    case 3:
        if (f32(duration) > 0) {
            recovery = frame / duration * sParams[type][5];
        } else {
            recovery = 1;
        }
        if (recovery >= 1) {
            recovery = 1;
            state.next = 4;
        }
        break;
    }
}

static inline void SetAxes(MTX34& out, const VEC3* x, const VEC3* z) {
    if (x != NULL) {
        out._00 = x->x;
        out._10 = x->y;
        out._20 = x->z;
    }
    if (z != NULL) {
        out._02 = z->x;
        out._12 = z->y;
        out._22 = z->z;
    }
}

void RPBoxPunch::GetMatrix(MTX34& out) const {
    MTX34 rot;
    VEC3 x;
    x.x = basis._01;
    x.y = basis._11;
    x.z = basis._21;
    PSMTXRotAxisRad(rot, direction, 3.14159274f * (-sHand[hand] * twist));
    VEC3Scale(&x, &x, sHand[hand]);
    VEC3TransformNormal(&x, &rot, &x);
    SetAxes(out, &x, &direction);
    RPUtlDohMath::MTX34Normalize(&out, &out, RPUtlDohMath::AxisOrder_ZX);
}

void RPBoxPunch::Cancel() {
    Reset();
}

void RPBoxPunch::ApplyHit() {
    bool success = false;
    flags &= ~0x100;
    if (target != NULL) {
        success = target->Hit(this, 10 * sParams[type][1], sParams[type][2]);
        target = NULL;
    }
    if (success) flags |= 0x100;
}

void RPBoxPunch::ClearDuration() {
    if (state.Current() == 2) {
        duration = 0;
        rebound = 0.8f;
    }
}

void RPBoxPunch::ExtendDuration() {
    flags |= 0x40;
    duration *= 2;
}

static inline f32 Interpolate(f32 a, f32 b, f32 t) {
    return a * (1 - t) + b * t;
}

bool RPBoxPunch::SetHit(BoxPunchTarget* object, int kind, const VEC3& point,
                        const VEC3& normal, f32 t) {
    if (type == 5 || target != NULL || !kind) return false;
    hitType = kind;
    state.next = 3;
    target = object;
    strength = Interpolate(0.1f, 1.0f, t);
    f32 amount = power * strength;
    hitNormal = normal;
    hitPos = point;
    VEC3Scale(&impulse, &direction, reach);
    f32 damage = force * amount + bonus;
    duration = int(1.5f * damage);
    switch (kind) {
    case 1:
        rebound = 0.6f;
        break;
    case 6:
        duration = 8;
        break;
    case 3:
    case 4:
    case 9:
    case 10:
        rebound = 1;
        if ((flags & 8) || (flags & 0x80)) severity = 4;
        else if (HasFlag(4) || damage <= 3) severity = 1;
        else if (damage <= 7) severity = 2;
        else severity = 3;
        break;
    case 7:
    case 8:
        duration = 10;
        rebound = 0.8f;
        break;
    case 2:
        rebound = 0.6f;
        break;
    case 5:
        duration = 1;
        rebound = 0.2f;
        break;
    }
    return true;
}

int RPBoxPunch::GetHitMask() const {
    return hitType != 6 ? 0 : 0xFFFF;
}

f32 RPBoxPunch::GetRange(bool close) const {
    return close ? 4.0f : 18.0f;
}

f32 RPBoxPunch::GetRate() const {
    return 0.02f * ((flags & 0x20) ? 1.0f : 0.8f);
}
