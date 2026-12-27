#ifndef RP_GOL_PHASE_BASE_H
#define RP_GOL_PHASE_BASE_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

class RPGolPhaseObject : public RP_DEBUG_STUB_1 {};

class RPGolPhaseBase : public RPGolPhaseObject {
public:
    virtual ~RPGolPhaseBase() = 0;
    virtual void Update() = 0;

    void ResetPhase();
    void BeginFrame();
    bool IsCurrent() const;
    bool CheckStep();
    bool NextStep();
    bool WaitFrames(int frames, bool skip);
    bool WaitWhile(bool active, bool skip);

    void StartWipe();
    bool IsWipeDone() const;
    void StartPlayerIntro();
    bool IsPlayerIntroDone() const;
    void ShowStart(int mode);
    bool IsStartDone() const;
    void ShowFinish();
    bool IsFinishDone() const;
    bool IsATriggered() const;
    void FinishTraining(int score, int first, int second);

private:
    bool Wait(int frames, bool active, bool skip);

    int mStep;
    int mCurrent;
    bool mEntering;
    int mRemaining;
};

#endif
