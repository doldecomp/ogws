#include <Pack/RPSports/RPBsbScene/RPBsbPitcher.h>
#include <Pack/RPSports/RPBsbScene/RPBsbCtrl.h>
#include <Pack/RPSports/RPBsbScene/RPBsbAccAnalyzer.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTrainingBall.h>
#include <Pack/RPSports/RPBsbScene/RPBsbAvatar.h>
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceBase.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsCpuData.h>

extern "C" {
void fn_8026AA3C(RPBsbTrainingPitch*);
void fn_8026AD3C(RPBsbTrainingPitch*);
extern f32 lbl_804BE288;
extern f32 lbl_804BE28C;
extern f32 lbl_804BE2C0;
extern f32 lbl_804BE2C4;
}

static inline f32 ClampUnit(f32 value) {
    if (value > 1.0f) {
        value = 1.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }
    return value;
}

RPBsbCtrl::~RPBsbCtrl() {}

void RPBsbCtrl::Reset() {
    state = 0;
    power = 0.0f;
    pitchType = 1;
    timer = 0.0f;
    active = 0;
    phase = 0;
    mode = 0;
    flag3C = false;
    flag3D = false;
}

void RPBsbCtrl::Start() {
    state = 0;
    power = 0.0f;
    pitchType = 1;
    timer = 0.0f;
    active = 1;
    flag3C = false;
    flag3D = false;
}

void RPBsbCtrl::VF_0x18() {}

void RPBsbCtrl::SetMode(int value) {
    mode = value;
    active = 0;
}

void RPBsbCtrl::SetPitcher(RPBsbAvatar* player) {
    pitcher = player;
    left = player->mLeftHanded;
    if (player->mPlayerType == 1) {
        RPSportsCpuData* cpu = RPSportsBaseScene::GetInstance()->GetCpuData();
        if (cpu->FindBaseballPlayer(player->mRank)->GetPitchStyle() == 0) {
            style = false;
        } else {
            style = true;
        }
    }
}

RPBsbTrainingInput::RPBsbTrainingInput(RPBsbRemote* input)
    : remote(input), unk48(0), flag4C(false) {}

RPBsbTrainingInput::~RPBsbTrainingInput() {}

void RPBsbTrainingInput::Finish() {}

bool RPBsbTrainingInput::IsCpu() { return false; }

bool RPBsbTrainingInput::IsEnabled() { return true; }

void RPBsbTrainingInput::BeginPitch() {
    state = 0;
    power = 0.0f;
    pitchType = 1;
    timer = 0.0f;
    active = 1;
    flag3C = false;
    flag3D = false;
}

void RPBsbTrainingInput::BeginZ(const EGG::Vector3f& threshold) {
    remote->mpAnalyzer->BeginZ(threshold);
}

EGG::Vector3f RPBsbTrainingInput::GetAccel(int index) {
    return remote->GetAccel(index);
}

EGG::Vector3f RPBsbTrainingInput::SampleAccel(f32 ratio) {
    int length = remote->mReadLength;
    int index = length - static_cast<int>(length * ratio) - 1;
    if (index < 0) {
        index = 0;
    } else if (index > length - 1) {
        index = length - 1;
    }
    return GetAccel(index);
}

f32 RPBsbTrainingInput::AverageY() { return remote->mpAnalyzer->AverageY(); }

f32 RPBsbTrainingInput::GetStrength() {
    f32 value = remote->mpAnalyzer->PeakDelta();
    return ClampUnit((value - lbl_804BE2C0) / (lbl_804BE2C4 - lbl_804BE2C0));
}

f32 RPBsbTrainingInput::ScalePower(f32 value, f32 scale) {
    f32 product = value * scale;
    if (product < 0.5f) return 0.0f;
    return 0.8f * (product - 0.5f) / 0.5f;
}

f32 RPBsbTrainingInput::GetScale() { return 1.0f; }

f32 RPBsbTrainingInput::GetProgress() { return 0.0f; }

void RPBsbTrainingInput::Rumble(int frames) { remote->Rumble(frames); }

RPBsbTrainingPitch::RPBsbTrainingPitch()
    : unk44(0), testBall(NULL), pitchPower(0.0f), unk80(0.0f) {
    testBall = new RPBsbTrainingBall();
}

RPBsbTrainingPitch::~RPBsbTrainingPitch() {}

void RPBsbTrainingPitch::Reset() {
    RPBsbCtrl::Reset();
    count = 0;
    unk78 = 0;
    pitchAngle = 0.0f;
    for (int i = 0; i < 10; ++i) {
        history[i] = 0;
    }
}

void RPBsbTrainingPitch::Update() {
    if (mode == 0) {
        fn_8026AD3C(this);
    } else {
        fn_8026AA3C(this);
    }
}

void RPBsbTrainingPitch::Finish() {}

void RPBsbTrainingPitch::VF_0x18() {}

bool RPBsbTrainingPitch::IsCpu() { return true; }

bool RPBsbTrainingPitch::IsEnabled() { return true; }

void RPBsbTrainingPitch::Start() {
    power = 0.0f;
    state = 0;
    pitchType = 1;
    timer = 0.0f;
    active = 1;
    flag3C = false;
    flag3D = false;
    pitchPower = 99.9f;
    unk80 = 0.0f;
}

