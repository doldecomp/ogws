#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLayoutUtility.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytTrainingMenu.h>
#include <Pack/RPSystem/RPSysGameOption.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <egg/gfxe/eggScreen.h>
using nw4r::lyt::Pane;
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsTrainingMenuScene/RPSportsTrainingMenuScene.h>
using nw4r::math::VEC2;
class RPUtlLytButton {
public:
    RPUtlLytButton();
    u8 data[0x30];
    int unk30;
    u8 unk34[0x80];
    bool unkB4;
    bool unkB5;
    u8 unkB6[6];
};
class RPSportsLayoutButtonMgr {
public:
    RPSportsLayoutButtonMgr();
    u8 data[0x324];
};
extern "C" {
void fn_801CB3B8(void*);
RPUtlLytButton* fn_801CBB00(void*);
void fn_801CB574(RPUtlLytButton*, Pane*);
void fn_801CB56C(RPUtlLytButton*, Pane*);
void fn_801CB57C(RPUtlLytButton*, int, RPSysLytAnmObj*);
void fn_801CB524(RPUtlLytButton*, int, int);
void fn_801CB51C(RPUtlLytButton*, int, int);
void fn_801CE404(RPSportsLayoutButtonMgr*, int, RPUtlLytButton*);
void fn_801CE31C(RPSportsLayoutButtonMgr*, int, int, RPSysLayout*);
int fn_801CE040(RPSportsLayoutButtonMgr*, int);
void fn_801CE228(RPSportsLayoutButtonMgr*, RPSysLayout*);
int fn_801CE28C(RPSportsLayoutButtonMgr*, nw4r::math::VEC2, RPSysLayout*);
Pane* fn_801CE134(RPSportsLayoutButtonMgr*, int);
void fn_801D79F0(RPSportsLytMenuFrame*);
void fn_801D6AE4(RPSportsLytMenuFrame*, int, RPSysMessage*, u32, u32, int, ...);

bool fn_801D71E0(RPSportsLytMenuFrame*);
void fn_801D7210(RPSportsLytMenuFrame*, u32);
void fn_801D7220(RPSportsLytMenuFrame*, int, int);
bool fn_801D72EC(RPSportsLytMenuFrame*, const VEC2*);
bool fn_801D7374(RPSportsLytMenuFrame*);
void fn_801D715C(RPSportsLytMenuFrame*);
void fn_801D636C(RPSportsLytMenuFrame*);
void fn_801D6358(RPSportsLytMenuFrame*);
void fn_801D6E40(RPSportsLytMenuFrame*, int, int, RPSysMessage*, u32, u32, int,
                 ...);
void fn_801D6224(RPSportsLytMenuFrame*, int, int, RPSysMessage*, u32, u32, int,
                 ...);
void fn_801D6160(RPSportsLytMenuFrame*, int, RPSysMessage*, u32, u32, int, ...);
void fn_801CB504(RPUtlLytButton*, bool);
int fn_801CB52C(RPUtlLytButton*);
Pane* fn_801CB564(RPUtlLytButton*);
}
static const f32 sInvalidPointer[] = {-5000.0f};
static const u32 sTitles[][2] = {
    {29210, 0}, {29211, 0}, {29212, 0}, {29213, 0}, {29214, 0}};
static const u32 sMessages[][2] = {{29200, 0}, {450, 1}, {450, 0}};
static const u32 sHints[][2] = {{29230, 0}, {29231, 0}, {29232, 0}, {29233, 0},
                                {29235, 0}, {29234, 0}, {29236, 0}, {29238, 0},
                                {29237, 0}, {29239, 0}, {29240, 0}, {29241, 0},
                                {29244, 0}, {29243, 0}, {29242, 0}, {29310, 0}};
static const char* sButtons[15][3] = {
    "P_gameButton_00", "B_gameButton_00", "?????",           "P_gameButton_01",
    "B_gameButton_01", "P_cover_01",      "P_gameButton_02", "B_gameButton_02",
    "P_cover_02",      "P_gameButton_03", "B_gameButton_03", "?????",
    "P_gameButton_04", "B_gameButton_04", "P_cover_04",      "P_gameButton_05",
    "B_gameButton_05", "P_cover_05",      "P_gameButton_06", "B_gameButton_06",
    "??????",          "P_gameButton_07", "B_gameButton_07", "P_cover_07",
    "P_gameButton_08", "B_gameButton_08", "P_cover_08",      "P_gameButton_09",
    "B_gameButton_09", "??????",          "P_gameButton_10", "B_gameButton_10",
    "P_cover_10",      "P_gameButton_11", "B_gameButton_11", "P_cover_11",
    "P_gameButton_12", "B_gameButton_12", "??????",          "P_gameButton_13",
    "B_gameButton_13", "P_cover_13",      "P_gameButton_14", "B_gameButton_14",
    "P_cover_14"};
