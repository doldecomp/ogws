#ifndef RP_BSB_DRAW_MANAGER_H
#define RP_BSB_DRAW_MANAGER_H
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceManager.h>

class RPGrpCamera;
class RPGrpScreen;
class RPBsbDrawManager;

struct CameraSetup {
    RPGrpCamera* cameras[2];
    void* screens[2];
    u8 order[4];
    u8 flags;
};

class RPBsbDrawState {
public:
    typedef void (RPBsbDrawManager::*Action)(RPBsbDrawState*);
    RPBsbDrawState() : mpOwner(NULL), mEnter(NULL), mUpdate(NULL) {}
    virtual ~RPBsbDrawState();
    virtual void Enter();
    virtual void Update();
    void Set(RPBsbDrawManager* owner, Action enter, Action update) {
        mpOwner = owner;
        mEnter = enter;
        mUpdate = update;
    }
private:
    RPBsbDrawManager* mpOwner;
    Action mEnter;
    Action mUpdate;
};

class RPBsbDrawManager : public RPBsbStateMachine, public RPUtlObjBase {
public:
    static void Create();
    static void Destroy();
    RPBsbDrawManager();
    virtual ~RPBsbDrawManager();
    virtual void Begin();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x1C();
    virtual void Stop();
    virtual void BeginIdle(RPBsbDrawState*);
    virtual void UpdateIdle(RPBsbDrawState*);
    virtual void BeginSlide(RPBsbDrawState*);
    virtual void UpdateSlide(RPBsbDrawState*);
    virtual void BeginReturn(RPBsbDrawState*);
    virtual void UpdateReturn(RPBsbDrawState*);

    void ResetViews();
    static void GetCameraSetup(CameraSetup& setup, RPBsbDrawManager* draw);
    void EnableViews(bool main, bool inset);

    struct Frame {
        s16 x, y;
        u16 width, height;
        Frame() : x(0), y(0), width(0), height(0) {}
        void Read(RPGrpScreen* screen, int offset);
        void Apply(RPGrpScreen* screen) const;
    };

    RPBsbDrawState mIdle;
    RPBsbDrawState mSlide;
    RPBsbDrawState mReturn;
    int mUnkA0;
    f32 mTime;
    int mScreen;
    bool mEffects;
    RPGrpCamera* mpCameras[2];
    RPGrpScreen* mpScreens[3];
    Frame mFrom, mTo;
};

extern "C" RPBsbDrawManager* lbl_804BF840;

#endif
