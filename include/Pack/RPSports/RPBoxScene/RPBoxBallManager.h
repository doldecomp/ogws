#ifndef RP_BOX_BALL_MANAGER_H
#define RP_BOX_BALL_MANAGER_H
#include <Pack/RPSports/RPBoxScene/RPBoxObjManager.h>
#include <Pack/RPSports/RPBoxScene/RPBoxMiiManager.h>
#include <nw4r/math.h>

class RPBoxBall;
struct BoxBallStateData {
    int current, next, previous, last;
    f32 frame, priorFrame;
    int counter;

    void Init() {
        current = previous = last = next = -1;
        frame = priorFrame = 0;
        counter = 0;
    }
    void Reset() {
        Init();
        current = next = 0;
    }
};

struct BoxBallManagerState : BoxBallStateData {
    BoxBallManagerState() { Init(); }
    virtual ~BoxBallManagerState();
};

class RPBoxBallManager : public RPUtlDohObjBase, public BoxTarget {
public:
    RPBoxBallManager();
    virtual ~RPBoxBallManager();
    virtual void Create();
    virtual void LoadResource();
    virtual void Reset();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void Start();
    virtual void Stop();
    virtual bool IsDone() const;
    void TestField(BoxManagedObject* field);
    void TestPlayer(BoxDirectorPlayer* player);
    void TestBalls();
    void UpdatePhysics();

private:
    struct Slot {
        int type;
        f32 time;
        int unknown;
    };
    int unknown20;
    RPBoxBall* balls[128];
    BoxBallManagerState state;
    u8 count;
    Slot slots[4];
    u8 pad[0x290 - 0x278];
    int index[2];
    nw4r::math::MTX34 matrices[2];
    nw4r::math::VEC3 positions[2], directions[2];
    bool ready;
    u16 delay, timer, shots;
    f32 frame;
    u16 unknown334, misses;
    f32 speed;
    int mode;
    bool ended;
};
#endif