static const char* sBars[] = {"W_sports_00", "W_sports_01", "W_sports_02",
                              "W_sports_03", "W_sports_04"};
static const char* sNames[] = {"T_sportsName_00", "T_sportsName_01",
                               "T_sportsName_02", "T_sportsName_03",
                               "T_sportsName_04"};
static const char* sBarActions[] = {"training_00_sportsTitle_00.brlan",
                                    "training_00_upSportsTitle_00.brlan",
                                    "training_00_downSportsTitle_00.brlan"};
static const char* sActions[] = {"training_00_Button_00.brlan",
                                 "training_00_activeButton_00.brlan",
                                 "training_00_pushButton_00.brlan", NULL};
static const char* sCoverAction = "training_00_open_00.brlan";

void RPSportsLytTrainingMenu::Load(EGG::Archive*, EGG::Archive*) {}

void RPSportsLytTrainingMenu::Configure() {
    accessor = RPSysLytResAccessor::create(NULL);
    focus = 0;
    current = 0;
    selection = 0;
}

void RPSportsLytTrainingMenu::LoadResources(EGG::Archive* local,
                                            EGG::Archive* shared,
                                            EGG::Archive* common) {
    accessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(local, "training.arc"));
    layout = RPSysLayout::create(NULL, accessor, "training_00.brlyt");
    intro =
        layout->createAnmObj(NULL, accessor, "training_00_inFrame_00.brlan");
    intro->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
    layout->bindAnmObjToPane(intro, "N_scene_00", true);
    timer = (intro->getEndFrame() - intro->getStartFrame()) / intro->getRate();
    cursor.LoadResource(shared);
    const void* sports =
        RPSysResourceManager::GetMessageResource("sports_message.bmg");
    sportsMsg = new RPSysMessage(sports, NULL);
    CreateButtons(layout);
    const void* messages =
        RPSysResourceManager::GetMessageResource("common_message.bmg");
    commonMsg = new RPSysMessage(messages, NULL);
    void* breff = RPSysResourceManager::GetFileFromArchive(
        common, "Effect/sports_training.breff");
    void* breft = RPSysResourceManager::GetFileFromArchive(
        common, "Effect/sports_training.breft");
    RPSportsTrainingMenuScene::GetInstance()
        ->GetEffectCreator()
        ->setEffectResource(breff, breft);
    if (EGG::Screen::GetTVMode() == EGG::Screen::TV_MODE_WIDE)
        effect = new RPSysEffect("Str_panel_open", 2, 0);
    else
        effect = new RPSysEffect("Str_panel_open_std", 2, 0);
}

void RPSportsLytTrainingMenu::Reset() {
    ResetSelection();
    UpdateUnlocks();
    ResetButtons(layout);
    pointing = true;
    usingKeys = false;
    cursor.Reset();
    cursorPane = NULL;
    SetLabels();
    state = 2;
    root = layout->findPane("RootPane");
    root->SetVisible(false);
    playSound = false;
    titleTimer = 20;
    fn_801CE228(manager, layout);
    fn_801CE228(barManager, layout);
    cursor.SetVisible(false);
}

void RPSportsLytTrainingMenu::ResetSelection() {
    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    int mode = mem->GetMode();
    int sport = mem->GetCurrentSport();
    int event = mem->GetCurrentEvent();
    newEvent = -1;
    for (int i = 0; i < 15; ++i)
        open[i] = true;
    switch (sport) {
    case 0:
        sport = 1;
        break;
    case 1:
        sport = 0;
        break;
    case 2:
        sport = 3;
        break;
    case 3:
        sport = 4;
        break;
    case 4:
        sport = 2;
        break;
    }
    if (mode == 2)
        selection = 0;
    else
        selection = event + sport * 3;
}

