#include <Pack/RPSports/RPBsbScene/RPBsbTraining.h>

using nw4r::math::VEC3;
using nw4r::math::MTX34;

struct RPBsbPitchMotion {
    u8 unk0[0xC];
    f32 rate;
    f32 frame;
};

extern "C" {
extern VEC3 lbl_804A6AA4;
extern f32 lbl_804BDF64, lbl_804BDF68, lbl_804BDF6C;
extern f32 lbl_804BDFE0, lbl_804BDFFC;
extern f32 lbl_804BE024, lbl_804BE028, lbl_804BE02C, lbl_804BE030, lbl_804BF7B0;
VEC3 fn_801BF1CC(const VEC3*, const VEC3*);
VEC3 fn_801BF308(const VEC3*, const VEC3*);
VEC3 fn_801BF32C(const VEC3*, f32);
void fn_801BEB18(MTX34*);
void fn_801C48F4(RPBsbStateMachine*, void*);
void fn_8026EA24(RPBsbPitchMotion*, int, f32, f32);
void fn_8026E8EC(RPBsbPitchMotion*, int, f32, f32);
}

VEC3 RPBsbTrainingBatter::GetBatOffset() const {
    if (mLeftHanded) {
        return fn_801BF32C(&lbl_804A6AA4, -1.0f);
    }
    VEC3 out;
    out.x = lbl_804A6AA4.x;
    out.y = lbl_804A6AA4.y;
    out.z = lbl_804A6AA4.z;
    return out;
}

VEC3 RPBsbTrainingBatter::GetBallPosition() const {
    VEC3 out;
    out.x = mBallPos.x;
    out.y = mBallPos.y;
    out.z = mBallPos.z;
    return out;
}

extern "C" VEC3 fn_8025C0AC(const VEC3*, const VEC3*, f32);

VEC3 RPBsbTrainingBatter::GetSwingRotation(const VEC3& input) const {
    f32 value = input.z;
    VEC3 rotation(0.0f, 0.0f, 0.0f);
    if (value > 0.9f) {
        value = 0.9f;
    } else if (value < -0.9f) {
        value = -0.9f;
    }
    rotation.y = -value * lbl_804BDF6C;
    return rotation;
}

VEC3 RPBsbTrainingBatter::GetSwingOffset(const VEC3& input) const {
    VEC3 offset;
    offset.z = input.y * lbl_804BDF64;
    offset.x = -input.x * lbl_804BDF64;
    f32 depth = contact.z;
    if (depth < -0.6f) {
        depth = -0.6f;
    }
    offset.y = depth * lbl_804BDF68;
    return offset;
}

void RPBsbTrainingBatter::BeginReady(RPBsbBatterState*) {
    unk283 = 0;
    elapsed = 0.0f;
    mTimer = 0.0f;
    mpMotion->rate = 1.0f;
    fn_8026EA24(mpMotion, 1, lbl_804BDFE0, 0.0f);
}

void RPBsbTrainingBatter::BeginSwing(RPBsbBatterState*) {
    fn_801BEB18(&swing);
    mStage = 0;
    unk283 = 1;
}

void RPBsbTrainingBatter::BeginFollow(RPBsbBatterState*) {
    elapsed = 0.0f;
    mTimer = 0.0f;
    fn_801BEB18(&swing);
}

void RPBsbTrainingBatter::BeginReturn(RPBsbBatterState*) {
    mTimer = 0.0f;
    mStage = 0;
    weight = 1.0f;
    unk285 = 0;
    fn_8026E8EC(mpMotion, 3, lbl_804BDFFC, 0.0f);
}

void RPBsbTrainingBatter::Begin() {
    fn_801C48F4(this, &states[0]);
}

struct BatterFloatBlend {
    void* vtable;
    f32 from, to, t;
};

extern "C" f32 fn_8025E268(const BatterFloatBlend* blend) {
    f32 delta = blend->to - blend->from;
    return delta * blend->t + blend->from;
}

struct BatterVectorBlend {
    void* vtable;
    VEC3 from, to;
    f32 t;
};

#pragma push
#pragma dont_inline on
extern "C" VEC3 fn_8025E280(const BatterVectorBlend* blend) {
    return fn_8025C0AC(&blend->from, &blend->to, blend->t);
}
#pragma pop

void RPBsbTrainingBatter::StartSwing() {
    fn_801C48F4(this, &states[7]);
}

extern "C" int fn_8025E298(RPBsbAvatar* avatar, int index) {
    return static_cast<RPBsbTrainingBatter*>(avatar)->results[index];
}

extern "C" void fn_8025E2A8(RPBsbTrainingBatter* batter, int result) {
    for (int i = 0; i < 3; ++i) {
        if (batter->results[i] < 0) {
            batter->results[i] = result;
            return;
        }
    }
    batter->results[0] = batter->results[1];
    batter->results[1] = batter->results[2];
    batter->results[2] = result;
}

bool RPBsbTrainingBatter::IsInZone() const {
    VEC3 pos;
    pos.x = contact.x;
    pos.y = contact.y;
    pos.z = contact.z;
    if (pos.x > lbl_804BE024 && pos.x < lbl_804BE028 &&
           pos.y > lbl_804BE02C && pos.y < lbl_804BE030 && pos.z < lbl_804BF7B0) {
        return true;
    }
    return false;
}

RPBsbBatterState::~RPBsbBatterState() {}

void RPBsbBatterState::Update() {
    (owner->*update)(this);
}

void RPBsbBatterState::Enter() {
    (owner->*enter)(this);
}

void RPBsbTrainingBatter::Update(f32) {}

extern "C" VEC3 fn_8025C0AC(const VEC3* a, const VEC3* b, f32 t) {
    VEC3 delta = fn_801BF1CC(b, a);
    VEC3 step = fn_801BF32C(&delta, t);
    VEC3 result = fn_801BF308(a, &step);
    VEC3 out;
    out.x = result.x;
    out.y = result.y;
    out.z = result.z;
    return out;
}

struct BatterBatModel {
    virtual ~BatterBatModel();
    virtual void Enable();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void Disable();
};

struct BatterBat {
    u8 unk0[0x3C];
    BatterBatModel* model;
};

extern "C" void fn_8025F390(void* object, int enabled) {
    BatterBat* bat = static_cast<BatterBat*>(object);
    if (enabled) {
        if (bat->model) {
            bat->model->Enable();
        }
    } else if (bat->model) {
        bat->model->Disable();
    }
}
