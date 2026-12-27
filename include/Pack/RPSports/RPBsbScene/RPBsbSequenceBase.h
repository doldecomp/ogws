#ifndef RP_BSB_SEQUENCE_BASE_H
#define RP_BSB_SEQUENCE_BASE_H
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>

class RPBsbFeet2D;
class RPBsbGameText2D;
class RPBsbCamera;
class RPBsbCtrl;
class RPBsbNotice;
class RPBsbMessage;
class RPBsbPitcher;
class RPBsbSoundActor;
class RPBsbTrainingBatter;
class RPBsbTrainingBall;
struct RPBsbPitchView;
struct RPBsbTrainingPitch;


class RPBsbReplay : public RPUtlObjBase {
public:
    virtual ~RPBsbReplay();
    virtual void Reset();
    virtual int Update();
    void Cancel();
    void Begin(void* batter, RPBsbTrainingBall* ball, void* pitch);

private:
    int mState;
    f32 mTimer;
    RPBsbPitchView* mpView;
    void* mpBatter;
    RPBsbTrainingBall* mpBall;
    void* mpPitch;
    RPBsbField* mpField;
    RPBsbGameText2D* mpText;
    friend class RPBsbSequenceBase;
};

struct RPBsbSequenceArgs {
    RPBsbField* field;
    RPBsbRemote* remotes;
    u8 unk_0x8[8];
    int mode;
    int unk14;
    f32 level;
};

class RPBsbSequenceBase : public RPBsbStateMachine {
public:
    RPBsbSequenceBase();
    virtual ~RPBsbSequenceBase();
    virtual void Create(RPBsbSequenceArgs*);
    virtual void Load();
    virtual void Reset();
    virtual int Update(f32);
    virtual void UpdateScene();
    virtual void SysDraw();
    virtual void DrawBefore();
    virtual void DrawOpaque();
    virtual void DrawTranslucent();
    virtual void DrawShadow();
    virtual void VF_0x40();
    virtual void DrawExtra();
    virtual void Stop();
    virtual int GetScore();
    virtual void Finish();
    virtual void VF_0x54();
    virtual void VF_0x58();
    virtual void VF_0x5C();
    virtual void VF_0x60();
    virtual void VF_0x64();
    virtual void VF_0x68();
    virtual void VF_0x6C();
    virtual void VF_0x70();
    virtual void BeginPlay(void*);
    virtual void UpdatePlay(void*);
    virtual void BeginResult(void*);
    virtual void UpdateResult(void*);
    virtual void VF_0x84();
    virtual void VF_0x88();
    virtual void UpdateActors(f32);
    virtual void UpdateCamera(void*);

    void ResetCameras();
    void ShowWipe(int channel, int side, int sound);
    void ShowWipe5();
    void ShowWipe4();
    void ShowWipe7();
    void ShowWipe6();
    bool CheckFoul(RPBsbTrainingBall*, int);
    void UpdateBall(RPBsbTrainingBall*, f32);
    f32 GetDamping() const;
    void UpdateClock(f32 step);
    f32 GetDistanceScale();
    bool IsBelowField(const nw4r::math::VEC3*);
    void ShowDistance(RPBsbFeet2D*, RPBsbTrainingBall*);
    void PlaySound(int);
    void PlayFanfare(u32);
    void PlayResultSound(int);
    void PlayHitSound(int);

    u8 mStartState[0x20];
    u8 unk4C[0xAC - 0x4C];
    u8 mResultState[0x20];
    u8 mDoneState[0x20];
    RPBsbReplay* mpReplay;
    f32 mStep;
    f32 mClock;
    f32 mTimer;
    int mStage;
    RPBsbSequenceArgs* mpArgs;
    RPBsbGameText2D* mpText;
    RPBsbCamera* mpCamera;
    RPBsbCamera* mpSecondCamera;
    RPBsbRemote* mpRemote;
    u8 unk114[4];
    RPBsbPitchView* mpView;
    RPBsbPitcher* mpPitcher;
    RPBsbTrainingBatter* mpBatter;
    RPBsbTrainingBatter* mpBatters;
    RPBsbTrainingBall* mpBall;
    RPBsbCtrl* mControls[2];
    RPBsbSoundActor* mpSound;
    RPBsbMessage* mpMessage;
    RPBsbNotice* mpNotice;
    void* context;
};

#endif
