#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytTrainingResult.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayer.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsSkipAButton.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
static const char* sAnimations[] = {"trainingResult_00_inoutScene_00.brlan",
                                    "trainingResult_00_medal_00.brlan",
                                    "trainingResult_00_inIcon_00.brlan",
                                    "trainingResult_00_keepIcon_00.brlan",
                                    "trainingResult_00_tpaMedal_00.brlan",
                                    "trainingResult_00_activeButton_00.brlan",
                                    "trainingResult_00_pushButton_00.brlan",
                                    "trainingResult_00_offOnButton_00.brlan"};
static const char* sPanes[] = {"N_scene_00",  "N_button_00",  "N_face_00",
                               "N_medal_00",  "N_hiScore_00", "P_medal_00",
                               "P_button_00", "P_button_01",  "N_typeA_00",
                               "N_typeB_00",  "N_typeC_00"};
static const char* sLabels[] = {
    "T_gameTitle_00", "T_name_00",    "T_name_01",    "T_button_00",
    "T_button_01",    "T_hiScore_00", "T_hiScore_01", "T_score_09",
    "T_score_13",     "T_score_18",   "T_score_10",   "T_score_14",
    "T_score_15",     "T_score_11",   "T_score_16",   "T_score_17",
    "T_score_00",     "T_score_03",   "T_score_04",   "T_score_01",
    "T_score_05",     "T_score_06",   "T_score_02",   "T_score_07",
    "T_score_08"};
static const char* sMedalEffects[] = {
    "Scm_platinum_wait01", "Scm_platinum_wait02", "Scm_platinum_wait03",
    "Scm_gold_wait01",     "Scm_gold_wait02",     "Scm_silver_wait01",
    "Scm_silver_wait02",   "Scm_bronze_wait01",   "Scm_bronze_wait02"};

extern "C" {
void fn_801F1C2C(void*);
void fn_801C4914(void*);
void fn_801F18FC(void*, nw4r::math::VEC2, bool);
void fn_801F18E8(void*);
void fn_801C48F4(void*, void*);
int fn_801C4900(void*, void*);
}

static f32 sPromptDelay = 60.0f;
static f32 sCloseDelay = 15.0f;
static f32 sHideDelay = 3.0f;
static f32 sResultDelay = 20.0f;
static f32 sEffectX = -3.0f;
static f32 sEffectY = 3.0f;

void TrainingResultState::Begin() {
    (owner->*begin)();
}
void TrainingResultState::Update() {
    (owner->*update)();
}
RPSportsLytTrainingResult::~RPSportsLytTrainingResult() {}
TrainingResultState::~TrainingResultState() {}

struct TrainingButtonInfo {
    int index;
    RPSysLayout* layout;
    RPSysLytResAccessor* accessor;
    const char *pane, *bounds, *active, *unk18, *push;
};
struct TrainingButton {
    u8 data[0x10];
    TrainingButton *right, *left;
    u8 unk18[0x44 - 0x18];
};
extern "C" TrainingButton* fn_801F17D4(TrainingButton*, TrainingButtonInfo*);
extern "C" void fn_801F1CB0(void*, TrainingButton*);
extern "C" void fn_801F1CDC(void*, RPSysMessage*);

void RPSportsLytTrainingResult::LoadResource(EGG::Archive* archive,
                                             RPSysMessage* messages) {
    message = messages;
    RPSysLytResAccessor* accessor = RPSysLytResAccessor::create(NULL);
    accessor->mountArchive(RPSysResourceManager::GetFileFromArchive(
                               archive, "trainingResult.arc", NULL),
                           NULL);
    layout = RPSysLayout::create(NULL, accessor, "trainingResult_00.brlyt");
    for (int i = 0; i < 8; ++i)
        animations[i] = layout->createAnmObj(NULL, accessor, sAnimations[i]);
    for (int i = 0; i < 11; ++i)
        panes[i] = layout->findPane(sPanes[i]);
    TrainingButtonInfo info = {};
    info.index = 0;
    info.layout = layout;
    info.accessor = accessor;
    info.pane = "P_button_00";
    info.bounds = "B_button_00";
    info.active = "trainingResult_00_activeButton_00.brlan";
    info.push = "trainingResult_00_pushButton_00.brlan";
    TrainingButton* first = new TrainingButton;
    if (first)
        first = fn_801F17D4(first, &info);
    info.index = 1;
    info.pane = "P_button_01";
    info.bounds = "B_button_01";
    TrainingButton* second = new TrainingButton;
    if (second)
        second = fn_801F17D4(second, &info);
    first->right = second;
    second->left = first;
    fn_801F1CB0(&menu, second);
    fn_801F1CB0(&menu, first);
    fn_801F1CDC(&menu, messages);
}

