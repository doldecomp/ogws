#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolClubManager.h>
#include <Pack/RPSports/RPGolScene/RPGolModel.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSwing.h>
extern "C" f32 fn_802A7CD8(RPGolClubManager*, f32, u16);
extern RPGolModel lbl_804A8E08[8];
static RPSysEffect *sDiamond, *sDot;
bool gGolPowerEffectsEnabled;
RPGolShotData::~RPGolShotData() {}
RPGolSwingHistory::RPGolSwingHistory(int n) {
    if (n > 0)
        items = new nw4r::math::VEC2[n];
    count = n;
    index = 0;
}
RPGolShotData::RPGolShotData() : history(32) {}
void RPGolShotData::ConfigureControllers() {
    for (int i = 0; i < 4; ++i) {
        RPSysCoreController* controller = static_cast<RPSysCoreController*>(
            lbl_804BF8D0->players[i].GetController());
        controller->setExAccParam(1, 0.1f, 0.044f);
        controller->setExAccParam(2, 0.1f, 0.05f);
        controller->setExAccParam(3, 0.1f, 1.0f);
    }
}
void RPGolShotData::ConfigureClub() {
    if (lbl_804BF900->index == 3) {
        params[0] = -0.17453292f;
        params[1] = 0.78539819f;
        params[4] = 0.1f;
        params[6] = 0.1f;
        params[5] = 0.80000001f;
        params[3] = 1.5707964f;
        params[8] = 0.5f;
        params[9] = 0.0f;
        params[10] = 0.001f;
        params[11] = 0.0016f;
        params[12] = 0.00069999998f;
        params[13] = 0.5f;
        params[14] = -0.013f;
        params[15] = 0.38888901f;
        params[16] = 0.46000001f;
    } else {
        params[0] = -0.34906584f;
        params[1] = 4.712389f;
        params[4] = 0.079999998f;
        params[6] = 0.30000001f;
        params[5] = 0.40000001f;
        params[3] = 4.712389f;
        params[8] = 0.69999999f;
        params[9] = 0.52359879f;
        params[10] = 0.0049999999f;
        params[11] = 0.00079999998f;
        params[12] = 0.0099999998f;
        params[13] = 0.30000001f;
        params[14] = -0.003f;
        params[15] = 0.5f;
        params[16] = 0.5f;
    }
    params[2] = 0.5f * params[1];
}
inline void RPGolShotData::ResetAll() {
    ConfigureClub();
    ClearSamples();
    state = 0;
    motion[0] = motion[1] = motion[2] = motion[3] = motion[4] = 0.0f;
    for (int i = 5; i < 16; ++i)
        motion[i] = 0.0f;
    unk194 = 0.0f;
    unk198 = 0.0f;
    ResetMotion();
    for (u32 i = 0; i < 8; ++i)
        lbl_804A8E08[(u16)i].mpModel->GetModelAnm()->SetFrame(
            RPGrpModelAnm::Anm_TexPat, 0, 0.0f);
    forced = false;
    motion[5] = 0.0f;
    frame = 0.0f;
}
void RPGolShotData::ResetPlayer(u8 id) {
    player = id;
    ResetAll();
}
void RPGolShotData::ClearSamples() {
    nw4r::math::VEC2 zero(0, 0);
    for (int i = 0; i < history.count; ++i)
        history.items[i] = zero;
    history.index = 0;
    unk08 = 0.0f;
    power = 0.0f;
    for (int i = 0; i < 8; ++i)
        samples[i] = 0.0f;
    samples[8] = samples[9] = 0.0f;
    count1 = 0;
    count2 = 0;
    count3 = 0;
    unk98 = 0.0f;
}
void RPGolShotData::ResetMotion() {
    unk190 = false;
    unk19c = unk1a0 = 0.0f;
    unk1a8 = 0.0f;
    unk1bc = 0;
    unk1ac = 0.0f;
    unk1b0 = 0.0f;
    unk1b4 = 0.0f;
    unk1b8 = 0.0f;
    values[0] = 0.0f;
    values[1] = 0.0f;
    values[2] = 0.0f;
    values[6] = 0.0f;
    unk188 = 0;
    timer = 0;
    values[4] = 0.0f;
    values[5] = 0.0f;
    scale = 1.0f;
    values[3] = 0.0f;
    finalPower = 0.0f;
    if (lbl_804BF900->index == 3) {
        unk194 = 0.0f;
        unk198 = 0.0f;
    }
}
void RPGolShotData::ForceShot() {
    forced = true;
    unk1b8 = 0.0f;
}
bool RPGolShotData::IsSteady() const {
    RPSysCoreController* controller = static_cast<RPSysCoreController*>(
        lbl_804BF8D0->settings->GetController());
    nw4r::math::VEC3 acc = controller->getExCoreStatus(2, 0)->getAccel();
    if (acc.z < 0.3f)
        return false;
    if (acc.z > 1.2f)
        return false;
    if ((acc.x > 0 ? acc.x : -acc.x) > 0.5f)
        return false;
    if (motion[12] > 0.2f)
        return false;
    return true;
}
f32 RPGolShotData::GetPower(int force) const {
    f32 value;
    switch (state) {
    case 1:
        value = 0;
        break;
    case 2:
        value = power;
        break;
    case 3:
        value = finalPower;
        break;
    default:
        value = finalPower;
        break;
    }
    u16 surface = lbl_804BF8D0->settings->surface;
    if (force || forced)
        return fn_802A7CD8(lbl_804BF900, value, surface);
    return lbl_804BF900->ClampPower(value, surface);
}
void RPGolShotData::Reset() {
    ResetAll();
}
void RPGolShotData::CreateEffects() {
    sDiamond = new RPSysEffect("Gol_powerbar_dia", 2, 0);
    sDot = new RPSysEffect("Gol_powerbar_dot", 2, 0);
}
void RPGolShotData::StartEffects() {
    sDiamond->create();
    sDot->create();
}
void RPGolShotData::EnableEffects() {
    gGolPowerEffectsEnabled = true;
}
void RPGolShotData::StopEffects() {
    sDiamond->forceKill();
    sDot->forceKill();
    sDiamond->update();
    sDot->update();
}
void RPGolShotData::Finish() {
    switch (state) {
    case 0:
        ClearSamples();
        ResetMotion();
        break;
    case 1:
    case 2:
    case 3:
        state = 3;
        timer = 70;
        finalPower = power;
        break;
    case 4:
        break;
    }
}
bool RPGolShotData::IsFinished() const {
    return state == 3 && timer > 70;
}
