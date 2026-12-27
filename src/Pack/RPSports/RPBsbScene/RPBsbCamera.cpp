#include <Pack/RPSports/RPBsbScene/RPBsbCamera.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>

extern "C" {
void fn_801BFD20(RPUtlObjBase*);
void fn_801C4914(RPBsbStateMachine*);
int fn_801C4900(RPBsbStateMachine*, void*);
extern RPBsbCameraData lbl_804A7EB0[];
}

static f32 sRate = 0.01f;
static f32 sTransitionTime = 200.0f;
static f32 sPrimaryDuration = 200.0f;
static f32 sSecondaryDuration = 200.0f;

void RPBsbCameraState::Update() { (mpOwner->*mUpdate)(this); }
void RPBsbCameraState::Enter() { (mpOwner->*mEnter)(this); }
RPBsbCameraState::~RPBsbCameraState() {}

RPBsbCamera::~RPBsbCamera() {}
void RPBsbCamera::VF_0xC() {}
void RPBsbCamera::VF_0x10() {}

void RPBsbCamera::Reset() {
    phase = 0;
    elapsed = 0.0f;
    timer = 0.0f;
    duration = 0.0f;
    unk278 = 0;
    fn_801C4914(this);
}

void RPBsbCamera::SelectPrimary(int, int) {
    flag20C = false;
    view = 0;
    duration = sPrimaryDuration;
}

void RPBsbCamera::SelectSecondary(int, int) {
    view = 1;
    duration = sSecondaryDuration;
}

bool RPBsbCamera::IsTransitionComplete() {
    if (fn_801C4900(this, pad40 + 0x140) && elapsed > sTransitionTime)
        return true;
    return false;
}

int RPBsbCamera::VF_0x20() { return 0; }
void RPBsbCamera::Stop() { fn_801BFD20(&static_cast<RPUtlObjBase&>(*this)); }
void RPBsbCamera::Begin() {}

void RPBsbCamera::BeginTrack(RPBsbCameraState*) {
    phase = 0;
    elapsed = 0.0f;
}

void RPBsbCamera::BeginOffset(RPBsbCameraState*) {
    phase = 0;
    offset.x = offset.y = offset.z = 0.0f;
    elapsed = 0.0f;
}

void RPBsbCamera::BeginPan(RPBsbCameraState*) {
    phase = 0;
    elapsed = 0.0f;
}

void RPBsbCamera::BeginTransition(RPBsbCameraState*) {
    phase = 0;
    elapsed = 0.0f;
    rate = sRate;
    progress = 0.0f;
    startPosition = data->mPosition;
    startTarget = data->mTarget;
}

void RPBsbCamera::BeginStatic(RPBsbCameraState*) {}

inline RPBsbCameraData* RPBsbCamera::FindPreset(int id) {
    for (int i = 0;; ++i) {
        if (lbl_804A7EB0[i].mId == id)
            return &lbl_804A7EB0[i];
    }
}

void RPBsbCamera::SelectPreset(RPBsbCameraState*) {
    RPBsbCameraData* preset;
    if (EGG::Screen::GetTVMode() == EGG::Screen::TV_MODE_STD)
        preset = FindPreset(14);
    else
        preset = FindPreset(12);
    data->mPosition = preset->mPosition;
    data->mTarget = preset->mTarget;
    data->mFovy = preset->mFovy;
}

void RPBsbCamera::BeginZoom(RPBsbCameraState*) {}

void RPBsbCamera::UpdateZoom(RPBsbCameraState*) {
    f32 fovy = data->mFovy;
    zoom += zoomSpeed;
    if (zoom < 0.0f)
        zoom = 0.0f;
    fovy -= zoom;
    data->mFovy = fovy;
}

void RPBsbCamera::SetDepthOfField(bool enabled) {
    RPGrpDrawPathDOF* dof = RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathDOF();
    if (enabled)
        dof->On();
    else
        dof->Off();
    depthOfField = enabled;
}

extern "C" void fn_801C48F4(RPBsbStateMachine*, void*);

// Called by several sequences whose camera declarations are still provisional.
extern "C" void fn_80278AF4(RPBsbCamera* camera, int mode) {
    camera->flag20D = false;
    camera->SetDepthOfField(false);
    camera->mode = mode;
    switch (mode) {
    case 3: fn_801C48F4(camera, camera->pad40); break;
    case 1: fn_801C48F4(camera, camera->pad40 + 0x120); break;
    case 2: fn_801C48F4(camera, camera->pad40 + 0x120); break;
    case 4: fn_801C48F4(camera, camera->pad40); break;
    case 5: fn_801C48F4(camera, camera->pad40 + 0x60); break;
    case 6: fn_801C48F4(camera, camera->pad40 + 0x20); break;
    case 7: fn_801C48F4(camera, camera->pad40 + 0xa0); break;
    case 8: fn_801C48F4(camera, camera->pad40); break;
    case 11: fn_801C48F4(camera, camera->pad40 + 0xe0); break;
    case 9: fn_801C48F4(camera, camera->pad40 + 0x80); break;
    case 10: fn_801C48F4(camera, camera->pad40 + 0xc0); break;
    case 12: fn_801C48F4(camera, camera->pad40 + 0x140); break;
    case 13:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19: fn_801C48F4(camera, camera->pad40 + 0x160); break;
    case 20: fn_801C48F4(camera, camera->pad40 + 0x1a0); break;
    case 14:
    case 21: fn_801C48F4(camera, camera->pad40 + 0x180); break;
    }
}

using nw4r::math::VEC3;
using nw4r::math::MTX34;
extern "C" {
VEC3 fn_801BF1CC(const VEC3*, const VEC3*);
void fn_801BEB18(MTX34*);
void fn_801BEAF4(MTX34*, const VEC3*, f32);
VEC3 fn_801BEC50(const MTX34*, const VEC3*);
VEC3 fn_801BF308(const VEC3*, const VEC3*);
}

static f32 sOrbitSpeed = 0.0007f;

void RPBsbCamera::OrbitTarget(RPBsbCameraState*) {
    VEC3 delta = fn_801BF1CC(&target, &pivot);
    angle += sOrbitSpeed;
    if (angle > 6.2831855f)
        angle -= 6.2831855f;
    VEC3 axis(0.0f, 1.0f, 0.0f);
    MTX34 rotation;
    fn_801BEB18(&rotation);
    fn_801BEAF4(&rotation, &axis, angle);
    delta = fn_801BEC50(&rotation, &delta);
    data->mTarget = fn_801BF308(&pivot, &delta);
}
