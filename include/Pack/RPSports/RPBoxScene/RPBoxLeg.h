#ifndef RP_BOX_LEG_H
#define RP_BOX_LEG_H
#include <Pack/RPSports/RPBoxScene/RPBoxMtxComplementer.h>

class RPBoxBoxer;
class RPBoxLeg;
class RPBoxLegBody;

class RPBoxLegBase {
protected:
    RPBoxBoxer* mpBoxer;
    u8 mUnk4[0x60 - 4];
    int mStep;
    u8 mUnk64[0xC4 - 0x64];
    f32 mWeight;
    u8 mUnkC8[0x108 - 0xC8];
    nw4r::math::MTX34 mMatrix;
    u32 mFlags, mEventFlags;
    RPBoxLegBody* mpBody;
public:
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
    virtual void VF_0x40();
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
