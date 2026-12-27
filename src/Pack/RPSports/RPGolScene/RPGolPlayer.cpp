#include <Pack/RPAudio/archive/rp_Gol_sound.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPSports/RPGolScene/RPGolAvatar.h>
#include <Pack/RPSports/RPGolScene/RPGolBall.h>
#include <Pack/RPSports/RPGolScene/RPGolClubManager.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPSports/RPGolScene/RPGolKCol.h>
#include <Pack/RPSports/RPGolScene/RPGolLayoutManager.h>
#include <Pack/RPSports/RPGolScene/RPGolMath.h>
#include <Pack/RPSports/RPGolScene/RPGolMathTrig.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayer.h>
#include <Pack/RPSports/RPGolScene/RPGolSoundActor.h>
#include <Pack/RPSports/RPGolScene/RPGolUtlMtx.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayer.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPUtility/RPUtlRandom.h>

#include <egg/core/eggController.h>

extern "C" {
void fn_802B1648(RPGolAvatar*);
void fn_802B0950(RPGolAvatar*, f32, f32, f32);
void fn_802B0F94(RPGolAvatar*, RPGolModel*, bool);
void fn_802B1F78(RPGolShotData*);
void fn_802B7E8C(RPGolSoundActor*, int);
}

RPGolPlayer::~RPGolPlayer() {}

EGG::CoreController* RPGolPlayer::GetController() const {
    return EGG::CoreControllerMgr::instance()->getNthController(controller);
}

void RPGolPlayer::ResetAvatar() {
    fn_802B1648(avatar);
}

void RPGolPlayer::EndShot() {
    shot->ForceShot();
}

void RPGolPlayer::QueueReaction(int index) {
    if (reactions[index] >= 1)
        return;
    if (reactions[4] || reactions[5])
        return;
    reactions[index] = 1;
}

void RPGolPlayer::DelayReaction(int index) {
    if (reactions[index] >= 2)
        return;
    if (reactions[4] || reactions[5])
        return;
    reactions[index] = 2;
}

void RPGolPlayer::PlayReactionNow(int index) {
    if (reactions[index] >= 3)
        return;
    if (reactions[4] || reactions[5])
        return;
    PlayReaction(index);
    reactions[index] = 3;
}

void RPGolPlayer::PlayReaction(int index) {
    if (index != 4 && index != 5) {
        if (reactions[4] || reactions[5])
            return;
    } else if (index != 4 && reactions[5]) {
        return;
    }
    if (reactions[6] && index != 3 && index != 0 && index != 5)
        return;
    switch (index) {
    case 0:
        fn_802B7E8C(sound, SE_TR_Kansei_Hakushu);
        break;
    case 1:
        fn_802B7E8C(sound, SE_TR_Kansei_Kanshin);
        break;
    case 2:
        fn_802B7E8C(sound, SE_TR_Kansei_Shukufuku);
        break;
    case 3:
        fn_802B7E8C(sound, SE_TR_Kansei_ShukufukuBig);
        break;
    case 4:
        fn_802B7E8C(sound, SE_TR_Kansei_Zannen);
        break;
    case 5:
        fn_802B7E8C(sound, SE_TR_Kansei_Rakutan);
        break;
    case 6:
        fn_802B7E8C(sound, SE_TR_Kansei_Kitai);
        break;
    case 7:
        fn_802B7E8C(sound, SE_TR_Kansei_HoleInOne);
        break;
    }
}

void RPGolPlayer::PlayQueuedReactions() {
    for (int i = 0; i < 8; ++i) {
        if (reactions[i] == 1)
            PlayReaction(i);
    }
}

void RPGolPlayer::PlayDelayedReactions() {
    for (int i = 0; i < 8; ++i) {
        if (reactions[i] == 2)
            PlayReaction(i);
    }
}

void RPGolPlayer::UpdateModels() {
    fn_802B0F94(avatar, RPGolClubManager::GetModel(false), useModelA);
    if (!RPGolPlayerManager::HideGuide()) {
        shot->StartEffects();
        fn_802B1F78(shot);
    } else {
        shot->StopEffects();
    }
}

