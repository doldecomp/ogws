#ifndef RP_BSB_CTRL_H
#define RP_BSB_CTRL_H
#include <Pack/RPSports/RPBsbScene/RPBsbRemote.h>

class RPBsbAvatar;
class RPBsbTrainingBall;
struct RPBsbSequenceArgs;
struct RPBsbPitchResult;

class RPBsbCtrl {
public:
    RPBsbCtrl()
        : args(NULL), pitcher(NULL), batter(NULL), other(NULL), ball(NULL),
          power(0.0f), state(0), pitchType(1), flag24(false), left(false),
          style(false), angle(0.0f), active(0), phase(0), unk34(0), mode(0),
          flag3C(false), flag3D(false), timer(0.0f) {}
    virtual ~RPBsbCtrl();
    virtual void Reset();
    virtual void Update(f32 step) = 0;
    virtual void Finish() = 0;
    virtual void VF_0x18();
    virtual bool IsCpu() = 0;
    virtual void Start();
    virtual void BeginPitch() = 0;
    virtual void BeginZ(const EGG::Vector3f&) = 0;
    virtual EGG::Vector3f GetAccel(int) = 0;
    virtual EGG::Vector3f SampleAccel(f32) = 0;
    virtual f32 GetPower() = 0;
    virtual f32 GetStrength() = 0;
    virtual f32 AverageY() = 0;
    virtual f32 CalcAngle(f32) = 0;
    virtual f32 ScalePower(f32, f32) = 0;
    virtual f32 GetScale() = 0;
    virtual f32 GetProgress() = 0;
    virtual RPBsbPitchResult GetResult(void*);
    virtual bool IsEnabled() = 0;
    virtual void Rumble(int) = 0;
    virtual void Prepare(void*) = 0;
    void SetMode(int);
    void SetPitcher(RPBsbAvatar*);

    RPBsbSequenceArgs* args;
    RPBsbAvatar* pitcher;
    RPBsbAvatar* batter;
    RPBsbCtrl* other;
    RPBsbTrainingBall* ball;
    f32 power;
    int state;
    int pitchType;
    u8 flag24;
    u8 left;
    bool style;
    f32 angle;
    int active;
    int phase;
    int unk34;
    int mode;
    bool flag3C;
    bool flag3D;
    f32 timer;
};

struct RPBsbTrainingPitch : public RPBsbCtrl {
    RPBsbTrainingPitch();
    void PitchToTarget();
    void PitchHomeRun(u8 hand, int level);
    virtual ~RPBsbTrainingPitch();
    virtual void Reset();
    virtual void Update(f32 step);
    virtual void Finish();
    virtual void VF_0x18();
    virtual bool IsCpu();
    virtual void Start();
    virtual void BeginPitch();
    virtual void BeginZ(const EGG::Vector3f&);
    virtual EGG::Vector3f GetAccel(int);
    virtual EGG::Vector3f SampleAccel(f32);
    virtual f32 GetPower();
    virtual f32 GetStrength();
    virtual f32 AverageY();
    virtual f32 CalcAngle(f32);
    virtual f32 ScalePower(f32, f32);
    virtual f32 GetScale();
    virtual f32 GetProgress();
    virtual bool IsEnabled();
    virtual void Rumble(int);
    virtual void Prepare(void*);

    int unk44;
    RPBsbTrainingBall* testBall;
    int history[10];
    int count;
    int unk78;
    f32 pitchPower;
    f32 unk80;
    f32 pitchAngle;
};

class RPBsbTrainingInput : public RPBsbCtrl {
public:
    explicit RPBsbTrainingInput(RPBsbRemote*);
    virtual ~RPBsbTrainingInput();
    virtual void Update(f32 step);
    virtual void Finish();
    virtual bool IsCpu();
    virtual void BeginPitch();
    virtual void BeginZ(const EGG::Vector3f&);
    virtual EGG::Vector3f GetAccel(int);
    virtual EGG::Vector3f SampleAccel(f32);
    virtual f32 GetPower();
    virtual f32 GetStrength();
    virtual f32 AverageY();
    virtual f32 CalcAngle(f32);
    virtual f32 ScalePower(f32, f32);
    virtual f32 GetScale();
    virtual f32 GetProgress();
    virtual bool IsEnabled();
    virtual void Rumble(int);
    virtual void Prepare(void*);
    virtual int SelectType();
    void SetPeakPower(f32*);

    RPBsbRemote* remote;
    int unk48;
    bool flag4C;
};

#endif
