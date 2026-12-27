#ifndef RP_SPORTS_BSB_RUNNER_MANAGER_H
#define RP_SPORTS_BSB_RUNNER_MANAGER_H
#include <Pack/types_pack.h>

class RPBsbField;
class RPBsbFielder;
class RPBsbSequenceVs;

class RPBsbRunnerManager {
public:
    RPBsbRunnerManager();
    virtual ~RPBsbRunnerManager();
    virtual void Update(f32 delta);
    virtual void Draw();

    void SetField(RPBsbField* field);
    void SetRunner(int team, int index, RPBsbFielder* runner);
    void Reset();
    void ResetRunners();
    void UpdateTransform();
    void Advance(int batter, int bases, bool forced);
    bool HasFlaggedRunner() const;

private:
    enum { NUM_RUNNERS = 9 };

    int mState;                             // at 0x4
    int mTeam;                              // at 0x8
    f32 mTimer;                             // at 0xC
    bool mAdvancing;                        // at 0x10
    RPBsbFielder* mpRunners[NUM_RUNNERS];   // at 0x14
    RPBsbField* mpField;                    // at 0x38
    RPBsbSequenceVs* mpSequence;            // at 0x3C
};

#endif