bool RPSportsLytTrainingMenu::UpdateUnlocks() {
    save = NULL;
    save = RPSysSaveDataMgr::GetInstance();
    RPSportsSystemData data = save->getSportsSystemData();
    int event = 0;
    for (int i = 0; i < 15; ++i)
        if (data.isGameOpen(i) && i % 3)
            event = i;
    if (data.isGameOpenDemo(event) != 1) {
        if (event % 3) {
            data.setGameOpenDemo(event, true);
            newEvent = event;
        }
    } else
        newEvent = -1;
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 3; ++j) {
            int k = j + i * 3;
            if (j == 0) {
                open[k] = true;
                data.setGameOpenDemo(k, true);
            } else if (data.isGameOpenDemo(k) == 1)
                open[k] = true;
            else
                open[k] = false;
        }
    }
    for (int i = 0; i < 15; i++)
        data.setGameOpen(i, false);
    save->setSportsSystemData(data);
    return save->saveAsync();
}
bool RPSportsLytTrainingMenu::UpdatePointer() {
    EGG::CoreStatus status =
        *RPSysCoreController::getActiveController()->getCoreStatus();
    pointer.x = sInvalidPointer[0];
    pointer.y = sInvalidPointer[0];
    if (status.dpd_valid_fg > 0) {
        pointer = RPSysCursorDrawMgr::GetInstance()->getActiveCursorPos();
        normalized = Normalize(pointer);
        return true;
    }
    return false;
}

EGG::Vector2f RPSportsLytTrainingMenu::Normalize(EGG::Vector2f point) {
    EGG::Vector2f result;
    result.x = point.x / static_cast<u16>(EGG::Screen::GetSizeXMax() / 2);
    result.y = point.y / static_cast<u16>(EGG::Screen::GetSizeYMax() / 2);
    return result;
}

int RPSportsLytTrainingMenu::HitTest(VEC2 point) {
    return fn_801CE28C(manager, point, layout);
}

int RPSportsLytTrainingMenu::Navigate(int choice) {
    if (usingKeys == 1) {
        int col = focus / 3, row = focus % 3;

        if (RPSysCoreController::getActiveController()->getCursorTrig() &
            0x10008)
            --row;
        if (RPSysCoreController::getActiveController()->getCursorTrig() &
            0x40001)
            --col;
        if (RPSysCoreController::getActiveController()->getCursorTrig() &
            0x80002)
            ++col;
        if (RPSysCoreController::getActiveController()->getCursorTrig() &
            0x20004)
            ++row;
        row = (row + 3) % 3;
        col = (col + 5) % 5;
        focus = row + col * 3;
        return focus;
    }

    if ((RPSysCoreController::getActiveController()->getCursorTrig() &
         0x10008) ||
        (RPSysCoreController::getActiveController()->getCursorTrig() &
         0x20004) ||
        (RPSysCoreController::getActiveController()->getCursorTrig() &
         0x40001) ||
        (RPSysCoreController::getActiveController()->getCursorTrig() &
         0x80002)) {
        usingKeys = true;
        focus = selection;
        return focus;
    }
    return choice;
}

void RPSportsLytTrainingMenu::Start() {
    UpdateCovers();
    if (newEvent != -1)
        input = 3;
    else
        input = 5;
    state = 2;
    timer = (intro->getEndFrame() - intro->getStartFrame()) / intro->getRate();
    intro->play();
    root->SetVisible(true);
    fn_801D715C(frame);
    fn_801D6E40(frame, 0, 1, commonMsg, sMessages[1][0], sMessages[1][1], 0);
}

void RPSportsLytTrainingMenu::Hide() {
    root->SetVisible(false);
    fn_801CE228(manager, layout);
    fn_801CE228(barManager, layout);
    cursor.SetVisible(false);
}

void RPSportsLytTrainingMenu::Resume() {
    input = 5;
    state = 2;
    root->SetVisible(true);
    pointing = false;
    usingKeys = true;
    current = -1;
    focus = selection;
    back = 2;
    playSound = false;
    fn_801D6E40(frame, 0, 1, commonMsg, sMessages[1][0], sMessages[1][1], 0);
}

int RPSportsLytTrainingMenu::IsCancelled() const {
    return state == 1;
}

int RPSportsLytTrainingMenu::IsConfirmed() const {
    return state == 3;
}

