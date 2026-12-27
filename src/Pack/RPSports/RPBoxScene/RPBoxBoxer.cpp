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

// Provisional action names follow the type IDs returned by the three vtables.
class BoxAction0 : public RPBoxLegBase {
public:
    virtual bool CheckImpact(int kind) const;
    virtual void SetEvents(u32);
    virtual int GetType() const;
};

class BoxAction1 : public RPBoxLegBase {
public:
    virtual bool CheckImpact(int kind) const;
    virtual void SetEvents(u32);
    virtual int GetType() const;
    virtual void UpdatePose();
    virtual void ClearImpact();
};

class BoxAction2 : public RPBoxLegBase {
public:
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
