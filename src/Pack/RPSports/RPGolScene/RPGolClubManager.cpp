#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolClubManager.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolLayoutManager.h>
#include <Pack/RPSports/RPGolScene/RPGolModel.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>

#include <egg/core/eggController.h>
class RPGolClubRumbleBase : public RP_DEBUG_STUB_1 {};
class RPGolClubRumbleSource : public RPGolClubRumbleBase {
public:
    virtual ~RPGolClubRumbleSource();
};
class RPGolClubRumble : public RPGolClubRumbleBase {
public:
    RPGolClubRumble();
    virtual ~RPGolClubRumble();
    u8 pad[0x28];
};
class RPGolSound3DActor : public TRPSndAudio3DActor<4>,
                          public TRPSndAudioActorBaseWithHandles<4, 4> {
public:
    virtual void VF_0x40();
    virtual void VF_0x44();
    virtual void VF_0x48(int);
    bool enabled;
    u32 remoteFlag;
};
extern const f32 lbl_804C44AC;
extern "C" {
void fn_802C7660(RPGolClubRumble*, EGG::CoreController*);
void fn_802C7678(RPGolClubRumble*, const char*, int, RPGolClubRumbleSource*,
                 const char*, int);
EGG::CoreController* fn_802A0CA8(ClubSettings*);
void fn_802B7770(RPGolSound3DActor*, int, f32);
f32 fn_8029E760(ClubSettings*);
}
RPGolClubManager* lbl_804BF900;
RPGolClubRumbleSource::~RPGolClubRumbleSource() {}
void RPGolClubManager::DestroyInstance() {
    delete lbl_804BF900;
    lbl_804BF900 = NULL;
}
RPGolClubManager::~RPGolClubManager() {}
RPGolClubRumble::RPGolClubRumble() {}
static const char* modelsA[] = {"glf_club_WD_L", "glf_club_IR_L",
                                "glf_club_SW_L", "glf_club_PT_L"};
static const char* modelsB[] = {"glf_club_WD", "glf_club_IR", "glf_club_SW",
                                "glf_club_PT"};