void RPSportsLytTrainingMenu::SetPosition(VEC2 pos) {
    root->SetTranslate(nw4r::math::VEC3(pos.x, pos.y, 0.0f));
}
inline void RPSportsLytTrainingMenu::PlayConfirm(const char* name) {
    if (usingKeys == 1) {
        EGG::Vector2f pos = cursor.GetPanePos();
        RPSndAudioMgr* audio = RPSndAudioMgr::GetInstance();
        audio->startPointCursorSe(
            name, pos, 0.5f,
            RPSportsLayoutUtility::GetPlayerMask(
                RPSysCoreController::getActiveController()->getPlayerNo()));
    } else {
        RPSndAudioMgr* audio = RPSndAudioMgr::GetInstance();
        audio->startPointCursorSe(
            name, normalized, 0.5f,
            RPSportsLayoutUtility::GetPlayerMask(
                RPSysCoreController::getActiveController()->getPlayerNo()));
    }
}
inline void RPSportsLytTrainingMenu::SetHint(int choice) {
    if (open[choice] == 1)
        fn_801D6160(frame, 1, sportsMsg, sHints[choice][0], sHints[choice][1],
                    0);
    else
        fn_801D6160(frame, 1, sportsMsg, sHints[15][0], sHints[15][1], 0);
}
struct TrainingAudio {
    u8 pad[0x924];
    nw4r::snd::SoundHandle stream;
};
static inline void StopStream() {
    TrainingAudio* audio =
        reinterpret_cast<TrainingAudio*>(RPSndAudioMgr::GetInstance());
    if (audio->stream.IsAttachedSound())
        audio->stream.Stop(30);
}

void RPSportsLytTrainingMenu::UpdateSelection() {
    if (state != 2)
        return;
    pointing = UpdatePointer();
    if (input == 6) {
        if (timer < 0) {
            state = 3;
            RPSndAudioMgr::GetInstance()->startSystemSe(
                "RP_COMMON_SE_WIN_OPEN_01");
            fn_801CE228(manager, layout);
            fn_801CE228(barManager, layout);
            cursor.SetVisible(false);
        } else
            --timer;
        return;
    }
    if (input == 2) {
        if (fn_801D71E0(frame))
            state = 1;
        return;
    }
    if (input == 3) {
        if (timer < 0) {
            save->isAsyncFinish();
            if (save && !save->isAsyncFinish())
                return;
            fn_801CE31C(coverManager, 0, 1, layout);
            timer = fn_801CB52C(cover);
            input = 4;
            UpdateEffect();
            RPSndAudioMgr::GetInstance()->startSystemSe(
                "RP_COMMON_SE_TR_TrainingPanelOpen");
        } else
            --timer;
        return;
    }
    if (input == 4) {
        if (timer < 0) {
            if (newEvent != -1) {
                fn_801CB504(cover, false);
                newEvent = -1;
                input = 5;
                timer = 60;
            }
        } else
            --timer;
        return;
    }
    if (input == 5) {
        if (timer < 0) {
            if (save && !save->isAsyncFinish())
                return;
            input = 1;
            pointing = false;
            usingKeys = true;
            current = -1;
            focus = selection;
            back = 2;
            playSound = false;
            fn_801D636C(frame);
            UpdatePointer();
            int choice = HitTest(pointer);
            if (choice == -1) {
                if (!fn_801D72EC(frame, &pointer)) {
                    ChangeFocus(focus);
                    choice = focus;
                    SetHint(choice);
                } else
                    fn_801D6160(frame, 0, sportsMsg, 1, 0, 0);
            } else if (choice != -1) {
                ChangeFocus(choice);
                SetHint(choice);
                cursor.SetVisible(false);
            }
            current = choice;
            if (choice != -1)
                selection = choice;
        } else
            --timer;
        return;
    }
    cursor.SetVisible(false);
    if (RPSysCoreController::getActiveController()->downTrigger(0x1400) &&
        fn_801D7374(frame)) {
        fn_801CE228(manager, layout);
        fn_801CE228(barManager, layout);
        cursor.SetVisible(false);
        input = 2;
        StopStream();
        fn_801D7210(
            frame,
            RPSportsLayoutUtility::GetPlayerMask(
                RPSysCoreController::getActiveController()->getPlayerNo()));
        fn_801D6358(frame);
        return;
    }
    if (RPSysCoreController::getActiveController()->downTrigger(0x800) &&
        current != -1) {
        if (open[current] == 1) {
            PlayConfirm("RP_COMMON_SE_KEY_A_02_CTSP");
            PlayConfirm("RP_COMMON_SE_KEY_A_02_TVSP");
            StartPress(current);
            fn_801D6358(frame);
        } else {
            PlayConfirm("RP_COMMON_SE_KEY_NG_Decide_CTSP");
            PlayConfirm("RP_COMMON_SE_KEY_NG_Decide_TVSP");
        }
        return;
    }
    int choice = HitTest(pointer);
    if (choice != -1) {
        fn_801D7220(frame, 0, -1);
        if (choice != current || usingKeys == 1) {
            RPSysCoreController::getActiveController()->rumble(
                RPSysCoreController::cRumblePattern_Cursor);
            PlayCursor(choice, normalized);
        }
        usingKeys = false;
        back = 2;
        ChangeFocus(choice);
    } else if (choice == -1) {
        if (fn_801D72EC(frame, &pointer)) {
            usingKeys = false;
            ChangeFocus(choice);
            if (RPSysCoreController::getActiveController()->downTrigger(
                    0x800) &&
                fn_801D7374(frame)) {
                input = 2;
                fn_801D7210(frame,
                            RPSportsLayoutUtility::GetPlayerMask(
                                RPSysCoreController::getActiveController()
                                    ->getPlayerNo()));
                StopStream();
            } else if (back == 2) {
                back = 0;
                RPSysCoreController::getActiveController()->rumble(
                    RPSysCoreController::cRumblePattern_Cursor);
                fn_801D7220(frame, 1, -1);
                PlayCursor(0, normalized);
            }
            fn_801D6160(frame, 0, sportsMsg, 1, 0, 0);
        } else {
            back = 2;
            fn_801D7220(frame, 0, -1);
            choice = Navigate(choice);
            if (usingKeys == 1)
                cursor.SetVisible(true);
            ChangeFocus(choice);
            if (choice != current && choice != -1) {
                EGG::Vector2f pos = cursor.GetPanePos();
                PlayCursor(choice, pos);
            } else if (choice == -1)
                fn_801D6160(frame, 0, sportsMsg, 1, 0, 0);
        }
    }
    current = choice;
    if (choice != -1)
        selection = choice;
}
inline bool RPSportsLytTrainingMenu::SameSport(int a, int b) const {
    if ((int)a / 3 != (int)b / 3)
        return false;
    if ((a < 0 && b >= 0) || (b < 0 && a >= 0))
        return false;
    return true;
}

