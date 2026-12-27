#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytBackButton.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsNunchukCheckScene/RPSportsNunchukCheckScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPSystem.h>

extern "C" {
void fn_801AF58C(RPGrpRenderer*, int, RPGrpScreen*);
void fn_801AF454(RPGrpRenderer*);
}
class NunchukPanel {
public:
    void Load(u16 player, RPSysLytResAccessor* accessor, RPSysLayout* owner,
              RPSysMessage* msg) DECOMP_DONT_INLINE;
    void Reset() {
        active = false;
        in = false;
        out = false;
        ready = false;
        timer = 0;
        panes[0]->SetVisible(false);
    }
    bool active, ready;
    int timer;
    bool in, out;
    nw4r::lyt::Pane* panes[7];
    RPSysLytPicture* pictures[2];
    RPSysLytAnmObj* animations[8];
    RPSysLytTextBox* name;
    RPSysLayout* layout;
    RPSysMessage* message;
};
static const char* sArchive = "nunchukCheck.arc";
static const char* sLayout = "nunchukCheck_00.brlyt";
static const char* sGroups[] = {"N_nunchuk_01", "N_nunchuk_00"};
static const char* sLabels[] = {"T_nunchuk_00", "T_nunchuk_01"};
static const char* sPanes[][7] = {
    "N_player_00", "N_ok_00",     "N_LED_00",    "P_P1LED_00", "P_P2LED_00",
    "P_P3LED_00",  "P_P4LED_00",  "N_player_01", "N_ok_01",    "N_LED_01",
    "P_P1LED_01",  "P_P2LED_01",  "P_P3LED_01",  "P_P4LED_01", "N_player_02",
    "N_ok_02",     "N_LED_02",    "P_P1LED_02",  "P_P2LED_02", "P_P3LED_02",
    "P_P4LED_02",  "N_player_03", "N_ok_03",     "N_LED_03",   "P_P1LED_03",
    "P_P2LED_03",  "P_P3LED_03",  "P_P4LED_03"};
static const char* sAnimations[] = {
    "nunchukCheck_00_inOK_00.brlan",  "nunchukCheck_00_inOK_00.brlan",
    "nunchukCheck_00_outOK_00.brlan", "nunchukCheck_00_outOK_00.brlan",
    "nunchukCheck_00_LED_00.brlan",   "nunchukCheck_00_LED_00.brlan",
    "nunchukCheck_00_LED_00.brlan",   "nunchukCheck_00_LED_00.brlan"};
static const char* sPictures[][2] = {
    "P_pColor1_00", "P_pColor2_00", "P_pColor1_01", "P_pColor2_01",
    "P_pColor1_02", "P_pColor2_02", "P_pColor1_03", "P_pColor2_03"};
static const char* sNames[] = {"T_pName_00", "T_pName_01", "T_pName_02",
                               "T_pName_03"};
