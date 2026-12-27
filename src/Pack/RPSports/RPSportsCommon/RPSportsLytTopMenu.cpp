#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLayoutUtility.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytTopMenu.h>
#include <Pack/RPSystem/RPSysGameOption.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <egg/gfxe/eggScreen.h>
using nw4r::lyt::Pane;
class RPSportsLytMenuFrame {
public:
    explicit RPSportsLytMenuFrame(int);
    virtual void Load(EGG::Archive*);
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();
    u8 data[0x284];
};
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
EGG::Screen::TVMode fn_801EC6D4();
}
// Stream fields used by the layout while the shared audio interface is
// incomplete.
struct MenuAudio {
    u8 unk0[0x924];
    nw4r::snd::SoundHandle stream;
    u8 unk928[0x18];
    u32 tick, elapsed;
    u8 unk948[0x28];
    bool disabled;
};
struct MenuResources {
    const char* buttons[7][3];
    const char* actions[3][3];
    const char* animations[4];
};
static const u32 sMessages[][2] = {{29900, 0}, {29901, 0}, {29902, 0},
                                   {29903, 0}, {29904, 0}, {29910, 0},
                                   {29911, 0}, {409, 0}};
static const int sScenes[] = {6, 3, 4, 14, 7, 10, 11};
static MenuResources sResources = {
    {{"P_button_00", "B_button_00", "???????"},
     {"P_button_01", "B_button_01", "???????"},
     {"P_button_02", "B_button_02", "???????"},
     {"P_button_03", "B_button_03", "???????"},
     {"P_button_04", "B_button_04", "???????"},
     {"P_buttonS_00", "B_buttonS_00", "???????"},
     {"P_buttonS_01", "B_buttonS_01", "???????"}},
    {{"sportsTop_00_activeButton_00.brlan",
      "sportsTop_00_activeButton_00.brlan", "sportsTop_00_pushButton_00.brlan"},
     {"sportsTop_00_activeButtonS_00.brlan",
      "sportsTop_00_activeButtonS_00.brlan",
      "sportsTop_00_pushButtonS_00.brlan"},
     {"sportsTop_00_activeButtonP_00.brlan",
      "sportsTop_00_activeButtonP_00.brlan",
      "sportsTop_00_pushButtonP_00.brlan"}},
    {"sportsTop_00_tevFrame_00.brlan", "sportsTop_00_tpa_43_00.brlan",
     "sportsTop_00_tpa_169_00.brlan", "sportsTop_00_titleBg_00.brlan"}};
static const char* sPreviews[] = {"P_tevLine_00", "P_image43_00",
                                  "P_image169_00", "W_textBg_00"};
static const char* sLabels[] = {"T_bName_00", "T_bName_01", "T_bName_02",
                                "T_bName_03", "T_bName_04", "T_title_00",
                                "T_title_01", "??????"};

RPSportsLytTopMenu* RPSportsLytTopMenu::spInstance;

inline RPSportsLytTopMenu::CircleCursor::CircleCursor() {
    fn_801CB3B8(this);
}
void RPSportsLytTopMenu::Create() {
    spInstance = new RPSportsLytTopMenu();
}
void RPSportsLytTopMenu::Destroy() {
    delete spInstance;
    spInstance = NULL;
}
RPSportsLytTopMenu::~RPSportsLytTopMenu() {}
void RPSportsLytTopMenu::Configure() {
    accessor = RPSysLytResAccessor::create(NULL);
}

void RPSportsLytTopMenu::Load(EGG::Archive* local, EGG::Archive* common) {
    void* data =
        RPSysResourceManager::GetFileFromArchive(local, "sportsTop.arc");
    accessor->mountArchive(data);
    layout = RPSysLayout::create(NULL, accessor, "sportsTop_00.brlyt");
    intro =
        layout->createAnmObj(NULL, accessor, "sportsTop_00_inFrame_00.brlan");
    intro->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
    layout->bindAnmObjToPane(intro, "N_scene_00", true);
    timer = intro->getEndFrame() - intro->getStartFrame();
    CreateButtons(layout);
    cursor.LoadResource(common);
    const void* sports =
        RPSysResourceManager::GetMessageResource("sports_message.bmg");
    sportsMsg = new RPSysMessage(sports, NULL);
    const void* messages =
        RPSysResourceManager::GetMessageResource("common_message.bmg");
    commonMsg = new RPSysMessage(messages, NULL);
}