void RPSportsLytTrainingMenu::ChangeFocus(int choice) {
    if (current == choice)
        return;
    if (current != -1) {
        if (open[current] == 1)
            fn_801CE31C(manager, current, 2, layout);
        else
            fn_801CE31C(manager, current, 6, layout);
    }
    if (choice != -1) {
        if (open[choice] == 1)
            fn_801CE31C(manager, choice, 1, layout);
        else
            fn_801CE31C(manager, choice, 5, layout);
        cursorPane = fn_801CE134(manager, choice);
        if (cursorPane)
            cursor.SetPane(cursorPane);
        if (open[choice] == 1)
            fn_801D6224(frame, 0, 1, sportsMsg, sHints[choice][0],
                        sHints[choice][1], 0);
        else
            fn_801D6224(frame, 0, 1, sportsMsg, sHints[15][0], sHints[15][1],
                        0);
    }
    if (!SameSport(current, choice)) {
        if (current != -1)
            fn_801CE31C(barManager, current / 3, 2, layout);
        if (choice != -1)
            fn_801CE31C(barManager, choice / 3, 1, layout);
    }
}

void RPSportsLytTrainingMenu::CreateButtons(RPSysLayout* lyt) {
    manager = new RPSportsLayoutButtonMgr();
    for (int i = 0; i < 15; ++i) {
        void* storage = ::operator new(sizeof(RPUtlLytButton));
        if (storage)
            storage = fn_801CBB00(storage);
        buttons[i] = static_cast<RPUtlLytButton*>(storage);
        fn_801CB57C(buttons[i], 2,
                    lyt->createAnmObj(NULL, accessor, sActions[1]));
        fn_801CB57C(buttons[i], 1,
                    lyt->createAnmObj(NULL, accessor, sActions[1]));
        fn_801CB57C(buttons[i], 3,
                    lyt->createAnmObj(NULL, accessor, sActions[2]));
        fn_801CB57C(buttons[i], 6,
                    lyt->createAnmObj(NULL, accessor, sActions[0]));
        fn_801CB57C(buttons[i], 5,
                    lyt->createAnmObj(NULL, accessor, sActions[0]));
        fn_801CB57C(buttons[i], 7,
                    lyt->createAnmObj(NULL, accessor, sActions[0]));
        if (open[i] == 1)
            buttons[i]->unk30 = 2;
        else
            buttons[i]->unk30 = 6;
    }
    barManager = new RPSportsLayoutButtonMgr();
    for (int i = 0; i < 5; ++i) {
        void* storage = ::operator new(sizeof(RPUtlLytButton));
        if (storage)
            storage = fn_801CBB00(storage);
        bars[i] = static_cast<RPUtlLytButton*>(storage);
        bars[i]->unkB4 = false;
        fn_801CB57C(bars[i], 2,
                    lyt->createAnmObj(NULL, accessor, sBarActions[1]));
        fn_801CB57C(bars[i], 1,
                    lyt->createAnmObj(NULL, accessor, sBarActions[1]));
    }
    coverManager = new RPSportsLayoutButtonMgr();
    void* storage = ::operator new(sizeof(RPUtlLytButton));
    if (storage)
        storage = fn_801CBB00(storage);
    cover = static_cast<RPUtlLytButton*>(storage);
    fn_801CB57C(cover, 1, lyt->createAnmObj(NULL, accessor, sCoverAction));
}