void RPBsbTrainingPitch::BeginPitch() {
    int next = 1;
    flag3C = false;
    timer = 0.0f;
    phase = next;
    flag3D = false;
}

void RPBsbTrainingPitch::BeginZ(const EGG::Vector3f&) {}

EGG::Vector3f RPBsbTrainingPitch::GetAccel(int) {
    EGG::Vector3f result;
    result.x = result.y = result.z = 0.0f;
    return result;
}

EGG::Vector3f RPBsbTrainingPitch::SampleAccel(f32) {
    EGG::Vector3f result;
    result.x = result.y = result.z = 0.0f;
    return result;
}

f32 RPBsbTrainingPitch::GetPower() { return pitchPower; }

f32 RPBsbTrainingPitch::AverageY() { return 0.0f; }

void RPBsbTrainingPitch::Rumble(int) {}

f32 RPBsbTrainingPitch::GetScale() {
    return 0.2f * ClampUnit(args->level) + 0.9f;
}

f32 RPBsbTrainingPitch::ScalePower(f32, f32) {
    return 0.01f * (9.0f * (1.0f - ClampUnit(args->level)) + 1.0f);
}

f32 RPBsbTrainingPitch::GetProgress() {
    f32 level = ClampUnit(args->level);
    int limit = level * lbl_804BE288 + lbl_804BE28C;
    return ClampUnit(static_cast<f32>(count - limit) / limit);
}

extern "C" {
extern f32 lbl_804BE2C8;
extern f32 lbl_804BE2CC;
extern f32 lbl_804BE2D0;
extern f32 lbl_804BE2D4;
}

void RPBsbTrainingInput::SetPeakPower(f32* out) {
    f32 peak = remote->mpAnalyzer->PeakDelta();
    int index;
    if (peak > lbl_804BE2D4) {
        index = 4;
    } else if (peak > lbl_804BE2D0) {
        index = 3;
    } else if (peak > lbl_804BE2CC) {
        index = 2;
    } else {
        index = peak > lbl_804BE2C8 ? 1 : 0;
    }
    const f32 levels[] = {0.0f, 0.25f, 0.5f, 0.75f, 1.0f};
    *out = levels[index];
}

int RPBsbTrainingInput::SelectType() {
    RPBsbRemote* input = remote;
    int selection = -1;
    u32 trigger = input->GetTrigger();
    u32 hold = input->GetHold();
    bool changed = false;
    bool normal = args->unk14 == 0;
    if (trigger & 8) {
        selection = 1;
        changed = true;
    }
    if (trigger & 2) {
        selection = 0;
        if (normal) selection = 2;
        changed = true;
    }
    if (trigger & 4) {
        selection = 1;
        changed = true;
    }
    if (trigger & 1) {
        selection = 2;
        if (normal) selection = 0;
        changed = true;
    }
    int buttons = 0;
    if (hold & 0x800) buttons = 3;
    if (hold & 0x400) buttons = 2;
    if ((hold & 0x800) && (hold & 0x400)) buttons = 1;
    state = buttons;
    if (trigger & 0x200) {
        style = false;
        changed = true;
    }
    if (trigger & 0x100) {
        changed = true;
        style = true;
    }
    if (selection > -1) pitchType = selection;
    if (changed) Rumble(4);
    return selection;
}

struct RPBsbPitchResult {
    RPBsbPitchResult() : time(-1.0f) {
        a.x = a.y = a.z = 0.0f;
        b.x = b.y = b.z = 0.0f;
        c.x = c.y = c.z = 0.0f;
        d.x = d.y = d.z = 0.0f;
        e.x = e.y = e.z = 0.0f;
    }
    EGG::Vector3f a, b, c, d, e;
    f32 time;
    int type;
};

extern "C" {
RPBsbPitchResult fn_8026A19C(RPBsbTrainingPitch*, f32*);
RPBsbPitchResult fn_8026A7CC(RPBsbTrainingPitch*, f32*);
void fn_80253EB4(RPBsbTrainingBall*);
void fn_80253BBC(RPBsbTrainingBall*);
void fn_80253D34(RPBsbTrainingBall*, RPBsbPitchResult*);
}

void RPBsbTrainingPitch::PitchToTarget() {
    RPBsbPitchResult result;
    result = fn_8026A19C(this, &power);
    RPBsbTrainingBall* target = ball;
    fn_80253EB4(target);
    fn_80253BBC(target);
    fn_80253D34(target, &result);
    RPBsbPitcher* player = static_cast<RPBsbPitcher*>(pitcher);
    player->mpLink = reinterpret_cast<RPBsbPitchLink*>(target);
    player->PreparePitch(style);
}

void RPBsbTrainingPitch::PitchHomeRun(u8 hand, int level) {
    RPBsbPitchResult result;
    flag24 = hand;
    power = level;
    result = fn_8026A7CC(this, &power);
    RPBsbTrainingBall* target = ball;
    fn_80253EB4(target);
    fn_80253BBC(target);
    fn_80253D34(target, &result);
    RPBsbPitcher* player = static_cast<RPBsbPitcher*>(pitcher);
    player->mpLink = reinterpret_cast<RPBsbPitchLink*>(target);
    player->PreparePitch(style);
}