static inline void StartMenuStream(const char* name) {
    RPSndAudioMgr* audio = RPSndAudioMgr::GetInstance();
    MenuAudio* view = reinterpret_cast<MenuAudio*>(audio);

    u32 id = audio->changeNameToIdRP(name);
    if (view->stream.IsAttachedSound() && id == view->stream.GetId())
        return;
    if (view->disabled)
        return;
    view->stream.Stop(0);
    view->tick = OSGetTick();
    view->elapsed = 0;
    audio->startStream(name);
}
inline void RPSportsLytTopMenu::SetLabels() {
    int i;
    for (i = 0; i < 7; ++i) {
        labels[i] = layout->findTextBox(sLabels[i]);
        labels[i]->setMessage(sportsMsg, sMessages[i][0], sMessages[i][1], 0);
    }
}
void RPSportsLytTopMenu::Reset(RPSportsLytMenuFrame* menuFrame) {
    timer = intro->getEndFrame() - intro->getStartFrame();
    intro->play();
    state = 0;
    frame = menuFrame;
    initial = GetInitialChoice();
    focus = initial;
    current = 0;
    last = 0;
    ResetButtons(layout);
    cursorPane = NULL;
    pointing = true;
    usingKeys = false;
    cursor.Reset();
    frame->Reset();
    titleTimer = 20;
    fn_801CE228(manager, layout);
    SetLabels();
    playSound = false;
    pointer.x = 0.0f;
    pointer.y = 0.0f;
    normalized.x = 0.0f;
    normalized.y = 0.0f;
    alpha.SetFadeInFrames(40);
    alpha.SetMode(RPSportsAlphaCtrl::Mode_FadeIn);
    StartMenuStream("STRM_SportsPackSelect");
}

void RPSportsLytTopMenu::Calculate() {
    UpdateState();
    if (titleTimer == 0) {
        fn_801D79F0(frame);
        fn_801D6AE4(frame, 0, commonMsg, sMessages[7][0], sMessages[7][1], 0);
        --titleTimer;
    } else if (titleTimer > 0)
        --titleTimer;
    layout->calc();
    if (cursorPane)
        cursor.SetPane(cursorPane);
    cursor.Calculate();
    frame->Calculate();
}
void RPSportsLytTopMenu::Draw() {
    layout->draw();
    frame->Draw();
    cursor.Draw();
}
void RPSportsLytTopMenu::Exit() {}

