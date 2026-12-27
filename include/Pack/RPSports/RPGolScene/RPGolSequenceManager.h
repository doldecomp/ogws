#ifndef RP_GOL_SEQUENCE_MANAGER_H
#define RP_GOL_SEQUENCE_MANAGER_H
#include <Pack/RPSports/RPGolScene/RPGolPhaseBase.h>

class RPGolBall;
class RPGolSequenceDebug;
class RPGolSequenceStroke;
class RPGolSequenceOnepat;
class RPGolSequenceNearpin;
class RPGolSequenceTarget;

class RPGolSequenceManager : public RPGolPhaseObject {
public:
    static void CreateInstance();
    static void DestroyInstance();
    RPGolSequenceManager();
    virtual ~RPGolSequenceManager();
    void Reset();
    void LoadResource();
    static void SetNextPhase(RPGolPhaseBase* phase);
    void Update();
    static void RecordTarget(int ball, int score, int value);
    static void ResetHint(bool show) DECOMP_DONT_INLINE;
    static void UpdateHint();
    static bool IsHintClosing();
    static bool IsHintInactive();
    static void ResetFrame();
    static int GetFrame();
    RPGolSequenceStroke* GetStroke() const { return mpStroke; }
    RPGolSequenceOnepat* GetOnepat() const { return mpOnepat; }

private:
    enum HintState { Inactive, WaitPress, WaitRelease, Opening, Visible, Closing };
    RPGolSequenceDebug* mpDebug;
    RPGolSequenceStroke* mpStroke;
    RPGolSequenceOnepat* mpOnepat;
    RPGolSequenceNearpin* mpNearpin;
    RPGolSequenceTarget* mpTarget;
    RPGolPhaseBase* mpCurrent;
    RPGolPhaseBase* mpNext;
    int mFrame;
    int mIdleFrames;
    bool mResetBalloons;
    HintState mHint;
};

extern RPGolSequenceManager* lbl_804BF920;

// Distinct phase types have separate Update methods in each sequence unit.
// Numbers follow the order of the phase objects within that sequence.
class RPGolSequenceDebug : public RPGolPhaseObject {
public:
    virtual ~RPGolSequenceDebug();

    struct Phase0 : RPGolPhaseBase {
        virtual void Update();
    } mPhase0;
    struct Phase1 : RPGolPhaseBase {
        virtual void Update();
    } mPhase1;
    struct Phase2 : RPGolPhaseBase {
        virtual void Update();
    } mPhase2;
    struct Phase3 : RPGolPhaseBase {
        virtual void Update();
    } mPhase3;
    struct Phase4 : RPGolPhaseBase {
        virtual void Update();
    } mPhase4;
};

class RPGolSequenceStroke : public RPGolPhaseObject {
public:
    virtual ~RPGolSequenceStroke();
    void RecordAces();
    void UpdateSkill();
    static int GetLie(RPGolBall* ball);

    struct Phase0 : RPGolPhaseBase {
        virtual void Update();
    } mPhase0;
    struct Phase1 : RPGolPhaseBase {
        virtual void Update();
    } mPhase1;
    struct Phase2 : RPGolPhaseBase {
        virtual void Update();
    } mPhase2;
    struct Phase3 : RPGolPhaseBase {
        virtual void Update();
    } mPhase3;
    struct Phase4 : RPGolPhaseBase {
        virtual void Update();
    } mPhase4;
    struct Phase5 : RPGolPhaseBase {
        virtual void Update();
    } mPhase5;
    struct Phase6 : RPGolPhaseBase {
        virtual void Update();
    } mPhase6;
    struct Phase7 : RPGolPhaseBase {
        virtual void Update();
    } mPhase7;
    struct Phase8 : RPGolPhaseBase {
        virtual void Update();
    } mPhase8;
    struct Phase9 : RPGolPhaseBase {
        virtual void Update();
    } mPhase9;
    struct Phase10 : RPGolPhaseBase {
        virtual void Update();
    } mPhase10;
    u8 mUnkE0[0xF8 - 0xE0];
};

class RPGolSequenceOnepat : public RPGolPhaseObject {
public:
    virtual ~RPGolSequenceOnepat();

    struct Phase0 : RPGolPhaseBase {
        virtual void Update();
    } mPhase0;
    struct Phase1 : RPGolPhaseBase {
        virtual void Update();
    } mPhase1;
    struct Phase2 : RPGolPhaseBase {
        virtual void Update();
    } mPhase2;
    struct Phase3 : RPGolPhaseBase {
        virtual void Update();
    } mPhase3;
    struct Phase4 : RPGolPhaseBase {
        virtual void Update();
    } mPhase4;
    struct Phase5 : RPGolPhaseBase {
        virtual void Update();
    } mPhase5;
    struct Phase6 : RPGolPhaseBase {
        virtual void Update();
    } mPhase6;
    struct Phase7 : RPGolPhaseBase {
        virtual void Update();
    } mPhase7;
    struct Phase8 : RPGolPhaseBase {
        virtual void Update();
    } mPhase8;
    struct Phase9 : RPGolPhaseBase {
        virtual void Update();
    } mPhase9;
    struct Phase10 : RPGolPhaseBase {
        virtual void Update();
    } mPhase10;
    void ShowLives() DECOMP_DONT_INLINE;
    void ShowResult() DECOMP_DONT_INLINE;

    f32 mDistance;
    int mPoint;
    int mUnkE8;
    int mLives;
    int mCourses[10];
    int mPoints[10];
};

class RPGolSequenceNearpin : public RPGolPhaseObject {
public:
    virtual ~RPGolSequenceNearpin();

    struct Phase0 : RPGolPhaseBase {
        virtual void Update();
    } mPhase0;
    struct Phase1 : RPGolPhaseBase {
        virtual void Update();
    } mPhase1;
    struct Phase2 : RPGolPhaseBase {
        virtual void Update();
    } mPhase2;
    struct Phase3 : RPGolPhaseBase {
        virtual void Update();
    } mPhase3;
    struct Phase4 : RPGolPhaseBase {
        virtual void Update();
    } mPhase4;
    struct Phase5 : RPGolPhaseBase {
        virtual void Update();
    } mPhase5;
    struct Phase6 : RPGolPhaseBase {
        virtual void Update();
    } mPhase6;
    struct Phase7 : RPGolPhaseBase {
        virtual void Update();
    } mPhase7;
    u8 mUnkA4[0x128 - 0xA4];
};

class RPGolSequenceTarget : public RPGolPhaseObject {
public:
    virtual ~RPGolSequenceTarget();

    struct Phase0 : RPGolPhaseBase {
        virtual void Update();
    } mPhase0;
    struct Phase1 : RPGolPhaseBase {
        virtual void Update();
    } mPhase1;
    struct Phase2 : RPGolPhaseBase {
        virtual void Update();
    } mPhase2;
    struct Phase3 : RPGolPhaseBase {
        virtual void Update();
    } mPhase3;
    struct Phase4 : RPGolPhaseBase {
        virtual void Update();
    } mPhase4;
    struct Phase5 : RPGolPhaseBase {
        virtual void Update();
    } mPhase5;
    struct Phase6 : RPGolPhaseBase {
        virtual void Update();
    } mPhase6;
    struct Phase7 : RPGolPhaseBase {
        virtual void Update();
    } mPhase7;
    u8 mUnkA4[0x130 - 0xA4];
};

#endif
