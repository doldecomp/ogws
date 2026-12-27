#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPSports/RPBoxScene/RPBoxCollider.h>
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>
#include <Pack/RPSports/RPBoxScene/RPBoxLeg.h>

// The shared action implementation lives in the boxer translation unit.
void RPBoxLegBase::SetWeight(f32 weight) {
    mWeight = weight;
    mStep = 0;
}

void RPBoxLegBase::ReleaseImpact(int priority, int force, f32 weight) {
    if (mImpactPriority == priority || force) {
        mImpactActive = 0;
        mImpactPriority = 8;
        mImpactWeight = weight;
    }
}

void RPBoxLegBase::RequestImpact(int priority, f32 weight) {
    if (priority <= mImpactPriority)
        mImpactPriority = priority;
    mImpactWeight = weight;
    mImpactActive = 1;
}

void RPBoxLegBase::SetEvents(u32 events) {
    mFlags |= events;
    mEventFlags |= events;
}

void RPBoxLegBase::FinishFrame() {
    mFlags = 0;
}

void RPBoxLegBase::ClearImpact() {
    mEventFlags = 0;
    mImpactFlags &= ~0xCu;
    mImpactFlags &= ~0x20u;
}

void RPBoxLegBase::Create() {}
void RPBoxLegBase::Restart() {}
void RPBoxLegBase::ApplyForce(f32) {}
void RPBoxLegBase::UpdatePose() {}
void RPBoxLegBase::UpdateMotion() {}
bool RPBoxLegBase::IsBlending() const { return true; }

extern "C" bool fn_802D98BC(BoxDirectorPlayer*, int);

extern "C" f32 fn_802D97B0(const BoxDirectorPlayer* player) {
    return player->matrix.m[1][3];
}

extern "C" bool fn_802D97B8(const BoxDirectorPlayer* player) {
    return !(player->mask & 0x100);
}

extern "C" bool fn_802D97CC(BoxDirectorPlayer* player) {
    const u16 mask = player->mask;
    bool result = false;
    if ((mask & 0x10) || fn_802D98BC(player, 29)) {
        result = true;
    }
    return result;
}

extern "C" bool fn_802D9830(const BoxDirectorPlayer* player) {
    return player->view == RPGrpRenderer::sCurrentViewNo;
}

struct BoxActionBody {
    f32 scale;
    f32 weight;
    u8 pad8[0x90 - 8];
    f32 force;
};

extern "C" void fn_801C1084(BoxActionBody*);

// Provisional action names follow the type IDs returned by the three vtables.
class BoxAction0 : public RPBoxLegBase {
    u8 pad148[0x270 - 0x148];
    RPBoxCollider* collider;
public:
    virtual void FinishFrame();
    virtual bool CheckImpact(int kind) const;
    virtual void SetEvents(u32);
    virtual int GetType() const;
};

class BoxAction1 : public RPBoxLegBase {
    u8 pad148[0x4F4 - 0x148];
    BoxActionBody* body;
    RPBoxCollider* colliders[2];
public:
    virtual void ApplyForce(f32);
    virtual void FinishFrame();
    virtual bool CheckImpact(int kind) const;
    virtual void SetEvents(u32);
    virtual int GetType() const;
    virtual void UpdatePose();
    virtual void ClearImpact();
};

class BoxAction2 : public RPBoxLegBase {
    u8 pad148[0x154 - 0x148];
    RPBoxCollider* collider;
    u8 pad158[0x2B0 - 0x158];
    int state;
    u8 pad2B4[0x53C - 0x2B4];
    const BoxActionBody* hand;
public:
    f32 GetHandWeight() const;
    virtual void Reset();
    virtual void FinishFrame();
    virtual bool IsBlending() const;
    virtual void SetEvents(u32);
    virtual int GetType() const;
};

void BoxAction2::SetEvents(u32 events) {
    mFlags |= events;
    mEventFlags |= events;
}

bool BoxAction1::CheckImpact(int kind) const {
    switch (kind) {
    case 0:
        return (mImpactFlags & 4) != 0;
    default:
        return false;
    }
}

void BoxAction1::SetEvents(u32 events) {
    mFlags |= events;
    mEventFlags |= events;
}

void BoxAction1::UpdatePose() {}

void BoxAction1::ClearImpact() {
    mEventFlags = 0;
    mImpactFlags &= ~0xCu;
    mImpactFlags &= ~0x20u;
}

bool BoxAction0::CheckImpact(int kind) const {
    switch (kind) {
    case 0:
        return (mImpactFlags & 4) != 0;
    default:
        return false;
    }
}

void BoxAction0::SetEvents(u32 events) {
    mFlags |= events;
    mEventFlags |= events;
}

bool RPBoxLegBase::CheckImpact(int kind) const {
    switch (kind) {
    case 0:
        return (mImpactFlags & 4) != 0;
    default:
        return false;
    }
}

int BoxAction0::GetType() const { return 0; }
int BoxAction1::GetType() const { return 1; }
int BoxAction2::GetType() const { return 2; }

void BoxAction2::Reset() {
    Restart();
}

void BoxAction2::FinishFrame() {
    mFlags = 0;
    collider->ResetMotion();
}

bool BoxAction2::IsBlending() const {
    return state != 3;
}

void BoxAction1::ApplyForce(f32 force) {
    body->force += force * body->scale;
}

void BoxAction1::FinishFrame() {
    mFlags = 0;
    fn_801C1084(body);
    for (int i = 0; i < 2; ++i) {
        colliders[i]->ResetMotion();
    }
}

void BoxAction0::FinishFrame() {
    mFlags = 0;
    collider->ResetMotion();
}

f32 BoxAction2::GetHandWeight() const {
    return hand->weight;
}
