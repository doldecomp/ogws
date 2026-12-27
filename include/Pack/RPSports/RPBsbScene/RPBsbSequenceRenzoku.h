#ifndef RP_BSB_SEQUENCE_RENZOKU_H
#define RP_BSB_SEQUENCE_RENZOKU_H
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceBase.h>

class RPBsbBatting2D;

class RPBsbSequenceRenzoku : public RPBsbSequenceBase {
public:
    class State {
    public:
        typedef void (RPBsbSequenceRenzoku::*Action)(State*);
        State() : mpOwner(NULL), mEnter(NULL), mUpdate(NULL) {}
        virtual ~State();
        virtual void Enter();
        virtual void Update();
        void Set(RPBsbSequenceRenzoku* owner, Action enter, Action update) {
            mpOwner = owner;
            mEnter = enter;
            mUpdate = update;
        }
    private:
        RPBsbSequenceRenzoku* mpOwner;
        Action mEnter;
        Action mUpdate;
    };

    RPBsbSequenceRenzoku();
    virtual ~RPBsbSequenceRenzoku();
    virtual void Begin();
    virtual void Create(RPBsbSequenceArgs*);
    virtual void Load();
    virtual void Reset();
    virtual int Update(f32 step);
    virtual void UpdateScene();
    virtual void DrawOpaque();
    virtual void DrawShadow();
    virtual void Stop();
    virtual int GetScore();
    virtual void Finish();
    virtual void BeginPlay(void*);
    virtual void UpdatePlay(void*);
    virtual void BeginResult(void*);
    virtual void UpdateResult(void*);
    virtual void UpdateActors(f32 step);
    virtual void BeginSetup(State*);
    virtual void UpdateSetup(State*);
    virtual void BeginPitch(State*);
    virtual void UpdatePitch(State*);
    virtual void BeginBatting(State*);
    virtual void UpdateBatting(State*);
    virtual void BeginWait(State*);
    virtual void UpdateWait(State*);

private:
    enum { BallCount = 50, BatterCount = 4 };
    void SetupTraining();
    void UpdateBalls(f32 step);
    void PlayCombo(int combo) DECOMP_DONT_INLINE;

    State mSetup;
    State mPitch;
    State mBatting;
    State mWait;
    int mUnk1C4;
    RPBsbBatting2D* mpHud;
    RPBsbTrainingBall* mpBalls;
    int mPitches;
    int mHits;
    int mCombo;
    int mBestCombo;
    int mBallIndex;
    f32 mComboTotal;
};
#endif