static const char* sModelA = "G3D/glf_culb_L.brres";
static const char* sModelB = "G3D/glf_club.brres";
void RPGolClubManager::LoadResource() {
    RPGrpHandle a = RPGolResourceManager::createModel(
        sModelA, RPGolResourceManager::EArchive_GameCommon);
    RPGrpHandle b = RPGolResourceManager::createModel(
        sModelB, RPGolResourceManager::EArchive_GameCommon);
    for (int i = 0; i < 4; i++) {
        RPGolModel* first = clubs[i]->mpModelA;
        RPGolModel* second = clubs[i]->mpModelB;
        first->Create(a, modelsA[i], 1, 0, 1, 0, 0, 1);
        second->Create(b, modelsB[i], 1, 0, 1, 0, 0, 1);
        first->mpModel->CreateBoundingInfo(1);
        second->mpModel->CreateBoundingInfo(1);
    }
    rumble = new RPGolClubRumble[9];
    RPGolClubRumbleSource* source = new RPGolClubRumbleSource;
    fn_802C7678(&rumble[0], "**--****--****------------------", 20, source,
                "WD", 0);
    fn_802C7678(&rumble[1], "**--****------------------------", 20, source,
                "IR/SW (Fairway)", 0);
    fn_802C7678(&rumble[2], "*****--***----------------------", 20, source,
                "IR/SW (Rough)", 0);
    fn_802C7678(&rumble[3], "*****---****--------------------", 20, source,
                "IR/SW (Bunker)", 0);
    fn_802C7678(&rumble[4], "**--***-------------------------", 20, source,
                "PT ( 0%-25%)", 0);
    fn_802C7678(&rumble[5], "**--***-------------------------", 20, source,
                "PT (25%-50%)", 0);
    fn_802C7678(&rumble[6], "**--****------------------------", 20, source,
                "PT (50%-75%)", 0);
    fn_802C7678(&rumble[7], "**--*****-----------------------", 20, source,
                "PT (75%-100%)", 0);
    fn_802C7678(&rumble[8], "***-------****-------****-------", 45, source,
                "Over", 0);
}
static inline bool IsGreen(u16 surface) {
    bool green = false;
    int offset = surface + static_cast<u16>(-6);
    if (static_cast<u16>(offset) <= 5 &&
        ((1u << static_cast<u16>(offset)) & 0x31)) {
        green = true;
    }
    return green;
}
static inline bool CanPractice(u16 surface) {
    bool result = true;
    if (!IsGreen(surface) && surface != 9)
        result = false;
    return result;
}
inline void RPGolClubManager::UpdateLayout() {
    RPGolLayoutArg* arg = lbl_804BF948->GetArg();
    if (index == 3) {
        if (IsGreen(lbl_804BF8D0->settings->surface))
            arg->mUnkC0 = 0;
        else
            arg->mUnkC0 = 2;
    } else if (index == 0)
        arg->mUnkC0 = 3;
    else
        arg->mUnkC0 = 1;
}
void RPGolClubManager::Reset() {
    index = 0;
    UpdateLayout();
}
static inline bool NearPin(RPGolConfig* config) {
    bool result = false;
    if (config->mode == 4 || config->mode == 7)
        result = true;
    return result;
}
void RPGolClubManager::StartHole() {
    ClubSettings* settings = lbl_804BF8D0->settings;
    u16 surface = settings->surface;
    if (CanPractice(surface))
        index = 3;
    else if (NearPin(lbl_804BF8C4))
        index = 2;
    else {
        f32 distance = fn_8029E760(settings);
        index = 4;
        f32 bestDistance = -distance;
        for (int i = 0; i < 4; i++) {
            if (i == 3 || (i == 0 && surface == 3))
                continue;
            f32 range = 9.144f * clubs[i]->VF_0x28();
            f32 delta = range - distance;
            if (bestDistance < 0.0f) {
                if (delta > bestDistance) {
                    bestDistance = delta;
                    index = i;
                }
            } else if (delta > 0.0f && delta < bestDistance) {
                index = i;
                bestDistance = delta;
            }
        }
        if (index == 4)
            index = 2;
    }
    lbl_804BF8D0->EndShot();
    UpdateLayout();
    effect->forceKill();
}
f32 RPGolClubManager::GetRange() {
    return 9.144f * lbl_804BF900->Current()->VF_0x2C();
}
RPGolModel* RPGolClubManager::GetModel(bool next) {
    RPGolClubManager* manager = lbl_804BF900;
    int i = next ? (manager->index + 1) % 4 : manager->index;
    return manager->clubs[i]->GetModel();
}
void RPGolClubManager::SetDrawGroup(u8 group) {
    Current()->GetModel()->mpModel->SetDrawGroup(group);
}
void RPGolClubManager::StopSound(int frames) {
    sound->VF_0x48(frames);
}
void RPGolClubManager::PlaySwing(f32 power, u16 surface) {
    f32 volume = Current()->VF_0x20(power, surface);
    sound->remoteFlag = 1 << lbl_804BF8D0->settings->controller;
    switch (Current()->mType) {
    case 0:
        fn_802B7770(sound, 7, volume);
        fn_802B7770(sound, 8, volume);
        break;
    case 1:
    case 2:
        fn_802B7770(sound, 9, volume);
        fn_802B7770(sound, 10, volume);
        break;
    case 3:
        fn_802B7770(sound, 11, volume);
        fn_802B7770(sound, 12, volume);
        break;
    }
}
void RPGolClubManager::ResetSamples() {
    for (int i = 0; i < 257; i++) {
        samples[i] = -9999.0f;
        center = errors + 5;
        results[i] = -9999.0f;
    }
    for (int i = 0; i < 267; i++)
        errors[i] = 9999.0f;
    best = -9999;
    error = 9999.0f;
    sample = 0;
}
void RPGolClubManager::BuildSearchOrder() {
    int count = 0;
    order[count] = 0;
    for (int step = 256; step > 0; step >>= 1) {
        int pos = step;
        order[++count] = step;
        for (;;) {
            pos += step * 2;
            if (pos >= 257)
                break;
            order[++count] = pos;
        }
    }
    lower[0] = -9999;
    upper[0] = -9999;
    lower[256] = 0;
    upper[256] = -9999;
    for (int i = 2; i < 257; i++) {
        int value = order[i];
        int left = 0, right = 256;
        for (int j = 0; j < i; j++) {
            int other = order[j];
            if (left < other && other < value)
                left = other;
            if (value < other && other < right)
                right = other;
        }
        lower[value] = left == value - 1 ? -9999 : left;
        upper[value] = right == value + 1 ? -9999 : right;
    }
}
f32 RPGolClubManager::ClampPower(f32 power, u16 surface) {
    f32 value = Current()->VF_0x18(power, surface);
    if (value < 0.0f)
        return 0.0f;
    if (value > lbl_804C44AC)
        return lbl_804C44AC;
    return value;
}
f32 RPGolClubManager::GetSamplePower(u16 surface) {
    f32 power = sample / 256.0f;
    return Current()->VF_0x1C(power, surface);
}
f32 RPGolClubManager::GetClubScale() {
    return lbl_804BF900->Current()->VF_0x3C();
}
void RPGolClubManager::StartOverRumble() {
    fn_802A0CA8(lbl_804BF8D0->settings)->stopRumbleMgr();
    fn_802C7660(&rumble[8], fn_802A0CA8(lbl_804BF8D0->settings));
}