void RPGolPlayer::UpdateSwingPose() {
    RPGolAvatar* model = avatar;
    int frames = 120;
    if (lbl_804BF900->index == 3)
        frames = 60;
    model->SetFrame(swingFrame * frames);
    f32 weight = 1.0f - tilt / 30.0f;
    if (weight > 1.0f)
        fn_802B0950(avatar, weight - 1.0f, 2.0f - weight, 0.0f);
    else
        fn_802B0950(avatar, 0.0f, weight, 1.0f - weight);
}

f32 RPGolPlayer::StartShot() {
    return shot->GetPower(1);
}

bool RPGolPlayer::CanAim() const {
    return shot->state == 0 || shot->state == 4;
}

void RPGolPlayer::UpdateSwing() {
    shot->Reset();
}

f32 RPGolPlayer::GetDistance() const {
    return nw4r::math::FSqrt(
        PSVECSquareDistance(&position, lbl_804BF868->GetCup()));
}

f32 RPGolPlayer::GetHorizontalDistance() const {
    const Vec* cup = lbl_804BF868->GetCup();
    nw4r::math::VEC2 delta(position.x - cup->x, position.z - cup->z);
    return nw4r::math::VEC2Len(&delta);
}

bool RPGolPlayer::ReachedStrokeLimit() const {
    return limit >= RPGolConfig::GetPar() * 3;
}

void RPGolPlayer::Finish() {
    finished = true;
}

void RPGolPlayer::GiveUp() {
    finished = true;
    strokes = RPGolConfig::GetPar() * 3;
}

void RPGolPlayer::CancelSwing() {
    shot->Finish();
}

void RPGolPlayer::ResetInput(bool enabled) {
    unk35 = enabled;
    unk34 = false;
}

RPGolPlayer::RPGolPlayer() {
    shot = new RPGolShotData();
    sound = new RPGolSoundActor();
    unkC8 = false;
}

void RPGolPlayer::LoadAvatar(int player) {
    RPSportsPlayer* profile =
        RPSportsPlayerMgr::GetInstance()->GetPlayer(player);
    RPSysKokeshiGenInfo info;
    info.SetGenType(RPSysKokeshiManager::cGenType_Player);
    info.SetPlayerNo(player);
    info.SetBodyType(2);
    info.SetHandType(1);
    info.SetWidth(128);
    info.SetHeight(128);
    info.SetResolution(RFLResolution_128M);
    info.SetOverSampling(true);
    info.SetIconBGType(RFLIconBG_Favorite);
    info.SetEdge(false);
    info.SetIconView(RPSysKokeshiManager::cIconView_Front);
    info.SetExpressionFlag(0x21);
    avatar = new RPGolAvatar(&info);
    icon = (new RPSysKokeshiIcon(&info))->GetResTIMG();
    reinterpret_cast<u8&>(useModelA) = profile->GetHandPrimary();
    controller = RPSportsPlayerMgr::GetInstance()->GetChannel(player);
    sound->SetRemote(controller);
}

bool RPGolPlayer::SetReady(bool ready) {
    if (ready) {
        if (0.0f == mUnk74)
            avatar->PlayRemotePairB();
        f32 frame = mUnk74 + 0.167f;
        mUnk74 = frame > 1.0f ? 1.0f : frame;
    } else {
        if (1.0f == mUnk74)
            avatar->PlayRemotePairA();
        f32 frame = mUnk74 - 0.167f;
        mUnk74 = frame < 0.0f ? 0.0f : frame;
    }
    return true;
}
using nw4r::math::VEC2;
using nw4r::math::VEC3;
extern RPGolKCol* lbl_804BF908;
extern "C" {
void fn_80291690(RPGolFieldManager*);
void fn_8029FC08(RPGolPlayer*, VEC3*);
void fn_8029F788(RPGolPlayer*, const VEC3*, bool);
bool fn_802B4794(RPGolShotData*, EGG::CoreController*, f32*);
void fn_802B1408(RPGolAvatar*, RPGolUtlMtx*, bool);
VEC3 fn_80296E30(const VEC3&, const VEC3&);
}

