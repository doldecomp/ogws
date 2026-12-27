#ifndef RP_BSB_PITCHER_H
#define RP_BSB_PITCHER_H
#include <Pack/RPSports/RPBsbScene/RPBsbFielder.h>

class RPSysEffect;

class RPBsbPitcher : public RPBsbFielder {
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
    bool HasReleased() const { return mReleased; }
    void SetRecoveryTime(f32 time) { mRecoveryTime = time; }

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
