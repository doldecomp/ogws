#ifndef RP_BSB_SEQUENCE_UCHIWAKE_H
#define RP_BSB_SEQUENCE_UCHIWAKE_H
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceBase.h>
#include <nw4r/math.h>

class RPBsbAreaHit2D;
class RPBsbResult2D;
class RPBsbLytAreaHit;
class RPBsbLytResult;
class RPBsbTargetModel;

class RPBsbSequenceUchiwake : public RPBsbSequenceBase {
public:
    class State {
    public:
        typedef void (RPBsbSequenceUchiwake::*Action)(State*);
        State() : mpOwner(NULL), mEnter(NULL), mUpdate(NULL) {}
        virtual ~State();
        virtual void Enter();
        virtual void Update();
        void Set(RPBsbSequenceUchiwake* owner, Action enter, Action update) {
            mpOwner = owner;
            mEnter = enter;
            mUpdate = update;
        }
    private:
        RPBsbSequenceUchiwake* mpOwner;
        Action mEnter;
        Action mUpdate;
    };

    RPBsbSequenceUchiwake();
    virtual ~RPBsbSequenceUchiwake();
    virtual void Begin();
    virtual void Create(RPBsbSequenceArgs*);
    virtual void Load();
    virtual void Reset();
    virtual int Update(f32 step);
    virtual void UpdateScene();
    virtual void DrawOpaque();
    virtual void DrawTranslucent();
    virtual void DrawShadow();
    virtual void DrawExtra();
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
    void SetupTraining();
    void SetTarget(int target);
    void ScoreHit(const nw4r::math::VEC3& position, int target);
    void UpdateMarker(const nw4r::math::VEC3& ball, const nw4r::math::VEC3& position);

    State mSetup;
    State mPitch;
    State mBatting;
    State mFlight;
    State mOutcome;
    State mWait;
    RPBsbAreaHit2D* mpHud;
    RPBsbResult2D* mpResult;
    RPBsbLytAreaHit* mpLayout;
    RPBsbLytResult* mpResultLayout;
    u32 mUnk214;
    nw4r::math::MTX34 mTransform;
    nw4r::math::VEC3 mScale;
    int mPitches;
    int mTarget;
    int mHit;
    bool mMiss;
    bool mTracking;
    nw4r::math::VEC3 mPosition;
    int mScore;
    int mError;
    f32 mUnk278;
    RPBsbTargetModel* mpModels[5];
};
#endif