inline bool RPGolPlayer::IsGreen() const {
    bool green = false;
    int offset = surface + 65536 - 6;
    if ((u16)offset <= 5 && ((1u << (u16)offset) & 0x31))
        green = true;
    return green;
}
inline void RPGolPlayer::UpdateRight() {
    rightAxis.y = aim.x;
    rightAxis.x = -aim.y;
    lbl_804BF900->ResetSamples();
}
inline void RPGolPlayer::AimAtCup(bool straight) {
    VEC3 d = fn_80296E30(*reinterpret_cast<const VEC3*>(lbl_804BF868->GetCup()),
                         *reinterpret_cast<const VEC3*>(&position));
    fn_802A37C8(&aim, &d);
    heading = RPGolMath::Heading(aim);
    bool special = IsGreen() || surface == 9;
    if (!straight && !special) {
        f32 delta =
            0.2f * (1.0f - 2.0f * RPGolMathTrig::ApplyCurve(
                                      0.95f, 1.0f * RPUtlRandom::getF32()));
        heading += 0.017453292f * delta;
        RPGolMath::SetHeading(aim, heading);
    }
    UpdateRight();
}
void RPGolPlayer::StartHole(int player) {
    RPSportsPlayer* profile =
        RPSportsPlayerMgr::GetInstance()->GetPlayer(player);
    strokes = 0;
    result = 0;
    finished = false;
    ball = &lbl_804BF890->mBalls[player];
    shot->ConfigureControllers();
    const Vec* point = lbl_804BF868->GetPoint();
    position.x = point->x;
    position.y = point->y;
    position.z = point->z;
    if (lbl_804BF868->HasPlacement()) {
        surface = 15;
        position.y += 0.45f;
    } else {
        VEC2 xz;
        fn_802A39E0(&xz.x, &position.x);
        lbl_804BF908->GetGround(xz, NULL, NULL, &surface, NULL);
    }
    const Vec* placement = lbl_804BF868->GetPlacement();
    bool straight = surface == 6 || surface == 9;
    if (placement) {
        fn_802A37C8(&aim, reinterpret_cast<const VEC3*>(placement));
        heading = RPGolMath::Heading(aim);
        UpdateRight();
    } else
        AimAtCup(straight);
    unk36 = 0;
    mUnk38 = profile->GetSkillLevel(0) <= 80.0f;
    avatar->SetReverseCulling(useModelA);
    PrepareShot(false);
    lastPosition.x = position.x;
    lastPosition.y = position.y;
    lastPosition.z = position.z;
    lastSurface = surface;
    limit = 1;
}
void RPGolPlayer::ResetPutt(bool retry, bool straight) {
    if (!retry) {
        const Vec* point = lbl_804BF868->GetPoint();
        position.x = point->x;
        position.y = point->y;
        position.z = point->z;
        AimAtCup(straight);
    }
    VEC2 xz;
    fn_802A39E0(&xz.x, &position.x);
    lbl_804BF908->GetGround(xz, NULL, NULL, &surface, NULL);
    f32* pos = ball->mpPosition;
    pos[0] = position.x;
    pos[1] = position.y;
    pos[2] = position.z;
    ball->mState = ball->mInitialState = surface;
    lastPosition.x = position.x;
    lastPosition.y = position.y;
    lastPosition.z = position.z;
    lastSurface = surface;
    VEC3 dir;
    fn_8029FC08(this, &dir);
    fn_8029F788(this, &dir, true);
}
void RPGolPlayer::PrepareShot(bool resume) {
    if (!resume)
        fn_80291690(lbl_804BF868);
    if (!resume) {
        mUnk74 = 0;
        swingFrame = 0;
        shot->ResetPlayer(useModelA);
        avatar->ClearBlends();
    }
    VEC3 dir;
    fn_8029FC08(this, &dir);
    fn_8029F788(this, &dir, !resume);
    trees = lbl_804BF868->CountTrees(&position, 200.0f);
    RPGolLayoutArg* arg = lbl_804BF948->GetArg();
    arg->mClub = !useModelA;
    arg->mUnkC4 = !IsGreen();
    for (int i = 0; i < 8; ++i)
        reactions[i] = 0;
}
extern "C" void fn_8029FBEC(VEC2* result, const VEC2& v) {
    f32 y = -v.y;
    f32 x = -v.x;
    result->y = y;
    result->x = x;
}
void RPGolPlayer::UpdateStance(bool reset) {
    VEC3 dir;
    fn_8029FC08(this, &dir);
    fn_8029F788(this, &dir, reset);
}
void RPGolPlayer::AdjustAim(bool left, bool right) {
    if (left) {
        if (aimSpeed < 0.0f)
            aimSpeed = 0.0f;
        f32 v = aimSpeed + 0.00035f;
        aimSpeed = v > 0.02f ? 0.02f : v;
        heading += aimSpeed;
        RPGolMath::SetHeading(aim, heading);
        UpdateRight();
    } else if (aimSpeed > 0.0f)
        aimSpeed = 0;
    if (right) {
        if (aimSpeed > 0.0f)
            aimSpeed = 0.0f;
        f32 v = aimSpeed - 0.00035f;
        aimSpeed = v < -0.02f ? -0.02f : v;
        heading += aimSpeed;
        RPGolMath::SetHeading(aim, heading);
        UpdateRight();
    } else if (aimSpeed < 0.0f)
        aimSpeed = 0;
    if (left || right) {
        sound->HoldRemote(0xb5, 1 << lbl_804BF8D0->settings->controller);
        sound->HoldRemote(0xb6, 1 << lbl_804BF8D0->settings->controller);
    }
}
bool RPGolPlayer::CheckSwing() {
    RPGolBall* current = lbl_804BF890->mpCurrentBall;
    RPGolShotData* input = shot;
    if (input->forced) {
        if (lbl_804BF900->index == 3) {
            if (input->IsFinished()) {
                unk34 = true;
                unk35 = false;
            }
        } else if (current->IsActive() &&
                   current->mUnk58 > current->mEndFrame) {
            unk34 = true;
            unk35 = false;
        }
    }
    if (fn_802B4794(shot, GetController(), &swingFrame)) {
        unk34 = false;
        unk35 = true;
        return true;
    }
    return false;
}
void RPGolPlayer::PlayAmbient() {
    switch (surface) {
    case 15:
        sound->Play(0x62);
        break;
    case 6:
    case 9:
        sound->Play(0x63);
        break;
    case 2:
        if (trees >= 3) {
            sound->Play(0x61);
            break;
        }
    default:
        sound->Play(0x64);
        break;
    }
    if (RPGolConfig::IsType1())
        sound->Play(0x65);
    if (RPGolConfig::IsType2())
        sound->Play(0x66);
}
void RPGolPlayer::UpdateAvatar() {
    f32 target = 1.0f;
    if (lbl_804BF900->index == 3) {
        f32 dist;
        if (shot->forced) {
            const Vec* pos = lbl_804BF890->mpCurrentBall->GetPosition();
            VEC2 diff(pos->x - position.x, pos->z - position.z);
            dist = nw4r::math::VEC2Len(&diff);
        } else
            dist = GetHorizontalDistance();
        f32 range = 25.0f - 0.0f;
        target = range == 0 ? 0.0f : 0.0f + 1.0f * (dist - 0.0f) / range;
        if (target < 0.0f)
            target = 0.0f;
        else if (target > 1.0f)
            target = 1.0f;
    }
    if (unk34)
        blend += 0.03f * (target - blend);
    else if (unk35)
        blend *= lbl_804BF900->index == 3 ? 0.9f : 0.64f;
    else
        blend *= 0.9f;
    avatar->SetBlend(blend);
    UpdateStance(false);
    struct Transform : RPGolUtlMtx {
        VEC3 t;
    };
    Transform m;
    m.t = VEC3(0, 0, 0);
    m.FromQuaternion(&jointRotation);
    nw4r::math::MTX34 joint(m.x.x, m.y.x, m.z.x, m.t.x, m.x.y, m.y.y, m.z.y,
                            m.t.y, m.x.z, m.y.z, m.z.z, m.t.z);
    avatar->SetJointTransform(joint);
    m.t.x = translation.x;
    m.t.y = translation.y;
    m.t.z = translation.z;
    m.FromQuaternion(&rotation);
    fn_802B1408(avatar, &m, IsGreen());
}
