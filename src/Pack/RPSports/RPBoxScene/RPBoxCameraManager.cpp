#include <Pack/RPSports/RPBoxScene/RPBoxCameraManager.h>
#include <Pack/RPSports/RPBoxScene/RPBoxCameraBase.h>
#include <egg/gfxe/eggScreen.h>

using namespace nw4r::math;

static RPBoxCurve sSmooth(0.0f, 0.0f);

struct BoxCameraState {
    u16 current, pending, previous, last;
    f32 frame, oldFrame;
    int step;
};

struct BoxCameraSequence : BoxCameraState {
    virtual ~BoxCameraSequence();
    BoxCameraSequence() {
        current = previous = last = pending = 0xFFFF;
        frame = oldFrame = 0;
        step = 0;
    }
    u16 GetState() const { return current; }
    f32 GetFrame() const { return frame; }
    void Advance() {
        oldFrame = frame;
        if (pending != 0xFFFF) {
            if (pending != current) {
                previous = current;
                current = pending;
            }
            pending = 0xFFFF;
        }
        if (current != previous) {
            last = previous;
            frame = oldFrame = 0;
            step = 0;
        } else {
            frame++;
        }
        previous = current;
    }
    void Reset() {
        current = previous = last = pending = 0xFFFF;
        frame = oldFrame = 0;
        step = 0;
        current = pending = 0;
    }
};

class RPBoxViewCamera : public RPBoxCameraBase {
public:
    RPBoxViewCamera(u8 player = 0) : mPlayer(player), mFlags(0) {}
    virtual ~RPBoxViewCamera();
    virtual void Reset();
    virtual void Update();
    virtual void Init();
    virtual void UpdateView(int state, f32 frame) = 0;
    virtual int GetType() const = 0;

protected:
    u8 mPlayer;
    BoxCameraSequence mSeq;
    u16 mIndex, mFlags;
};

struct BoxCutState {
    int current, pending, previous, last;
    f32 frame, oldFrame;
    int step;
};

struct BoxCutSequence : BoxCutState {
    BoxCutSequence() {
        current = previous = last = pending = -1;
        frame = oldFrame = 0;
        step = 0;
    }
    virtual ~BoxCutSequence();
};

class RPBoxCutCamera : public RPBoxViewCamera {
public:
    virtual ~RPBoxCutCamera();
    virtual void Reset();
    virtual void Init();
    virtual void UpdateView(int state, f32 frame);
    virtual int GetType() const;
private:
    BoxCutSequence mCut;
};

class RPBoxPlayerCamera : public RPBoxViewCamera {
public:
    RPBoxPlayerCamera(u8 player) : RPBoxViewCamera(player) {}
    virtual ~RPBoxPlayerCamera();
    virtual void Reset();
    virtual void Init();
    virtual void UpdateView(int state, f32 frame);
    virtual int GetType() const;
};

class RPBoxMatchCamera : public RPBoxViewCamera {
public:
    virtual ~RPBoxMatchCamera();
    virtual void Reset();
    virtual void Init();
    virtual void UpdateView(int state, f32 frame);
    virtual int GetType() const;
private:
    f32 mDistance, mScale, mUnknown;
    f32 mFocus[2], mOffset[2], mSpeed[2];
    VEC3 mTarget;
};

class RPBoxRingCamera : public RPBoxViewCamera {
public:
    virtual ~RPBoxRingCamera();
    virtual void Reset();
    virtual void Init();
    virtual void UpdateView(int state, f32 frame);
    virtual int GetType() const;
};

void RPBoxCameraManager::VF_0x24() {}
RPBoxCameraManager::~RPBoxCameraManager() {}

int RPBoxCutCamera::GetType() const { return 0; }
RPBoxCutCamera::~RPBoxCutCamera() {}
int RPBoxPlayerCamera::GetType() const { return 3; }
RPBoxPlayerCamera::~RPBoxPlayerCamera() {}
int RPBoxMatchCamera::GetType() const { return 1; }
RPBoxMatchCamera::~RPBoxMatchCamera() {}
int RPBoxRingCamera::GetType() const { return 2; }
RPBoxRingCamera::~RPBoxRingCamera() {}

RPBoxCameraManager::RPBoxCameraManager() : mCut(NULL) {}

