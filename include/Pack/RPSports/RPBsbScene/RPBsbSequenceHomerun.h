#ifndef RP_BSB_SEQUENCE_HOMERUN_H
#define RP_BSB_SEQUENCE_HOMERUN_H
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceBase.h>
#include <nw4r/math.h>

class RPBsbFeet2D;
class RPBsbSpeed2D;
class RPBsbHomerun2D;
class RPBsbLytCommon;
class RPBsbLytHomerun;

class RPBsbSequenceHomerun : public RPBsbSequenceBase {
public:
    class State {
    public:
        typedef void (RPBsbSequenceHomerun::*Action)(State*);
        State() : mpOwner(NULL), mEnter(NULL), mUpdate(NULL) {}
        virtual ~State();
        virtual void Enter();
        virtual void Update();
        void Set(RPBsbSequenceHomerun* owner, Action enter, Action update) {
            mpOwner = owner;
            mEnter = enter;
            mUpdate = update;
        }
    private:
        RPBsbSequenceHomerun* mpOwner;
        Action mEnter;
        Action mUpdate;
    };

    RPBsbSequenceHomerun();
    virtual ~RPBsbSequenceHomerun();
    virtual void Begin();
    virtual void Create(RPBsbSequenceArgs*);
    virtual void Load();
    virtual void Reset();
    virtual int Update(f32 step);
    virtual void UpdateScene();
    virtual void Stop();
    virtual int GetScore();
    virtual void Finish();
    virtual void BeginPlay(void*);
    virtual void UpdatePlay(void*);
    virtual void BeginResult(void*);
    virtual void UpdateResult(void*);
    virtual void BeginSetup(State*);
    virtual void UpdateSetup(State*);
    virtual void BeginPitch(State*);
    virtual void UpdatePitch(State*);
    virtual void BeginBatting(State*);
    virtual void UpdateBatting(State*);
    virtual void BeginFlight(State*);
    virtual void UpdateFlight(State*);
    virtual void BeginOutcome(State*);
    virtual void UpdateOutcome(State*);
    virtual void BeginWait(State*);
    virtual void UpdateWait(State*);

private:
    enum { BatterCount = 4 };
    void RecordDistance(const nw4r::math::VEC3& position, bool homerun);

    State mSetup;
    State mPitch;
    State mBatting;
    State mFlight;
    State mOutcome;
    State mWait;
    RPBsbFeet2D* mpFeet;
    RPBsbSpeed2D* mpSpeed;
    RPBsbHomerun2D* mpHud;
    RPBsbLytCommon* mpCommon;
    RPBsbLytHomerun* mpLayout;
    int mUnk218;
    int mMode;
    int mPitches;
    int mHomeruns;
    int mLongest;
    int mDistance;
    f32 mScore;
    f32 mUnk234;
};
#endif
