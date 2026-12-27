#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolBall.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>
#include <Pack/RPSports/RPGolScene/RPGolLayoutManager.h>
#include <Pack/RPSports/RPGolScene/RPGolMain.h>
#include <Pack/RPSports/RPGolScene/RPGolMath.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <egg/core/eggController.h>
#include <egg/gfxe/eggDrawGX.h>

using namespace nw4r::math;
using EGG::DrawGX;

class RPGolKCol;
struct GolfDemoContext;
class RPGolClubManager {
public:
    u8 pad[0x1C];
    int index;
};

extern RPGolKCol* lbl_804BF908;
extern GolfDemoContext* lbl_804BF868;
extern RPGolClubManager* lbl_804BF900;
extern const f32 lbl_804C44A8;
extern "C" {
void fn_802A0B9C(ClubSettings*, int);
void fn_802A0B94(ClubSettings*);
void fn_802A08A0(ClubSettings*, int);
void fn_802A0320(ClubSettings*, int);
void fn_802B25D0();
void fn_802B240C();
void fn_802B23BC();
bool fn_8029D3AC();
int fn_8029CB1C();
int fn_8029CC54(int, int);
bool fn_8029CB14();
bool fn_8029CB74();
const Vec* fn_80292294(GolfDemoContext*);
void fn_8029E684(ClubSettings*);
void fn_8029E62C(ClubSettings*, int);
void fn_8029EA94(ClubSettings*);
f32 fn_8029E6D8(ClubSettings*);
int fn_80290FA0(GolfDemoContext*);
bool fn_8029256C(GolfDemoContext*);
void fn_8029F484(ClubSettings*);
f32 fn_802A98D8();
bool fn_802A3DE4(RPGolKCol*, const VEC2&, VEC3*, void*, void*, void*);
f32 fn_8029792C();
void fn_8029F41C(ClubSettings*);
void fn_80290DA4(GolfDemoContext*);
EGG::CoreController* fn_802A0CA8(ClubSettings*);
bool fn_8029EA9C(ClubSettings*);
void fn_8029ED2C(ClubSettings*, bool, bool);
void fn_802912AC(GolfDemoContext*);
void fn_802A9BC8(RPGolClubManager*, int);
void fn_802A8850(RPGolClubManager*);
bool fn_8029EB80(ClubSettings*, bool);
void fn_80291294(GolfDemoContext*);
void fn_8029E63C(ClubSettings*);
bool fn_8029EC30(ClubSettings*);
void fn_8029EAC0(ClubSettings*);
void fn_80297868(RPGolBall*, RPGolShotData*);
void fn_802A8FE4(RPGolClubManager*, u16, f32, int, int);
void fn_802A0318(ClubSettings*);
void fn_8029EACC(ClubSettings*);
}

RPGolPlayerManager* lbl_804BF8D0;
static const f32 sGuideScale[] = {1.6f, 1.9f, 2.2f, 2.2f};
static const GXColor sGuideColor = {32, 64, 255, 110};

static inline bool IsGreen(u16 surface) {
    bool green = false;
    int offset = surface + static_cast<u16>(-6);
    if (static_cast<u16>(offset) <= 5 && ((1u << offset) & 0x31)) {
        green = true;
    }
    return green;
}

static inline bool HasPower(const ClubSettings* settings) {
    return 0.0f != settings->mUnk74;
}

static inline bool IsPutting(const RPGolPlayerManager* manager) {
    bool putting = false;
    if (IsGreen(manager->settings->surface) && !HasPower(manager->settings)) putting = true;
    return putting;
}

inline bool RPGolPlayerManager::ShowGuide() const {
    bool show = false;
    if (IsPutting(this) && shotEnabled) show = true;
    return show;
}

inline RPGolPlayerManager::RPGolPlayerManager() {
    for (int i = 0; i < 4; ++i) {
        fn_802A0B9C(&players[i], i);
    }
    fn_802B25D0();
    helpBalls = new RPGolModel[3];
    helpSquare = new RPGolModel;
    playerCount = RPSportsPlayerMgr::GetInstance()->GetPlayerNum();
}

