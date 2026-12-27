#ifndef RP_BSB_PITCHER_H
#define RP_BSB_PITCHER_H
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceManager.h>
#include <nw4r/math.h>

class RPBsbSound3DActor;
class RPSysKokeshi;
struct RPBsbPitchMotion;
struct RPBsbPitchLink;
class RPSysEffect;
class RPBsbPitchInput;

// Partial fielder layout. The second vptr follows the state machine at 0x2C.
class RPBsbPitcherObject {
public:
    virtual ~RPBsbPitcherObject();
};

class RPBsbPitcherBase : public RPBsbStateMachine, public RPBsbPitcherObject {
public:
    RPBsbPitcherBase();
    virtual ~RPBsbPitcherBase();

protected:
    u8 unk30[0x40 - 0x30];
    RPSysKokeshi* mpKokeshi;
    u8 unk44[4];
    RPBsbPitchMotion* mpMotion;
    u8 unk4C[4];
    RPBsbPitchInput* mpInput;
    RPBsbPitchLink* mpLink;
    u8 unk58[4];
    RPBsbSound3DActor* mpSound;
    u8 unk60[0x7C - 0x60];
    nw4r::math::MTX34 mTransform;
    u8 unkAC[0xF6 - 0xAC];
    bool mCpu;
    u8 unkF7;
    int mLeftWrist;
    int mRightWrist;
    int mChest;
    u8 unk104[4];
    u32 mRemote;
    int mNumber;
    u8 unk110[8];
    f32 mStep;
    int mStage;
    f32 mTimer;
    bool mRecovering;
    u8 unk125[0x148 - 0x125];
    nw4r::math::VEC3 mBallPos;
    u8 unk154[0x1B8 - 0x154];
    nw4r::math::MTX34 mBaseMtx;
    u8 unk1E8[0x25C - 0x1E8];
    nw4r::math::MTX34 mJointMtx;
    u8 unk28C[0x3FC - 0x28C];
    bool mDirty;
    u8 unk3FD[0x414 - 0x3FD];
};

class RPBsbPitcher : public RPBsbPitcherBase {
public:
    class State {
    public:
        typedef void (RPBsbPitcher::*Action)(State*);
        State() : mpOwner(NULL), mEnter(NULL), mUpdate(NULL) {}
        virtual ~State();
        virtual void Enter();
        virtual void Update();
        void Set(RPBsbPitcher* owner, Action enter, Action update) {
            mpOwner = owner;
            mEnter = enter;
            mUpdate = update;
        }
    private:
        RPBsbPitcher* mpOwner;
        Action mEnter;
        Action mUpdate;
    };

    RPBsbPitcher();
    virtual ~RPBsbPitcher();
    virtual void Begin();
    virtual void Configure();
    virtual void Load();
    virtual void Reset();
    virtual void Update(f32);
    virtual void Draw();
    virtual void VF_0x38();
    virtual void UpdateBallPos();
    virtual void UpdateKokeshi();
    virtual void ResetTransform();
    virtual void VF_0x48();
    virtual bool IsReady();
    virtual bool VF_0x50();
    virtual bool VF_0x54();
    virtual bool VF_0x58();
    virtual bool VF_0x5C();
    virtual bool VF_0x60();
    virtual void UpdateJoint(f32);
    virtual void UpdatePose(f32);
    virtual void BeginReady(State*);
    virtual void UpdateReady(State*);
    virtual void BeginPitch(State*);
    virtual void UpdatePitch(State*);
    virtual void BeginRecover(State*);
    virtual void UpdateRecover(State*);
    void PreparePitch(bool alternate);
    void ResetCpu();
    void ReturnToReady();

private:
    void PlayPair(u32 first, f32 power);

    State mReady;
    State mPitch;
    State mRecover;
    bool mActive;
    bool mAlternate;
    f32 mSpeed;
    u8 unk47C[8];
    bool mStarted;
    bool mReleased;
    f32 mStartFrame;
    f32 mRecoveryTime;
    RPSysEffect* mpSweat;
    f32 mLastFrame;
};
#endif
