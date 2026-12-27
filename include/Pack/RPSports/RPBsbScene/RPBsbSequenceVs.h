#ifndef RP_BSB_SEQUENCE_VS_H
#define RP_BSB_SEQUENCE_VS_H
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceBase.h>
class RPBsbFielder;
class RPBsbFielderManager;
class RPBsbRunnerManager;
class RPBsbBatterManager;
class RPBsbVsGate : public RPUtlObjBase {
public:
    virtual ~RPBsbVsGate();
    virtual void Reset();
    virtual int Update();
    void StartWait(int mode);
    bool IsDone() const;
    bool IsWaiting() const;

private:
    int state;
    f32 timer;
    u32 unk1C;
    u8 alternate;
};
class RPBsbSequenceVs : public RPBsbSequenceBase {
public:
    class State {
    public:
        typedef void (RPBsbSequenceVs::*Action)(State*);
        State() : mpOwner(NULL), mEnter(NULL), mUpdate(NULL) {}
        virtual ~State();
        virtual void Enter();
        virtual void Update();
        void Set(RPBsbSequenceVs* owner, Action enter, Action update) {
            mpOwner = owner;
            mEnter = enter;
            mUpdate = update;
        }

    private:
        RPBsbSequenceVs* mpOwner;
        Action mEnter;
        Action mUpdate;
    };
    RPBsbSequenceVs();
    virtual ~RPBsbSequenceVs();
    virtual void Begin();
    virtual void Create(RPBsbSequenceArgs*);
    virtual void Load();
    virtual void Reset();
    virtual int Update(f32);
    virtual void UpdateScene();
    virtual void DrawBefore();
    virtual void DrawShadow();
    virtual void VF_0x40();
    virtual void DrawExtra();
    virtual void Stop();
    virtual int GetScore();
    virtual void Finish();
    virtual void VF_0x54();
    virtual void VF_0x6C();
    virtual void VF_0x70();
    virtual void VF_0x84();
    virtual void VF_0x88();
    virtual void UpdateCamera(void*);
    virtual void BeginSetup(State*);
    virtual void UpdateSetup(State*);
    virtual void BeginPitch(State*);
    virtual void UpdatePitch(State*);
    virtual void BeginFlight(State*);
    virtual void UpdateFlight(State*);
    virtual void BeginJudge(State*);
    virtual void UpdateJudge(State*);
    virtual void BeginResultScreen(State*);
    virtual void UpdateResultScreen(State*);
    virtual void BeginEnd(State*);
    virtual void UpdateEnd(State*);
    void UpdateScore();
    void ReturnToBase();
    void SetCameras();
    void ShowPitcher();
    void RestorePitcher();
    void SetRunnerCamera();
    void BeginFielding();
    void SetPitcherVisibility(int, int);
    void ShowNotice();
    void HideNotice();

private:
    State setup, pitch, flight, judge, result, end, done;
    int side, team;
    u8 unk22C[0x274 - 0x22C];
    bool unk274;
    RPBsbStateMachine* judgeSequence;
    RPUtlObjBase* hud[7];
    void* unk298[2];
    void* unk2A0[2];
    RPBsbFielder* fielders[2];
    RPBsbFielderManager* fielderMgr;
    RPBsbRunnerManager* runnerMgr;
    RPBsbBatterManager* batterMgr;
    RPBsbVsGate* gate;
};
#endif