void RPSportsLytTrainingMenu::ResetButtons(RPSysLayout* lyt) {
    input = 0;
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 3; ++j) {
            int k = j + i * 3;
            fn_801CB574(buttons[k], lyt->findPane(sButtons[k][0]));
            fn_801CB56C(buttons[k], lyt->findPane(sButtons[k][1]));
            fn_801CE404(manager, k, buttons[k]);
            buttons[k]->unkB6[0] = 1;
        }
    for (int i = 0; i < 5; i++) {
        fn_801CB574(bars[i], lyt->findPane(sBars[i]));
        fn_801CE404(barManager, i, bars[i]);
    }
}

void RPSportsLytTrainingMenu::UpdateCovers() {
    RPSysLayout* lyt = layout;
    for (int i = 0; i < 5; ++i)
        for (int j = 1; j < 3; ++j) {
            int k = j + i * 3;
            Pane* p = lyt->findPane(sButtons[k][2]);
            if (open[k] == 1 && k != newEvent)
                p->SetVisible(false);
            else
                p->SetVisible(true);
        }
    if (newEvent != -1) {
        fn_801CB574(cover, lyt->findPane(sButtons[newEvent][2]));
        fn_801CE404(coverManager, 0, cover);
    }
}

void RPSportsLytTrainingMenu::Calculate() {
    pointing = UpdatePointer();
    if (titleTimer == 0) {
        fn_801D79F0(frame);
        fn_801D6AE4(frame, 0, sportsMsg, sMessages[0][0], sMessages[0][1], 0);
        --titleTimer;
    } else if (titleTimer > 0)
        --titleTimer;
    layout->calc();
    if (cursorPane)
        cursor.SetPane(cursorPane);
    cursor.Calculate();
    effect->update();
}

void RPSportsLytTrainingMenu::Draw() {
    layout->draw();
}

void RPSportsLytTrainingMenu::Exit() {}

void RPSportsLytTrainingMenu::PlayCursor(int choice, VEC2 point) {
    EGG::Vector2f local = point;
    (void)local;
    if (selection / 3 != choice / 3)
        RPSndAudioMgr::GetInstance()->startSystemSe(
            "RP_COMMON_SE_KEY_CURSOR_02");
    else
        RPSndAudioMgr::GetInstance()->startSystemSe(
            "RP_COMMON_SE_KEY_CURSOR_01");
    playSound = true;
}

// Keep the scene pane before the menu cues in the shared string pool.
static const char* const sScenePane = "N_scene_00";

inline void RPSportsLytTrainingMenu::SetLabels() {
    for (int i = 0; i < 5; i++) {
        labels[i] = layout->findTextBox(sNames[i]);
        labels[i]->setMessage(sportsMsg, sTitles[i][0], sTitles[i][1], 0);
    }
}

inline void RPSportsLytTrainingMenu::StartPress(int choice) {
    input = 6;
    if (open[choice] == 1)
        fn_801CE31C(manager, choice, 3, layout);
    else
        fn_801CE31C(manager, choice, 7, layout);
    timer = fn_801CE040(manager, choice);
}

inline void RPSportsLytTrainingMenu::UpdateEffect() {
    effect->create();
    effect->setDisableCalcDraw(false);
    VEC2 pos = RPSportsLayoutUtility::GetPaneCenter(fn_801CB564(cover));
    effect->setPos(nw4r::math::VEC3(pos.x, pos.y, -120.0f));
}