void RPSportsLytTrainingResult::Reset() {
    fn_801F1C2C(&menu);
    layout->unbindAllAnmObj();
    phase = 0;
    timer = 0.0f;
    menuActive = false;
    visible = false;
    choice = -1;
    fn_801C4914(this);
    int sport = RPSportsBaseScene::GetInstance()->GetSport();
    int event = RPSportsStaticMem::GetInstance()->GetCurrentEvent();
    scoreFormat = 0;
    switch (sport) {
    case 0:
        if (event == 0)
            scoreFormat = 1;
        break;
    case 3:
        if (event == 1 || event == 2)
            scoreFormat = 2;
        break;
    }
    for (int i = 0; i < 9; ++i)
        effects[i]->forceKill();
}
inline nw4r::math::VEC3 RPSportsLytTrainingResult::GetMedalPosition() const {
    const nw4r::math::MTX34& m = panes[3]->GetGlobalMtx();
    return nw4r::math::VEC3(m._03 + sEffectX, m._13 + sEffectY, m._23);
}
void RPSportsLytTrainingResult::Calculate() {
    UpdateState();
    nw4r::math::VEC3 position = GetMedalPosition();
    for (int i = 0; i < 9; ++i) {
        effects[i]->setPos(position);
        effects[i]->update();
    }
    if (menuActive)
        fn_801F18FC(&menu,
                    RPSysCursorDrawMgr::GetInstance()->getActiveCursorPos(),
                    true);
}
void RPSportsLytTrainingResult::Draw() {
    if (visible) {
        panes[0]->SetVisible(true);
        panes[4]->SetVisible(false);
        layout->draw();
        RPSportsPlayer* player =
            RPSportsPlayerMgr::GetInstance()->GetPlayer(-1);
        GXColor tint = {255, 255, 255, panes[0]->GetGlbAlpha()};
        RPGrpScreen* screen = RPGrpRenderer::GetCurrentScreen();
        RPSysLayout::drawKokeshiIcon(screen, panes[2], player->GetIcon(), tint);
        RPGrpRenderer::PrepareLayoutDraw();
        panes[0]->SetVisible(false);
        panes[4]->SetVisible(true);
        RPSysLayout::drawInit();
        layout->draw();
        panes[0]->SetVisible(true);
        panes[4]->SetVisible(true);
        if (menuActive)
            fn_801F18E8(&menu);
    }
}
void RPSportsLytTrainingResult::Start() {
    fn_801C48F4(this, states[0]);
}
bool RPSportsLytTrainingResult::IsFinished() {
    if (fn_801C4900(this, states[7]) || fn_801C4900(this, states[8]))
        return true;
    return false;
}
void RPSportsLytTrainingResult::OnChange() {}
void RPSportsLytTrainingResult::UpdateOpen() {
    RPSportsPlayer* player = RPSportsPlayerMgr::GetInstance()->GetPlayer(-1);
    RPSysKokeshiGenInfo info = player->GetIcon()->GetGenInfo();
    if (player->GetTrainingPlayCount() <= 1) {
        if (player->HasNewMedal())
            fn_801C48F4(this, states[2]);
        else
            fn_801C48F4(this, states[3]);
    } else if (player->HasNewBest())
        fn_801C48F4(this, states[1]);
    else
        fn_801C48F4(this, states[3]);
    layout->calc();
}
void RPSportsLytTrainingResult::BeginRecord() {
    phase = 0;
    timer = 0.0f;
    layout->findTextBox(sLabels[5])
        ->setMessage(RPSportsBaseScene::GetInstance()->GetMessage(), 0x7405, 0,
                     0);
    layout->findTextBox(sLabels[6])
        ->setMessage(RPSportsBaseScene::GetInstance()->GetMessage(), 0x7405, 0,
                     0);
    if (!RPSportsPlayerMgr::GetInstance()->GetPlayer(-1)->HasNewMedal())
        RPSndAudioMgr::GetInstance()->startSystemSe(
            "VOICE_TR_Common_HighScore");
}
void RPSportsLytTrainingResult::BeginWait() {
    phase = 0;
    timer = 0.0f;
}
void RPSportsLytTrainingResult::Wait() {
    RPSportsPlayerMgr* players = RPSportsPlayerMgr::GetInstance();
    if (timer > sResultDelay) {
        if (players->GetPlayerNum() <= 1)
            fn_801C48F4(this, states[4]);
        else
            fn_801C48F4(this, states[5]);
    }
    timer += 1.0f;
    layout->calc();
}
void RPSportsLytTrainingResult::BeginChoice() {
    animations[7]->setRate(1.0f);
    animations[7]->play();
    menuActive = true;
}
void RPSportsLytTrainingResult::UpdateChoice() {
    switch (menu.choice) {
    case 0:
        choice = 0;
        break;
    case 1:
        choice = 1;
        break;
    }
    if (choice != -1)
        fn_801C48F4(this, states[8]);
    layout->calc();
}
void RPSportsLytTrainingResult::BeginPrompt() {
    timer = 0.0f;
    RPSportsSkipAButton* prompt =
        RPSportsBaseScene::GetInstance()->GetSkipAButton();
    int player = RPSportsPlayerMgr::GetInstance()->GetCurrentPlayer();
    prompt->Reset();
    prompt->DisableAllPlayers();
    prompt->EnablePlayer(player);
    prompt->Start(layout->findPane("N_AButton_00"), 0.0f, 0.0f,
                  RPSportsSkipAButton::AllEnabledRemotes);
}
void RPSportsLytTrainingResult::UpdatePrompt() {
    RPSportsPlayerMgr* players = RPSportsPlayerMgr::GetInstance();
    int player = players->GetCurrentPlayer();
    int count = players->GetPlayerNum();
    if (timer > sPromptDelay) {
        if (RPSportsBaseScene::GetInstance()->GetSkipAButton()->IsFinished()) {
            choice = 2;
            if (count == 1)
                fn_801C48F4(this, states[8]);
            else if (player == count - 1)
                fn_801C48F4(this, states[6]);
            else
                fn_801C48F4(this, states[8]);
        }
    } else
        timer += 1.0f;
    layout->calc();
}
void RPSportsLytTrainingResult::BeginClose() {
    phase = 0;
    timer = 0.0f;
}
void RPSportsLytTrainingResult::UpdateClose() {
    switch (phase) {
    case 0:
        if (timer > sCloseDelay) {
            animations[0]->setRate(-1.0f);
            animations[0]->playFromEnd();
            timer = 0.0f;
            ++phase;
        }
        break;
    case 1:
        if (timer > sHideDelay) {
            for (int i = 0; i < 9; ++i)
                effects[i]->forceKill();
            panes[3]->SetVisible(false);
            ++phase;
        }
        break;
    case 2:
        if (animations[0]->isFinished())
            fn_801C48F4(this, states[7]);
        break;
    }
    timer += 1.0f;
    layout->calc();
}
void RPSportsLytTrainingResult::BeginClosingLayout() {}
void RPSportsLytTrainingResult::UpdateClosingLayout() {
    layout->calc();
}
void RPSportsLytTrainingResult::BeginDone() {
    visible = false;
}
void RPSportsLytTrainingResult::UpdateDone() {}
extern "C" void fn_802013D0(RPSportsLytTrainingResult*);
void RPSportsLytTrainingResult::BeginOpen() {
    layout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(animations[0], panes[0], true);
    animations[0]->setRate(1.0f);
    animations[0]->play();
    panes[3]->SetVisible(false);
    RPSysLayout::bindAnmObjToPane(animations[7], panes[1], true);
    animations[7]->reset();
    animations[7]->stop();
    animations[7]->setFrame(0.0f);
    RPSysLayout::bindAnmObjToPane(animations[2], panes[4], true);
    animations[2]->reset();
    animations[2]->stop();
    animations[2]->setFrame(0.0f);
    panes[8]->SetVisible(scoreFormat == 0);
    panes[9]->SetVisible(scoreFormat == 1);
    panes[10]->SetVisible(scoreFormat == 2);
    fn_802013D0(this);
    int player = RPSportsPlayerMgr::GetInstance()->GetCurrentPlayer();
    layout->findWindow("W_face_01")->applyPlayerColor(player, true);
    visible = true;
    choice = -1;
}
void RPSportsLytTrainingResult::FlashMedal() {
    nw4r::math::VEC3 position = GetMedalPosition();
    switch (medal) {
    case 0: {
        RPSysEffect effect("Scm_medalbronze_flash", 0, 0);
        effect.create();
        effect.setPos(position);
        effect.update();
        break;
    }
    case 1: {
        RPSysEffect effect("Scm_medalsilver_flash", 0, 0);
        effect.create();
        effect.setPos(position);
        effect.update();
        break;
    }
    case 2: {
        RPSysEffect effect("Scm_medalgold_flash", 0, 0);
        effect.create();
        effect.setPos(position);
        effect.update();
        break;
    }
    case 3: {
        RPSysEffect effect("Scm_medalplatinum_flash", 0, 0);
        effect.create();
        effect.setPos(position);
        effect.update();
        break;
    }
    }
}