static const char* sPrompts[] = {"T_ok_00", "T_ok_01", "T_ok_02", "T_ok_03"};
static const u16 sMessages[] = {0x352, 0x353};
static inline bool IsSports() {
    return RPSysProjectLocal::GetInstance()->getPackType() ==
           RPSysSceneCreator::cPackType_SportsPack;
}
RPSportsNunchukCheckScene::~RPSportsNunchukCheckScene() {}
void RPSportsNunchukCheckScene::Initialize() {
    RPSndAudioMgr::GetInstance()->configureNoBgm();
    state = 0;
    current = 0;
    playerCount = RPSysPlayerMgr::GetInstance()->getPlayerNum();
    if (IsSports())
        boxing = IsBoxing();
    else
        boxing = false;
}
void RPSportsNunchukCheckScene::Configure() {
    RPGrpRenderer* renderer = RPGrpRenderer::GetCurrent();
    screen = new RPGrpScreen();
    screen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    fn_801AF58C(renderer, 0, screen);
    fn_801AF454(renderer);
    bool menu =
        IsSports() ? RPSportsStaticMem::GetInstance()->GetMode() == 2 : false;
    if (menu)
        back = new RPSportsLytBackButton(1);
    else
        back = new RPSportsLytBackButton(0);
    for (u8 i = 0; i < 4; i++)
        panels[i] = new NunchukPanel;
    RPGrpModelResManager::GetCurrent()->CreateResourceList(256);
    Initialize();
    RPSysKokeshiGenInfo info;
    info.SetWidth(128);
    info.SetHeight(128);
    info.SetIconView(RPSysKokeshiManager::cIconView_Front);
    info.SetGenType(RPSysKokeshiManager::cGenType_Player);
    for (current = 0; current < playerCount; current++) {
        info.SetPlayerNo(current);
        icons[current] = new RPSysKokeshiIcon(&info);
    }
}
void RPSportsNunchukCheckScene::LoadResource() {
    EGG::Archive* local = RPSysResourceManager::LoadGameLocalArchive();
    void* data = RPSysResourceManager::GetFileFromArchive(local, sArchive);
    RPSysLytResAccessor* accessor = RPSysLytResAccessor::create(NULL);
    accessor->mountArchive(data);
    layout = RPSysLayout::create(NULL, accessor, sLayout);
    for (u16 i = 0; i < 2; i++)
        groups[i] = layout->findPane(sGroups[i]);
    const void* common =
        RPSysResourceManager::GetMessageResource("common_message.bmg");
    RPSysMessage* commonMsg = new RPSysMessage(common, NULL);
    for (u16 i = 0; i < 2; i++)
        layout->findTextBox(sLabels[i])
            ->setMessage(commonMsg, sMessages[i], 0, 0);
    const void* sports =
        IsSports()
            ? RPSysResourceManager::GetMessageResource("sports_message.bmg")
            : common;
    message = new RPSysMessage(sports, NULL);
    back->LoadResource(local);
    for (u16 i = 0; i < 4; i++)
        panels[i]->Load(i, accessor, layout, commonMsg);
    for (current = 0; current < playerCount; current++)
        icons[current]->LoadResource(NULL);
}
void RPSportsNunchukCheckScene::Reset() {
    hidden = false;
    Initialize();
    groups[1]->SetVisible(false);
    groups[0]->SetVisible(false);
    back->Reset();
    focused = false;
    for (int i = 0; i < 4; i++) {
        panels[i]->Reset();
        stableFrames[i] = 0;
    }
    layout->reset();
}
void RPSportsNunchukCheckScene::UserDraw() {
    if (RPGrpRenderer::sCurrentViewNo == 0) {
        switch (RPGrpRenderer::sRenderPass) {
        case RPGrpRenderer::RENDERPASS_DRAW2D:
            if (!hidden) {
                layout->draw();
                back->Draw();
            }
            break;
        }
    }
}
struct RemoteSet {
    bool first, second, third, fourth;
    u32 mask;
    RemoteSet()
        : first(true), second(true), third(true), fourth(true), mask(0) {}
    void Add(int channel) {
        switch (channel) {
        case 0:
            if (first) {
                first = false;
                mask += 1;
            }
            break;
        case 1:
            if (second) {
                second = false;
                mask += 2;
            }
            break;
        case 2:
            if (third) {
                third = false;
                mask += 4;
            }
            break;
        case 3:
            if (fourth) {
                fourth = false;
                mask += 8;
            }
            break;
        }
    }
};
void RPSportsNunchukCheckScene::CheckControllers() {
    u8 count = 0;
    RemoteSet remotes;
    bool changed = false;
    for (current = 0; current < playerCount; current++) {
        bool ready;
        if (boxing) {
            ready = (EGG::CoreControllerMgr::instance()
                         ->getNthController(
                             RPSysPlayerMgr::GetInstance()->getChannel(current))
                         ->getDevType() == EGG::cDEV_FREESTYLE) == boxing;
        } else if (EGG::CoreControllerMgr::instance()
                       ->getNthController(
                           RPSysPlayerMgr::GetInstance()->getChannel(current))
                       ->getDevType() == EGG::cDEV_CORE) {
            if (++stableFrames[current] >= 20) {
                stableFrames[current] = 20;
                ready = true;
            } else
                ready = false;
        } else {
            stableFrames[current] = 0;
            ready = false;
        }
        if (!panels[current]->in && ready) {
            changed = true;
            remotes.Add(RPSysPlayerMgr::GetInstance()->getChannel(current));
        }
        count += ready;
        panels[current]->in = ready;
    }
    if (current == count)
        AllReady();
    else if (changed) {
        RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
            "RP_COMMON_SE_MESS_OK_01_CTSP", remotes.mask);
        RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
            "RP_COMMON_SE_MESS_OK_01_TVSP", remotes.mask);
    }
}
void RPSportsNunchukCheckScene::AllReady() {
    RemoteSet remotes;
    for (current = 0; current < playerCount; current++)
        remotes.Add(RPSysPlayerMgr::GetInstance()->getChannel(current));
    RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
        "RP_COMMON_SE_MESS_OK_02_CTSP", remotes.mask);
    RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
        "RP_COMMON_SE_MESS_OK_02_TVSP", remotes.mask);
    state = 2;
    timer = 48;
}
void RPSportsNunchukCheckScene::Advance() {
    if (IsSports()) {
        RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
        if (mem->GetMode() == 2)
            RPSysSceneCreator::GetInstance()->changeSceneAfterFade(
                RPSysGameOption::GetInstance()->getNextSceneID(), false);
        else if (mem->GetMode() == 1) {
            RPSysSceneCreator* creator = RPSysSceneCreator::GetInstance();
            creator->changeSceneAfterFade(
                creator->getSceneID(mem->GetCurrentSport()), false);
        } else if (mem->GetMode() == 0) {
            s32 id = RPSysSceneCreator::GetInstance()->getSceneID(
                mem->GetCurrentSport());
            RPSysSceneCreator::GetInstance()->changeSceneAfterFade(id, false);
        }
    } else
        RPSysSceneCreator::GetInstance()->changeSceneAfterFade(
            RPSysGameOption::GetInstance()->getNextSceneID(), false);
}
void RPSportsNunchukCheckScene::GoBack() {
    if (IsSports()) {
        RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
        if (mem->GetMode() == 2)
            RPSysSceneCreator::GetInstance()->changeSceneAfterFade(9, false);
        else if (mem->GetMode() == 1)
            state = 6;
        else if (mem->GetMode() == 0)
            RPSysSceneCreator::GetInstance()->changeSceneAfterFade(10, false);
    } else
        RPSysSceneCreator::GetInstance()->changeSceneAfterFade(
            RPSysGameOption::GetInstance()->getNextSceneID(), false);
}
void RPSportsNunchukCheckScene::UpdateBackButton() {
    const EGG::Vector2f& cursor =
        RPSysCursorDrawMgr::GetInstance()->getActiveCursorPos();
    EGG::Vector2f point;
    point.x = cursor.x;
    point.y = cursor.y;
    int channel = RPSysCursorDrawMgr::GetInstance()->getActiveCursorPlayer();
    if (back->IsInside(point)) {
        if (!focused) {
            back->Focus(channel);
            focused = true;
        }
        if (EGG::CoreControllerMgr::instance()
                ->getNthController(channel)
                ->downTrigger(0x800)) {
            back->Press();
            state = 4;
        }
    } else if (focused) {
        back->Unfocus();
        focused = false;
    }
    if (EGG::CoreControllerMgr::instance()
            ->getNthController(channel)
            ->downTrigger(0x1400) &&
        state == 1) {
        back->Press();
        state = 4;
    }
}
bool RPSportsNunchukCheckScene::IsBoxing() const {
    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    if (mem->GetMode() == 2)
        return GetSport(RPSysGameOption::GetInstance()->getNextSceneID()) == 3;
    return mem->GetCurrentSport() == 3;
}
int RPSportsNunchukCheckScene::GetSport(int scene) const {
    switch (scene) {
    case 3:
        return 0;
    case 6:
        return 1;
    case 5:
    case 14:
        return 2;
    case 7:
        return 3;
    case 4:
        return 4;
    default:
        return -1;
    }
}
void RPSportsNunchukCheckScene::Exit() {
    RPSysCursorDrawMgr::GetInstance()->fadeActiveCursor();
}
void NunchukPanel::Load(u16 player, RPSysLytResAccessor* accessor,
                        RPSysLayout* owner, RPSysMessage* msg) {
    layout = owner;
    message = msg;
    for (u16 i = 0; i < 8; i++)
        animations[i] = owner->createAnmObj(NULL, accessor, sAnimations[i]);
    for (u16 i = 0; i < 7; i++)
        panes[i] = owner->findPane(sPanes[player][i]);
    for (u16 i = 0; i < 2; i++) {
        pictures[i] = owner->findPicture(sPictures[player][i]);
        pictures[i]->applyPlayerColor(player);
    }
    layout->findTextBox(sPrompts[player])->setMessage(msg, 0x367, 0, 0);
    name = owner->findTextBox(sNames[player]);
}