void RPGolPlayerManager::CreateInstance() {
    lbl_804BF8D0 = new RPGolPlayerManager();
}

void RPGolPlayerManager::DestroyInstance() {
    delete lbl_804BF8D0;
    lbl_804BF8D0 = NULL;
}

RPGolPlayerManager::~RPGolPlayerManager() {}

void RPGolPlayerManager::LoadResource() {
    for (int i = 0; i < 4; ++i) {
        fn_802A0B94(&players[i]);
    }
    RPGrpHandle handle = RPGolResourceManager::createModel(
        "G3D/glf_Help.brres", RPGolResourceManager::EArchive_GameCommon);
    for (int i = 0; i < 3; ++i) {
        helpBalls[i].Create(handle, "glf_HelpBall", 0, 0, 1, 0, 0, 1);
        RPGrpModelMaterial* mat = helpBalls[i].mpModel->GetMaterialByIndex(0);
        mat->GetMatTevColor()->colors[0].a = 196;
        mat->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_ResMatTev);
    }
    helpSquare->Create(handle, "glf_HelpSquare", 0, 0, 1, 0, 0, 1);
    helpSquare->StartAnimation(handle, RPGrpModelAnm::Anm_Clr, "glf_HelpSquare", 1);
    fn_802B240C();
}

void RPGolPlayerManager::Reset() {
    settings = players;
    if (fn_8029D3AC()) {
        settings += RPSportsPlayerMgr::GetInstance()->GetCurrentPlayer();
    } else if (static_cast<u32>(lbl_804BF8C4->mode - 9) <= 3) {
        SetOrder(fn_8029CB1C());
        settings = &players[order[0]];
    }
    mUnk33C = false;
    shotEnabled = false;
    practiceCount = 0;
    for (int i = 0; i < 4; ++i) {
        fn_802A08A0(&players[i], i);
    }
    firstShot = false;
}

void RPGolPlayerManager::StartHole(int player) {
    if (static_cast<u32>(lbl_804BF8C4->mode - 9) <= 3 && player == 0) {
        SelectPlayer();
    }
    fn_802A0320(settings, player);
    mUnk33C = true;
    holdFrames = 0;
    delay = 0;
    if (player == 0) {
        guideVisible = false;
    }
}

void RPGolPlayerManager::UpdateGuide() {
    fn_8029F484(settings);
    if (!mUnk33C) return;
    bool show = false;
    bool putting = false;
    bool green = false;
    ClubSettings* current = settings;
    int offset = current->surface + static_cast<u16>(-6);
    if (static_cast<u16>(offset) <= 5 && ((1u << offset) & 0x31)) green = true;
    if (green && !HasPower(current)) putting = true;
    if (putting && shotEnabled) show = true;
    if (show) {
        VEC2 step;
        step = current->aim;
        f32 length = lbl_804C44A8 * fn_802A98D8();
        length *= 0.125f;
        step.x *= length;
        step.y *= length;
        guide[0].x = settings->position.x;
        guide[0].y = settings->position.y;
        guide[0].z = settings->position.z;
        RPGolKCol* col = lbl_804BF908;
        for (int i = 1; i < 33; ++i) {
            guide[i].x = step.x + guide[i - 1].x;
            guide[i].z = step.y + guide[i - 1].z;
            VEC2 xz;
            VEC3 ground;
            fn_802A39E0(&xz.x, &guide[i].x);
            if (fn_802A3DE4(col, xz, &ground, NULL, NULL, NULL)) {
                guide[i].y = ground.y + fn_8029792C();
            } else {
                guide[i].y = guide[i - 1].y;
            }
        }
    }
}