inline void RPSportsLytTopMenu::ChangeFocus(int choice) {
    if (current != choice) {
        if (current != -1)
            fn_801CE31C(manager, current, 2, layout);
        if (choice != -1) {
            fn_801CE31C(manager, choice, 1, layout);
            cursorPane = fn_801CE134(manager, choice);
            if (cursorPane)
                cursor.SetPane(cursorPane);
        }
        UpdatePreview(choice);
    }
}
void RPSportsLytTopMenu::UpdateState() {
    pointing = UpdatePointer();
    switch (state) {
    case 0:
        if (timer < 0) {
            state = 1;
            pointing = false;
            usingKeys = true;
            current = -1;
            focus = initial;
            playSound = false;
            alpha.SetMode(RPSportsAlphaCtrl::Mode_FadeIn);
            UpdatePointer();
            int choice = HitTest(pointer);
            if (choice == -1)
                ChangeFocus(choice);
            if (choice != -1) {
                usingKeys = true;
                UpdateSelection();
                PlayCursor(choice, normalized);
                cursor.SetVisible(false);
            }
        } else
            --timer;
        break;
    case 1:
        UpdateSelection();
        break;
    case 2:
        break;
    }
}
inline void RPSportsLytTopMenu::PlayConfirm(const char* name) {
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
inline void RPSportsLytTopMenu::StartPress(int choice) {
    input = 4;
    fn_801CE31C(manager, choice, 3, layout);
    timer = fn_801CE040(manager, choice);
}
void RPSportsLytTopMenu::UpdateSelection() {
    if (input == 4) {
        if (--timer < 0)
            state = 2;
        return;
    }
    cursor.SetVisible(false);
    if ((RPSysCoreController::getActiveController()
             ->getCoreStatus()
             ->getTrigger() &
         WPAD_BUTTON_A) &&
        current != -1) {
        PlayConfirm("RP_COMMON_SE_KEY_A_02_CTSP");
        PlayConfirm("RP_COMMON_SE_KEY_A_02_TVSP");
        StartPress(current);
        if (current == 6) {
            MenuAudio* audio =
                reinterpret_cast<MenuAudio*>(RPSndAudioMgr::GetInstance());
            if (audio->stream.IsAttachedSound())
                audio->stream.Stop(30);
        } else if (current == 5) {
            MenuAudio* audio =
                reinterpret_cast<MenuAudio*>(RPSndAudioMgr::GetInstance());
            if (audio->stream.IsAttachedSound())
                audio->stream.Stop(30);
        }
        return;
    }
    int choice = HitTest(pointer);
    if (choice != -1) {
        if (choice != current || usingKeys == 1) {
            RPSysCoreController::getActiveController()->rumble(
                RPSysCoreController::cRumblePattern_Cursor);
            PlayCursor(choice, normalized);
        }
        usingKeys = false;
        ChangeFocus(choice);
    } else if (choice == -1) {
        choice = Navigate(choice);
        if (usingKeys == 1)
            cursor.SetVisible(true);
        ChangeFocus(choice);
        if (choice != current && choice != -1) {
            EGG::Vector2f pos = cursor.GetPanePos();
            PlayCursor(choice, pos);
        }
    }
    current = choice;
    if (choice != -1)
        last = choice;
    for (int i = 0; i < 4; ++i)
        preview[i]->SetAlpha(alpha.Update());
}

void RPSportsLytTopMenu::UpdatePreview(int choice) {
    int old = -1, next = -1, offset = 0;
    if (current != -1) {
        if (current < 5) {
            if (fn_801EC6D4() == 0)
                old = 1;
            else
                old = 2;
        } else if (current < 7)
            old = 3;
    }
    if (choice != -1) {
        if (choice < 5) {
            if (fn_801EC6D4() == 0)
                next = 1;
            else
                next = 2;
        } else if (choice < 7) {
            next = 3;
            if (fn_801EC6D4() == 0)
                offset = (choice - 5) * 10;
            else
                offset = (choice - 5) * 10 + 20;
        }
    }
    if (old != -1)
        preview[old]->SetVisible(false);
    if (choice != current)
        alpha.SetMode(RPSportsAlphaCtrl::Mode_FadeIn);
    if (next != -1) {
        RPSysLytAnmObj* animation = animations[next];
        preview[next]->SetVisible(true);
        if (next < 3) {
            animation->stop();
            animation->setFrame(choice * 10);
        } else {
            labels[choice]->setMessage(sportsMsg, sMessages[choice][0],
                                       sMessages[choice][1], 0);
            animation->stop();
            animation->setFrame(offset);
        }
    }
}

inline void RPSportsLytTopMenu::ConfigureButton(RPSysLayout* lyt, int i,
                                                int type) {
    const char** names = sResources.actions[type];
    fn_801CB57C(buttons[i], 2, lyt->createAnmObj(NULL, accessor, names[0]));
    fn_801CB57C(buttons[i], 1, lyt->createAnmObj(NULL, accessor, names[1]));
    fn_801CB57C(buttons[i], 3, lyt->createAnmObj(NULL, accessor, names[2]));
    fn_801CB524(buttons[i], 1, 2);
    fn_801CB51C(buttons[i], 2, 2);
}

void RPSportsLytTopMenu::CreateButtons(RPSysLayout* lyt) {
    manager = new RPSportsLayoutButtonMgr();
    for (int i = 0; i < 7; ++i) {
        void* storage = ::operator new(sizeof(RPUtlLytButton));
        if (storage)
            storage = fn_801CBB00(storage);
        buttons[i] = static_cast<RPUtlLytButton*>(storage);
        if (i < 5) {
            ConfigureButton(lyt, i, 0);
            buttons[i]->unkB6[0] = 1;
        } else if (i < 7) {
            if (i == 5) {
                ConfigureButton(lyt, i, 1);
                buttons[i]->unkB5 = false;
                buttons[i]->unkB6[0] = 1;
            } else {
                ConfigureButton(lyt, i, 2);
                buttons[i]->unkB5 = false;
            }
        }
    }
    for (int i = 0; i < 4; ++i)
        animations[i] =
            lyt->createAnmObj(NULL, accessor, sResources.animations[i]);
}

void RPSportsLytTopMenu::ResetButtons(RPSysLayout* lyt) {
    input = 0;
    for (int i = 0; i < 7; ++i) {
        fn_801CB574(buttons[i], lyt->findPane(sResources.buttons[i][0]));
        fn_801CB56C(buttons[i], lyt->findPane(sResources.buttons[i][1]));
        fn_801CE404(manager, i, buttons[i]);
    }
    for (int i = 0; i < 4; ++i) {
        preview[i] = lyt->findPane(sPreviews[i]);
        RPSysLayout::bindAnmObjToPane(animations[i], preview[i], true);
        preview[i]->SetVisible(false);
    }
    preview[0]->SetVisible(true);
    animations[0]->play();
    animations[0]->setPlayMode(RPSysFrameCtrl::cPlayMode_Loop);
    for (int i = 0; i < 3; ++i) {
        if (i == 0 && initial < 5)
            rows[i] = initial;
        else
            rows[i] = 0;
    }
    sizes[0] = 5;
    sizes[1] = 1;
    sizes[2] = 1;
}

int RPSportsLytTopMenu::HitTest(nw4r::math::VEC2 point) {
    return fn_801CE28C(manager, point, layout);
}

int RPSportsLytTopMenu::Navigate(int choice) {
    int col = 0, dy = 0;
    if (usingKeys == 1) {
        if (focus < 5) {
            col = 0;
            dy = 0;
        } else if (focus < 7) {
            col = focus - 4;
            dy = 0;
        }
        u32 keys = RPSysCoreController::getActiveController()->getCursorTrig();
        if (keys & 0x10008)
            --dy;
        if (keys & 0x40001)
            --col;
        if (keys & 0x80002)
            ++col;
        if (keys & 0x20004)
            ++dy;
        col = (col + 3) % 3;
        int row = (rows[col] + (dy + sizes[col])) % sizes[col];
        if (col == 0) {
            focus = row;
            rows[0] = row;
        } else if (col < 3) {
            focus = col + 4;
            rows[1] = 0;
            rows[2] = 0;
        }
        return focus;
    }
    u32 keys = RPSysCoreController::getActiveController()->getCursorTrig();
    if ((keys & 0x10008) || (keys & 0x20004) || (keys & 0x40001) ||
        (keys & 0x80002)) {
        usingKeys = true;
        choice = last;
        focus = choice;
        if (focus < 5)
            rows[0] = focus;
        else if (focus < 7) {
            rows[1] = 0;
            rows[2] = 0;
        }
        return choice;
    }
    return choice;
}

bool RPSportsLytTopMenu::UpdatePointer() {
    EGG::CoreStatus status =
        *RPSysCoreController::getActiveController()->getCoreStatus();
    pointer.x = -5000.0f;
    pointer.y = -5000.0f;
    if (status.dpd_valid_fg > 0) {
        pointer = RPSysCursorDrawMgr::GetInstance()->getActiveCursorPos();
        normalized = Normalize(pointer);
        return true;
    }
    return false;
}

EGG::Vector2f RPSportsLytTopMenu::Normalize(EGG::Vector2f point) {
    EGG::Vector2f result;
    result.x = point.x / static_cast<u16>(EGG::Screen::GetSizeXMax() / 2);
    result.y = point.y / static_cast<u16>(EGG::Screen::GetSizeYMax() / 2);
    return result;
}
bool RPSportsLytTopMenu::IsDone() const {
    return state == 2;
}
bool RPSportsLytTopMenu::ApplySelection() {
    // The original checks both limits simultaneously.
    if (current < 0 && current >= 7)
        current = 0;
    RPSysGameOption::GetInstance()->setNextSceneID(sScenes[current]);
    return true;
}
void RPSportsLytTopMenu::SetMode(int value) {
    mode = value;
}

void RPSportsLytTopMenu::PlayCursor(int choice, nw4r::math::VEC2 point) {
    // The retail layout copies the pointer position even though cursor audio is
    // non-positional.
    EGG::Vector2f local = point;
    (void)local;
    if (playSound == 1) {
        if (choice >= 5 || (choice < 5 && current >= 5) || last >= 5)
            RPSndAudioMgr::GetInstance()->startSystemSe(
                "RP_COMMON_SE_KEY_CURSOR_02");
        else
            RPSndAudioMgr::GetInstance()->startSystemSe(
                "RP_COMMON_SE_KEY_CURSOR_01");
    } else
        playSound = true;
}

int RPSportsLytTopMenu::GetInitialChoice() const {
    switch (RPSysGameOption::GetInstance()->getNextSceneID()) {
    case 6:
        return 0;
    case 3:
        return 1;
    case 4:
        return 2;
    case 5:
    case 14:
        return 3;
    case 7:
        return 4;
    case 10:
        return 5;
    case 11:
    case 12:
    case 13:
        return 6;
    default:
        return 0;
    }
}