void RPBoxCameraManager::Create() {
    RPBoxViewCamera* camera = new RPBoxRingCamera();
    camera->Init();
    mRing = camera;
    camera = new RPBoxMatchCamera();
    camera->Init();
    mMatch = camera;
    camera = new RPBoxCutCamera();
    camera->Init();
    mCut = camera;
    for (int i = 0; i < 2; ++i) {
        camera = new RPBoxPlayerCamera(i);
        camera->Init();
        mPlayers[i] = camera;
    }
}

void RPBoxCameraManager::LoadResource() {}

void RPBoxCameraManager::Reset() {
    mRing->Reset();
    mMatch->Reset();
    mCut->Reset();
    for (int i = 0; i < 2; ++i) {
        mPlayers[i]->Reset();
    }
}

void RPBoxCameraManager::VF_0x18() {}
void RPBoxCameraManager::VF_0x1C() {}

void RPBoxCameraManager::VF_0x20() {
    mRing->Update();
    mMatch->Update();
    mCut->Update();
    for (int i = 0; i < 2; ++i) {
        mPlayers[i]->Update();
    }
}

RPBoxViewCamera::~RPBoxViewCamera() {}
BoxCutSequence::~BoxCutSequence() {}
BoxCameraSequence::~BoxCameraSequence() {}

void RPBoxViewCamera::Init() {}

void RPBoxViewCamera::Reset() {
    mSeq.Reset();
    mIndex = 0;
    RPBoxCameraBase::Reset();
}

void RPBoxViewCamera::Update() {
    mSeq.Advance();
    UpdateView(mSeq.GetState(), mSeq.GetFrame());
    if (!IsTransitioning() && !(mFlags & 1) && !IsPaused()) {
        mSeq.pending = 0;
    }
    RPBoxCameraBase::Update();
    mFlags &= ~1;
}

void RPBoxRingCamera::Init() {}

void RPBoxRingCamera::Reset() {
    RPBoxViewCamera::Reset();
    SetPosition(-18, 4.7f, -14);
    SetUp(0, 1, 0);
    SetTarget(0, 8, -1);
}

void RPBoxMatchCamera::Init() {}

void RPBoxMatchCamera::Reset() {
    RPBoxViewCamera::Reset();
    mFocus[0] = mFocus[1] = 0.5f;
    mOffset[0] = mOffset[1] = 0;
    mSpeed[0] = mSpeed[1] = 0;
    mDistance = 10;
    mScale = 1;
    SetPosition(-18, 4.7f, -14);
    SetUp(0, 1, 0);
    SetTarget(0, 8, -1);
    mTarget.x = 0;
    mTarget.y = 8;
    mTarget.z = -1;
    SetFov(EGG::Screen::GetTVMode() == EGG::Screen::TV_MODE_STD ? 32.0f : 28.0f);
}

void RPBoxPlayerCamera::Init() {}

void RPBoxPlayerCamera::Reset() {
    RPBoxViewCamera::Reset();
}

void RPBoxCutCamera::Init() {}

void RPBoxCutCamera::Reset() {
    RPBoxViewCamera::Reset();
    mCut.previous = mCut.last = -1;
    mCut.frame = mCut.oldFrame = 0;
    mCut.step = 0;
    mCut.current = mCut.pending = 0;
}

extern const RPBoxCameraBase::Orbit lbl_80390B30[];

void RPBoxPlayerCamera::UpdateView(int state, f32 frame) {
    switch (state) {
    case 1:
        if (frame == 0) {
            VEC3 anchor;
            GetAnchor(mPlayer, 1, anchor);
            Orbit view;
            view.target = *static_cast<Vec*>(anchor);
            view.rotation = lbl_80390B30[0].rotation;
            view.rotation.y = GetYaw(mPlayer) +
                              view.rotation.y * (mPlayer == 0 ? -1.0f : 1.0f);
            view.distance = lbl_80390B30[0].distance;
            SetTarget(anchor);
            const VEC3 rotation(view.rotation);
            SetRotation(rotation.x, rotation.y, rotation.z);
            SetDistance(view.distance);
            SetCameraType(ECameraType_Orbit);
            CalcMatrix();
            static const _VEC2 shift = {20, 0};
            VEC2 offset;
            offset.x = shift.x;
            offset.y = shift.y;
            offset.x *= mPlayer == 0 ? 1.0f : -1.0f;
            Offset(anchor, anchor, offset);
            view.target = *static_cast<Vec*>(anchor);
            SetStart(view);
            SetEnd(view);
            Start(0, 1);
        }
        break;
    }
}