void RPGolPlayerManager::UpdateModels() {
    fn_8029F41C(settings);
    helpSquare->UpdateFrame();
    if (!ShowGuide()) {
        return;
    }
    for (int i = 0; i < 3; ++i) {
        f32 scale = sGuideScale[i];
        *reinterpret_cast<VEC3*>(helpBalls[i].mScale) = VEC3(scale, scale, scale);
        VEC3 point = guide[(i + 1) * 8];
        point.y += (sGuideScale[i] - 1.0f) * fn_8029792C();
        *reinterpret_cast<VEC3*>(helpBalls[i].mpPosition) = point;
        helpBalls[i].ApplyTransform();
        helpBalls[i].CalcAndEntry();
    }
    *reinterpret_cast<VEC3*>(helpSquare->mScale) = VEC3(3.5f, 3.5f, 3.5f);
    VEC3 point = guide[32];
    point.y += 6.0f * fn_8029792C();
    *reinterpret_cast<VEC3*>(helpSquare->mpPosition) = point;
    helpSquare->ApplyTransform();
    helpSquare->CalcAndEntry();
    if (0.0f == helpSquare->mpModel->GetModelAnm()->GetFrame(RPGrpModelAnm::Anm_Clr, 0)) {
        fn_802B23BC();
        fn_80290DA4(lbl_804BF868);
    }
}

static inline void SelectClub(EGG::CoreController* controller) {
    if (!controller->down(3)) {
        if (controller->downTrigger(8)) fn_802A9BC8(lbl_804BF900, 0);
        if (controller->downTrigger(4)) fn_802A9BC8(lbl_804BF900, 1);
    }
}

static inline bool LockedMode(int mode) {
    bool locked = false;
    if (mode == 5 || mode == 8) locked = true;
    return locked;
}

static inline bool CanPractice(u16 surface) {
    bool result = true;
    if (!IsGreen(surface) && surface != 9) result = false;
    return result;
}

void RPGolPlayerManager::Step() {
    EGG::CoreController* controller = fn_802A0CA8(settings);
    RPGolBall* ball = lbl_804BF890->mpCurrentBall;
    if (mUnk33C) {
        bool left = controller->down(1);
        bool right = controller->down(2);
        if (shotEnabled) {
            if (fn_8029EA9C(settings)) {
                if (!HasPower(settings)) {
                    fn_8029ED2C(settings, left, right);
                    if (controller->downTrigger(0x200) && !LockedMode(lbl_804BF8C4->mode)) {
                        fn_802912AC(lbl_804BF868);
                    }
                    if (IsGreen(settings->surface) && controller->downTrigger(0x100) && !LockedMode(lbl_804BF8C4->mode)) {
                        RPGolCameraManager::UpdateShot();
                    }
                    SelectClub(controller);
                }
                fn_802A8850(lbl_804BF900);
            }
            if (delay > 0) --delay;
            if (delay == 0 && controller->down(0x800) && fn_8029EB80(settings, true)) {
                lbl_804BF850->DisableScene();
                fn_80291294(lbl_804BF868);
                RPGolCameraManager::ClearShotFlag();
                ++holdFrames;
            } else {
                lbl_804BF850->EnableScene();
                fn_8029EB80(settings, false);
                holdFrames = 0;
            }
        } else if (firstShot && fn_8029EA9C(settings)) {
            fn_8029ED2C(settings, left, right);
            SelectClub(controller);
        }
    }
    if (mUnk33C && !shotEnabled) {
        fn_8029EB80(settings, false);
        holdFrames = 0;
    }
    if (holdFrames > 0 && holdFrames < 8) fn_8029E63C(settings);
    if (fn_8029EC30(settings) && shotEnabled) {
        if (holdFrames > 20) {
            ClubSettings* current = settings;
            fn_8029EAC0(current);
            fn_80297868(ball, current->shot);
            mUnk33C = false;
            shotEnabled = false;
            f32 power = settings->shot->power;
            fn_802A8FE4(lbl_804BF900, settings->surface, power, 0, 0);
            fn_802A0318(settings);
        } else {
            if (CanPractice(settings->surface) && lbl_804BF900->index == 3) {
                fn_802A8FE4(lbl_804BF900, settings->surface, settings->shot->power, 1, 0);
            }
            ++practiceCount;
        }
    }
    fn_8029EACC(settings);
}

