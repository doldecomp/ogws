#ifndef RP_BSB_CAMERA_H
#define RP_BSB_CAMERA_H
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsbCameraData.h>

class RPBsbCamera;
class RPBsbTrainingBall;
class RPBsbTrainingBatter;
extern "C" void fn_80278AF4(RPBsbCamera*, int);

class RPBsbCameraState {
public:
    typedef void (RPBsbCamera::*Action)(RPBsbCameraState*);
    virtual ~RPBsbCameraState();
    virtual void Enter();
    virtual void Update();
private:
    RPBsbCamera* mpOwner;
    Action mEnter, mUpdate;
};

class RPBsbCamera : public RPBsbStateMachine, public RPUtlObjBase {
    friend void fn_80278AF4(RPBsbCamera*, int);
public:
    virtual ~RPBsbCamera();
    virtual void Begin();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x20();
    virtual void Stop();

    virtual void State87B0(RPBsbCameraState*);
    virtual void State867C(RPBsbCameraState*);
    virtual void BeginTrack(RPBsbCameraState*);
    virtual void State8528(RPBsbCameraState*);
    virtual void BeginOffset(RPBsbCameraState*);
    virtual void State80E4(RPBsbCameraState*);
    virtual void BeginPan(RPBsbCameraState*);
    virtual void State7D0C(RPBsbCameraState*);
    virtual void BeginTransition(RPBsbCameraState*);
    virtual void State7990(RPBsbCameraState*);
    virtual void BeginStatic(RPBsbCameraState*);
    virtual void State788C(RPBsbCameraState*);
    virtual void State764C(RPBsbCameraState*);
    virtual void State7408(RPBsbCameraState*);
    virtual void SelectPreset(RPBsbCameraState*);
    virtual void BeginZoom(RPBsbCameraState*);
    virtual void State721C(RPBsbCameraState*);
    virtual void State6E98(RPBsbCameraState*);
    virtual void State6BB0(RPBsbCameraState*);
    virtual void State6A88(RPBsbCameraState*);
    virtual void State6964(RPBsbCameraState*);
    virtual void State685C(RPBsbCameraState*);
    virtual void State632C(RPBsbCameraState*);
    virtual void UpdateZoom(RPBsbCameraState*);
    virtual void State5F38(RPBsbCameraState*);
    virtual void State5E34(RPBsbCameraState*);
    virtual void State5C80(RPBsbCameraState*);
    virtual void OrbitTarget(RPBsbCameraState*);

    void SetBall(RPBsbTrainingBall* ball) { mpBall = ball; }
    void SetBatter(RPBsbTrainingBatter* batter) { mpBatter = batter; }
    void SetCelebrate() { flag20D = true; }
    static RPBsbCameraData* FindPreset(int id);
    void SelectPrimary(int, int);
    void SelectSecondary(int, int);
    bool IsTransitionComplete();
    void SetDepthOfField(bool);

private:
    u8 pad40[0x204 - 0x40];
    int mode, view;
    bool flag20C, flag20D, depthOfField;
    f32 timer, scale;
    nw4r::math::VEC3 pivot, unk224, target;
    u8 pad23C[0x26c - 0x23c];
    RPBsbCameraData* data;
    class RPBsbTrainingBall* mpBall;
    class RPBsbTrainingBatter* mpBatter;
    int unk278;
    u8 pad27C[8];
    nw4r::math::VEC3 offset;
    u8 pad290[0x2ac - 0x290];
    int phase;
    f32 elapsed;
    u8 pad2B4[0x2cc - 0x2b4];
    nw4r::math::VEC3 startPosition, startTarget;
    f32 progress, rate;
    u8 pad2EC[0x314 - 0x2ec];
    f32 zoom, zoomSpeed;
    RPBsbCameraData primary, secondary;
    u8 pad38C[0x3a4 - 0x38c];
    f32 angle, unk3A8;
    f32 duration;
};
#endif
