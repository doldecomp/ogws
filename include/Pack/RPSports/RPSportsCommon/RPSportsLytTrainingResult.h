#ifndef RP_SPORTS_LYT_TRAINING_RESULT_H
#define RP_SPORTS_LYT_TRAINING_RESULT_H
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
struct TrainingResultStateData {
    u8 data[0x28];
};
class RPSportsLytTrainingResult;
class TrainingResultState {
public:
    typedef void (RPSportsLytTrainingResult::*Callback)();
    virtual ~TrainingResultState();
    virtual void Begin();
    virtual void Update();
    RPSportsLytTrainingResult* owner;
    Callback begin, update;
};
class RPSportsLytTrainingResult : public TrainingResultStateData {
public:
    virtual ~RPSportsLytTrainingResult();
    virtual void UpdateState();
    virtual void ExitState();
    virtual void OnChange();
    void LoadResource(EGG::Archive*, RPSysMessage*);
    void Reset();
    void Calculate();
    void Draw();
    void Start();
    bool IsFinished();
    void BeginOpen();
    void UpdateOpen();
    void BeginRecord();
    void BeginWait();
    void Wait();
    void BeginChoice();
    void UpdateChoice();
    void BeginPrompt();
    void UpdatePrompt();
    void BeginClose();
    void UpdateClose();
    void BeginClosingLayout();
    void UpdateClosingLayout();
    void BeginDone();
    void UpdateDone();
    void FlashMedal();

private:
    struct Menu {
        void* vtable;
        u8 unk04[12];
        int choice;
        u8 unk14[12];
    } menu;
    u8 states[9][0x20];
    RPSysMessage* message;
    RPSysLayout* layout;
    RPSysLytAnmObj* animations[8];
    nw4r::lyt::Pane* panes[11];
    u8 unk1C0[0x224 - 0x1C0];
    RPSysEffect* effects[9];
    int phase, scoreFormat, choice, medal;
    f32 timer;
    bool menuActive, visible;
    nw4r::math::VEC3 GetMedalPosition() const;
};
#endif