void RPGolPlayerManager::DrawGuide() {
    if (mUnk33C && ShowGuide()) {
        DrawGX::BeginDrawLine(DrawGX::COLORCHAN_COLOR, DrawGX::ZMODE_XLU);
        DrawGX::DrawLineStrip(guide, 33, sGuideColor, 18);
    }
}

void RPGolPlayerManager::EndShot() {
    if (shotEnabled) fn_8029E62C(settings, 0);
    fn_8029EA94(settings);
}

bool RPGolPlayerManager::HideGuide() {
    if (lbl_804BF860->IsDemoPlaying()) return true;
    if (RPGolCameraManager::IsAlternateShot()) return true;
    if (lbl_804BF850->mUnk11) return true;
    if (lbl_804BF870->HideInset()) return true;
    return !lbl_804BF8D0->guideVisible;
}

void RPGolPlayerManager::UpdateLayout() {
    RPGolLayoutArg* arg = lbl_804BF948->GetArg();
    arg->mUnk38 = 0.0f != settings->mUnk74;
    arg->mUseShortDistance = IsGreen(settings->surface);
    arg->SetDistance(fn_8029E6D8(settings));
    arg->mWindSpeed = fn_80290FA0(lbl_804BF868);
    arg->mClubIndex = lbl_804BF900->index;
    arg->mUnkCC = !fn_8029256C(lbl_804BF868);
    if (fn_8029CB14()) arg->mUnk38 = true;
}

bool RPGolPlayerManager::AllFinished() const {
    bool result = true;
    for (int i = 0; i < playerCount; ++i) {
        if (!players[i].finished) result = false;
    }
    return result;
}

void RPGolPlayerManager::SelectPlayer() {
    settings = &players[playerCount];
    f32 farthest = 1.17549435e-38f;
    bool allOnGreen = true;
    for (int i = 0; i < playerCount; ++i) {
        ClubSettings* p = &players[order[i]];
        if (p->finished) continue;
        if (p->strokes == 0) {
            settings = p;
            break;
        }
        f32 distance = FSqrt(PSVECSquareDistance(&p->lastPosition, fn_80292294(lbl_804BF868)));
        bool green = IsGreen(p->lastSurface);
        bool skip = !allOnGreen && green;
        bool priority = allOnGreen && !green;
        if ((distance > farthest && !skip) || priority) {
            farthest = distance;
            settings = p;
            if (!green) allOnGreen = false;
        }
    }
}

void RPGolPlayerManager::SetOrder(int hole) {
    if (hole == 0) {
        for (int i = 0; i < playerCount; ++i) order[i] = i;
        return;
    }
    int previous = hole - 1;
    SetOrder(previous);
    int scores[4];
    int sorted[4];
    for (int i = 0; i < playerCount; ++i) scores[i] = fn_8029CC54(previous, i);
    for (int i = 0; i < playerCount; ++i) {
        int best = 999;
        int player = playerCount;
        for (int j = 0; j < playerCount; ++j) {
            int index = order[j];
            if (scores[index] < best) {
                best = scores[index];
                player = index;
            }
        }
        sorted[i] = player;
        scores[player] = 999;
    }
    for (int i = 0; i < playerCount; ++i) order[i] = sorted[i];
}

void RPGolPlayerManager::FinishCurrent() {
    fn_8029E684(lbl_804BF8D0->settings);
}

void RPGolPlayerManager::CheckFirstShot() {
    if (!fn_8029CB74()) {
        firstShot = false;
        return;
    }
    if (settings != players || settings->strokes != 1) {
        firstShot = false;
        return;
    }
    for (int i = 0; i < playerCount; ++i) {
        if (!players[i].mUnk38) {
            firstShot = false;
            return;
        }
    }
    if (fn_8029CB14()) {
        firstShot = false;
        return;
    }
    firstShot = true;
}

void RPGolPlayerManager::DelayShot() {
    delay = 30;
}
