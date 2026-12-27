#ifndef RP_BSB_FIELDER_SEQUENCE_H
#define RP_BSB_FIELDER_SEQUENCE_H
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceManager.h>
#include <nw4r/math.h>

class RPBsbFielder;

class RPBsbFielderSequence : public RPBsbStateMachine {
public:
    class StateBase {
    public:
        virtual ~StateBase() {}
        virtual void Enter() = 0;
        virtual void Update() = 0;
    };

    class State : public StateBase {
    public:
        typedef void (RPBsbFielderSequence::*Action)(State*);
        State() : mpOwner(NULL), mEnter(NULL), mUpdate(NULL) {}
        virtual ~State();
        virtual void Enter();
        virtual void Update();
        void Set(RPBsbFielderSequence* owner, Action enter, Action update) {
            mpOwner = owner;
            mEnter = enter;
            mUpdate = update;
        }
    private:
        RPBsbFielderSequence* mpOwner;
        Action mEnter;
        Action mUpdate;
    };

    RPBsbFielderSequence();
    virtual ~RPBsbFielderSequence();
    virtual void Begin();
    virtual void Create(RPBsbFielder*);
    virtual void Reset();
    virtual void BeginIdle(State*);
    virtual void UpdateIdle(State*);
    virtual void BeginReturn(State*);
    virtual void UpdateReturn(State*);
    virtual void BeginRunA(State*);
    virtual void UpdateRunA(State*);
    virtual void BeginReady(State*);
    virtual void UpdateReady(State*);
    virtual void BeginJump(State*);
    virtual void UpdateJump(State*);
    virtual void BeginCatch(State*);
    virtual void UpdateCatch(State*);
    virtual void BeginThrow(State*);
    virtual void UpdateThrow(State*);
    virtual void BeginReceive(State*);
    virtual void UpdateReceive(State*);
    virtual void BeginRunB(State*);
    virtual void UpdateRunB(State*);
    virtual void BeginSlideA(State*);
    virtual void UpdateSlideA(State*);
    virtual void BeginSlideB(State*);
    virtual void UpdateSlideB(State*);
    virtual void BeginFollow(State*);
    virtual void UpdateFollow(State*);
    virtual void BeginRunning(State*);
    virtual void UpdateRunning(State*);
    virtual void BeginAdvancing(State*);
    virtual void UpdateAdvancing(State*);
    virtual void BeginArrived(State*);
    virtual void UpdateArrived(State*);
    virtual void BeginStandby(State*);
    virtual void UpdateStandby(State*);
    virtual void BeginFinish(State*);
    virtual void UpdateFinish(State*);
    bool IsArrived();
    bool IsAdvancing();
    bool IsRunning();
    bool IsFinish();
    bool IsThrow();
    bool IsCatch();
    bool CheckSlide();
    bool CheckThrow();
    bool CheckFollow();
    bool IsReady();
    void Advance();
    void ResetMove();
    void ResetTransform();
    nw4r::math::VEC3 GetCatchOffset() const;
    nw4r::math::VEC3 GetCatchPosition() const;
    void MoveTo(const nw4r::math::VEC3* pos, int mode) DECOMP_DONT_INLINE;
    void StopMove();

private:
    State mIdle;
    State mReady;
    State mJump;
    State mCatch;
    State mThrow;
    State mReturn;
    State mReceive;
    State mRunA;
    State mRunB;
    State mSlideA;
    State mSlideB;
    State mFollow;
    State mRunning;
    State mAdvancing;
    State mArrived;
    State mStandby;
    State mFinish;
    RPBsbFielder* mpFielder;
    int mStage;
    f32 mTimer;
    bool mFlag;
};

#endif
