#ifndef RP_BSB_JUDGE_SEQUENCE_H
#define RP_BSB_JUDGE_SEQUENCE_H
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceBase.h>

struct RPBsbJudgeContext;
class RPBsbJudgeTask;

class RPBsbJudgeSequence : public RPBsbStateMachine {
public:
    class StateBase {
    public:
        virtual ~StateBase() {}
        virtual void Enter() = 0;
        virtual void Update() = 0;
    };

    class State : public StateBase {
    public:
        typedef void (RPBsbJudgeSequence::*Action)(State*);
        State() : mpOwner(NULL), mEnter(NULL), mUpdate(NULL) {}
        virtual ~State();
        virtual void Enter();
        virtual void Update();
        void Set(RPBsbJudgeSequence* owner, Action enter, Action update) {
            mpOwner = owner;
            mEnter = enter;
            mUpdate = update;
        }
    private:
        RPBsbJudgeSequence* mpOwner;
        Action mEnter;
        Action mUpdate;
    };

    RPBsbJudgeSequence();
    virtual ~RPBsbJudgeSequence();
    virtual void Begin();
    virtual void Create(RPBsbJudgeContext*);
    virtual void Reset();
    virtual void BeginStart(State*);
    virtual void UpdateStart(State*);
    virtual void BeginFielding(State*);
    virtual void UpdateFielding(State*);
    virtual void BeginTeams(State*);
    virtual void UpdateTeams(State*);
    virtual void BeginContact(State*);
    virtual void UpdateContact(State*);
    virtual void BeginPlay(State*);
    virtual void UpdatePlay(State*);
    virtual void BeginWait(State*);
    virtual void UpdateWait(State*);
    virtual void BeginFlight(State*);
    virtual void UpdateFlight(State*);
    virtual void BeginRunner(State*);
    virtual void UpdateRunner(State*);
    virtual void BeginScore(State*);
    virtual void UpdateScore(State*);
    virtual void BeginOutcome(State*);
    virtual void UpdateOutcome(State*);
    virtual void BeginCleanup(State*);
    virtual void UpdateCleanup(State*);
    virtual void BeginDone(State*);
    virtual void UpdateDone(State*);
    virtual void BeginFinish(State*);
    virtual void UpdateFinish(State*);
    int IsDone();

private:
    State mStart;
    State mFielding;
    State mTeams;
    State mContact;
    State mPlay;
    State mWait;
    State mFlight;
    State mRunner;
    State mScore;
    State mOutcome;
    State mCleanup;
    State mDone;
    State mFinish;
    RPBsbJudgeContext* mpContext; // at 0x1CC
    int mStage;
    f32 mTimer;
    f32 mDelay;
    f32 mStep;
    RPBsbJudgeTask* mpTasks[5];
};

#endif
