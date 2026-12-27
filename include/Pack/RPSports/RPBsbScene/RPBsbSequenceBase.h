#ifndef RP_BSB_SEQUENCE_BASE_H
#define RP_BSB_SEQUENCE_BASE_H
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceManager.h>

class RPBsbGameText2D;
struct RPBsbSequenceCamera;
class RPBsbPitcher;
class RPBsbSoundActor;
class RPBsbTrainingBatter;
class RPBsbTrainingBall;
struct RPBsbPitchView;
struct RPBsbTrainingPitch;

class RPBsbField {
public:
    RPBsbField();
    virtual ~RPBsbField();
    virtual void VF_0xC();
    virtual void Init();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void Load();
    virtual void Reset();
    virtual void Update();
    virtual void UpdateScene();
    virtual void Draw();
    u8 unk_0x4[0x58 - 4];
    f32 mRate;
    bool mActive;
    u8 unk_0x5D[0x84 - 0x5D];
};

struct RPBsbSequenceArgs {
    RPBsbField* field;
    RPBsbRemote* remotes;
    u8 unk_0x8[8];
    int mode;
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

    u8 mStartState[0x20];
    u8 unk4C[0xAC - 0x4C];
    u8 mResultState[0x20];
    u8 mDoneState[0x20];
    void* mpReplay;
    f32 mStep;
    u8 unkF4[4];
    f32 mTimer;
    int mStage;
    RPBsbSequenceArgs* mpArgs;
    RPBsbGameText2D* mpText;
    RPBsbSequenceCamera* mpCamera;
    u8 unk10C[4];
    RPBsbRemote* mpRemote;
    u8 unk114[4];
    RPBsbPitchView* mpView;
    RPBsbPitcher* mpPitcher;
    RPBsbTrainingBatter* mpBatter;
    RPBsbTrainingBatter* mpBatters;
    RPBsbTrainingBall* mpBall;
    void* mpInput;
    RPBsbTrainingPitch* mpPitch;
    RPBsbSoundActor* mpSound;
    u8 unk138[8];
    void* context;
};

#endif
