#ifndef RP_BOX_LIFE_RING_H
#define RP_BOX_LIFE_RING_H
#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <nw4r/math.h>

class RPGrpView;
class RPGrpCamera;
class RPSysEffect;
class RPBoxLifeSegment;

class RPBoxLifeRing : public RP_DEBUG_STUB_1, public IRPSysHostIOSocket {
public:
    virtual ~RPBoxLifeRing();
    virtual void Create(u32 scene, int color);
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();
    virtual void SetPosition(RPGrpView* view, const nw4r::math::VEC2& pos, f32 offset);
    void SetVisible(bool visible);
    void Show(f32 life, f32 previous);
    void Hide(int mode);
    bool Clamp(nw4r::math::VEC2& pos, const nw4r::math::VEC2& size,
               const nw4r::math::VEC2& halfScreen) const DECOMP_DONT_INLINE;
    void SetLife(f32 life, f32 previous);
    void SetScale(f32 scale);
    void RemoveSegment();
    void AddSegment();

private:
    void Enable(bool value);
    void SetAlpha(u8 value);
    RPSysEffect* base;
    RPBoxLifeSegment* segments[10];
    bool visible, clipped;
    nw4r::math::VEC3 position;
    f32 scale;
    bool right;
    int state;
    nw4r::math::MTX34 world;
    RPGrpCamera* camera;
    int color, timer, index, goal, mode;
};
#endif
