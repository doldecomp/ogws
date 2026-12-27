#ifndef RP_BSB_TRAINING_H
#define RP_BSB_TRAINING_H
#include <Pack/RPSports/RPBsbScene/RPBsbCtrl.h>
#include <Pack/RPSports/RPBsbScene/RPBsbAvatar.h>
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceBase.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>

class RPBsbTrainingBatter;

class RPBsbBatterState {
public:
    typedef void (RPBsbTrainingBatter::*Action)(RPBsbBatterState*);
    virtual ~RPBsbBatterState();
    virtual void Enter();
    virtual void Update();
    RPBsbTrainingBatter* owner;
    Action enter;
    Action update;
};

class RPBsbTrainingBatter : public RPBsbAvatar {
public:
    RPBsbTrainingBatter();
    virtual ~RPBsbTrainingBatter();
    virtual void Begin();
    virtual void Update(f32 step);
    void StartSwing();
    nw4r::math::VEC3 GetBallPosition() const;
    nw4r::math::VEC3 GetBatOffset() const;
    nw4r::math::VEC3 GetSwingRotation(const nw4r::math::VEC3& input) const;
    nw4r::math::VEC3 GetSwingOffset(const nw4r::math::VEC3& input) const;
    bool IsInZone() const;
    void BeginReady(RPBsbBatterState*);
    void BeginSwing(RPBsbBatterState*);
    void BeginFollow(RPBsbBatterState*);
    void BeginReturn(RPBsbBatterState*);
    void InitPlayer(int player) {
        mPlayerType = 0;
        SetTeam(player, RPSportsPlayerMgr::GetInstance()->GetChannel(player));
        mUnk114 = 0;
        Configure();
    }
    void SetStart(const nw4r::math::VEC3& pos) {
        mStartPosition.x = pos.x;
        mStartPosition.y = pos.y;
        mStartPosition.z = pos.z;
    }
    void ClearLink() { mpLink = NULL; }
    void SetHand(u8 left) { mLeftHanded = left; }

    u8 unk155[0x168 - 0x155];
    RPBsbBatterState states[8];
    u8 unk268[0x10];
    f32 elapsed;
    u8 unk27C[4];
    u8 GetHand() const { return mLeftHanded; }

    bool hit;
    u8 unk281;
    bool enabled;
    u8 unk283;
    bool flag284;
    u8 unk285;
    bool flag286;
    u8 unk287[0x28C - 0x287];
    f32 rangeX;
    f32 rangeY;
    f32 rangeZ;
    f32 frame;
    f32 rate;
    u8 unk2A0[8];
    void* bat;
    u8 unk2AC[8];
    RPBsbPitcher* pitcher;
    nw4r::math::VEC3 contact;
    u8 unk2C4[0x400 - 0x2C4];
    nw4r::math::MTX34 swing;
    nw4r::math::MTX34 wrist;
    f32 weight;
    u8 unk464[0x4D0 - 0x464];
    int results[3];
    u8 unk4DC[0x14];
};


struct GameScore {
    virtual ~GameScore();
    int GetRuns(int team, int inning) const;
    int Total(int team) const;
    int GetInnings() const;
    int balls, strikes, outs;
    int runs[2][10];
    int inning;
    int side;
    void ClearRuns() {
        for (int i = 0; i < 2; ++i)
            for (int j = 0; j < 9; ++j)
                runs[i][j] = 0;
    }
    GameScore() { ClearRuns(); }
};

class RPBsbTrainingBall;

struct RPBsbPitchView : public RPBsbStateMachine {
    class StateBase {
    public:
        virtual ~StateBase() {}
        virtual void Enter() = 0;
        virtual void Update() = 0;
    };

    class State : public StateBase {
    public:
        typedef void (RPBsbPitchView::*Action)(State*);
        State() : mpOwner(NULL), mEnter(NULL), mUpdate(NULL) {}
        virtual ~State();
        virtual void Enter();
        virtual void Update();
        void Set(RPBsbPitchView* owner, Action enter, Action update) {
            mpOwner = owner;
            mEnter = enter;
            mUpdate = update;
        }
    private:
        RPBsbPitchView* mpOwner;
        Action mEnter;
        Action mUpdate;
    };

    RPBsbPitchView();
    virtual ~RPBsbPitchView();
    virtual void Begin();
    virtual void EnterIdle(State*);
    virtual void UpdateIdle(State*);
    virtual void EnterWait(State*);
    virtual void UpdateWait(State*);
    virtual void EnterPitch(State*);
    virtual void UpdatePitch(State*);
    virtual void EnterPlay(State*);
    virtual void UpdatePlay(State*);
    virtual void EnterResult(State*);
    virtual void UpdateResult(State*);
    virtual void EnterFinish(State*);
    virtual void UpdateFinish(State*);

    void ResetGame();
    void StartPitch();
    void UpdatePitchView();
    void EndPitch();
    void SwitchSides();
    void ResetCount();
    int GetPoints(int team) const;
    void AddPoints(int team, int points);
    nw4r::math::VEC3 GetBallPosition() const;

    State idle, wait, pitch, play, result, finish;
    void* camera;
    RPBsbSequenceBase* owner;
    u8 unkF4[0x160 - 0xF4];
    nw4r::math::VEC3 position;
    int unk16C;
    bool unk170, unk171, unk172;
    int unk174;
    int points[2];
    GameScore* score;
    RPBsbTrainingBall* ball;
    u32 flags;
};

#endif
