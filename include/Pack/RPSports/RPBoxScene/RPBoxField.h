#ifndef RP_BOX_FIELD_H
#define RP_BOX_FIELD_H
#include <Pack/RPSports/RPBoxScene/RPBoxMiiManager.h>
#include <Pack/RPGraphics/IRPGrpModelCallback.h>

class RPBoxCollider;
class RPBoxFieldCollider;
class RPGrpCaptureTexture;

class RPBoxRope : public IRPGrpModelCallback {
public:
    struct Point {
        Point();
        ~Point();
        nw4r::math::VEC3 position;
        Vec rest;
        Vec velocity;
        Vec acceleration;
    };

    explicit RPBoxRope(u8 index);
    virtual ~RPBoxRope();
    virtual void EditWorldMtx(RPGrpModel* model);
    void Reset();

    u8 mIndex;
    RPGrpModel* mpModels[2];
    Point mPoints[9];
    Vec mAxis;
    Vec mUp;
};

class RPBoxFieldState {
public:
    int state;
    int next;
    int last;
    int previous;
    f32 time;
    f32 lastTime;
    int counter;

    RPBoxFieldState() {
        next = -1;
        state = last = previous = -1;
        time = lastTime = 0.0f;
        counter = 0;
    }
    virtual ~RPBoxFieldState();
};

class RPBoxField : public RPUtlDohObjBase {
public:
    RPBoxField();
    virtual ~RPBoxField();
    virtual void Create();
    virtual void LoadResource();
    virtual void Reset();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();

    bool CheckFlag() const;
    void ResolveCollisions(RPBoxCollider* collider);
    void TestCollisions(RPBoxCollider* collider);
    void ResetRopes();
    void SimulateRopes();
    void UpdateRing();

private:
    f32 mDamping;
    f32 mSpring;
    RPGrpModel* mpModels[8];
    RPBoxRope* mpRopes[4];
    u8 mUnk48[0x40];
    int mMode;
    RPBoxFieldCollider* mpFloor;
    RPBoxFieldCollider* mpBounds[5];
    RPGrpCaptureTexture* mpCapture;
    u8 mFlags;
    RPBoxFieldState mState;
    u8 mUnkCC[0xC];
};

#endif
