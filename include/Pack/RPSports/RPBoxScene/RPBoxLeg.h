#ifndef RP_BOX_LEG_H
#define RP_BOX_LEG_H
#include <Pack/RPSports/RPBoxScene/RPBoxMtxComplementer.h>

class RPBoxBoxer;
class RPBoxLeg;
class RPBoxLegBody;

class RPBoxLegBase {
protected:
    RPBoxBoxer* mpBoxer;
    u8 mUnk4[0x28 - 4];
    int mImpactActive;
    u8 mUnk2C[0x44 - 0x2C];
    u32 mImpactFlags;
    f32 mImpactWeight;
    u8 mUnk4C[0x5C - 0x4C];
    int mImpactPriority;
    int mStep;
    u8 mUnk64[0xC4 - 0x64];
    f32 mWeight;
    u8 mUnkC8[0x108 - 0xC8];
    nw4r::math::MTX34 mMatrix;
    u32 mFlags, mEventFlags;
    RPBoxLegBody* mpBody;
public:
    void ReleaseImpact(int priority, int force, f32 weight);
    void RequestImpact(int priority, f32 weight);
    explicit RPBoxLegBase(RPBoxBoxer*);
    virtual ~RPBoxLegBase() {}
    virtual void Create();
    virtual void Reset();
    virtual void Restart();
    virtual void Prepare();
    virtual void ClearImpact();
    virtual void UpdateImpact();
    virtual void ApplyForce(f32);
    virtual void FinishFrame();
    virtual void Simulate();
    virtual void UpdatePose();
    virtual void UpdateMotion();
    virtual void SetEvents(u32);
    virtual bool IsBlending() const;
    virtual bool CheckImpact(int kind) const;
    virtual int GetType() const;
    virtual void SetWeight(f32);
    virtual void VF_0x4C();
};

class RPBoxLegState {
    int current, next, last, previous;
    f32 time, oldTime;
    int counter;
public:
    RPBoxLegState() {
        next = -1;
        current = last = previous = -1;
        time = oldTime = 0.0f;
        counter = 0;
    }
    virtual ~RPBoxLegState();
};

class RPBoxLegBlend : public RPBoxMtxComplementer {
public:
    virtual ~RPBoxLegBlend() {}
};

class RPBoxLeg : public RPBoxLegBase {
public:
    RPBoxLeg(RPBoxBoxer* boxer, int side);
    virtual ~RPBoxLeg();
    virtual void Create();
    virtual void Reset();
    virtual void Restart();
    virtual void Prepare();
    virtual void ClearImpact();
    virtual void UpdateImpact();
    virtual void ApplyForce(f32);
    virtual void FinishFrame();
    virtual void Simulate();
    virtual void UpdatePose();
    virtual void UpdateMotion();
    virtual void SetEvents(u32);
    virtual bool IsBlending() const;
    virtual int GetType() const;
    virtual void SetWeight(f32);

    void EnableBlend(int enabled);
    void ResetWeight(f32 weight);
    void UpdateMatrices();

private:
    int mSide;
    u32 mUnk14C;
    RPBoxLegState mState;
    u8 mUnk170[0xC];
    RPBoxLegBody* mpLegBody;
    u8 mUnk180[0x24];
    f32 mImpact;
    nw4r::math::VEC3 mPosition, mPrevious;
    u8 mUnk1C0[0x90];
    nw4r::math::VEC3 mDelta;
    RPBoxLegBlend mUpper;
    RPBoxLegBlend mLower;
    u32 mLegFlags;
};

#endif
