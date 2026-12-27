#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLayoutUtility.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytHandSelect.h>
#include <Pack/RPSystem/RPSysGameOption.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <egg/gfxe/eggScreen.h>
using nw4r::lyt::Pane;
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

void fn_801CA3DC(void*, Pane*);
void fn_801CB0B8(void*, bool);
void fn_801CBA0C(RPUtlLytButton*, RPSysLayout*);
bool fn_801D71E0(RPSportsLytMenuFrame*);
void fn_801D7210(RPSportsLytMenuFrame*, u32);
void fn_801D7220(RPSportsLytMenuFrame*, int, int);
bool fn_801D72EC(RPSportsLytMenuFrame*, const nw4r::math::VEC2*);
bool fn_801D7374(RPSportsLytMenuFrame*);
}
static const f32 sInvalidPointer[] = {-5000.0f};
static const u32 sHandMessages[][2] = {{320, 0}, {321, 0}, {330, 0}};
static const u32 sLabels[][2] = {{300, 0}, {301, 0}, {302, 0}, {303, 0},
                                 {304, 0}, {305, 0}, {310, 0}, {311, 0},
                                 {312, 0}, {313, 0}, {314, 0}, {315, 0}};
static const char* sButtons[13][3] = {
    "P_LR_00", "B_LR_00",       "T_LR_00",       "P_LR_01", "B_LR_01",
    "T_LR_01", "P_LR_02",       "B_LR_02",       "T_LR_02", "P_LR_03",
    "B_LR_03", "T_LR_03",       "P_LR_04",       "B_LR_04", "T_LR_04",
    "P_LR_05", "B_LR_05",       "T_LR_05",       "P_LR_06", "B_LR_06",
    "T_LR_06", "P_LR_07",       "B_LR_07",       "T_LR_07", "P_LR_08",
    "B_LR_08", "T_LR_08",       "P_LR_09",       "B_LR_09", "T_LR_09",
    "P_LR_10", "B_LR_10",       "T_LR_10",       "P_LR_11", "B_LR_11",
    "T_LR_11", "P_okButton_00", "B_okButton_00", "T_ok_00"};
static const char* sBars[] = {"P_LRbg_00", "P_LRbg_01", "P_LRbg_02",
                              "P_LRbg_03", "P_LRbg_04", "P_LRbg_05"};
static const char* sActions[] = {"playerSelect_01_activeLR_00.brlan",
                                 "playerSelect_01_activeLR_01.brlan",
                                 "playerSelect_01_pushLR_00.brlan",
                                 "playerSelect_01_pushLR_01.brlan",
                                 "playerSelect_01_activeButton_00.brlan",
                                 "playerSelect_01_pushButton_00.brlan",
                                 "playerSelect_01_offButton_00.brlan"};
static const char* sBarAction = "playerSelect_01_activeBar_00.brlan";
static const char* sSportAction = "playerSelect_01_onOffSports_00.brlan";
static const char* sNames[] = {"T_handSelect", "T_tennis_00", "T_baseball_00",
                               "T_bowling_00", "T_golf_00",   "T_boxing_00",
                               "T_title_00",   "T_title_01",  "T_title_02",
                               "T_title_03",   "T_title_04",  "T_title_05"};
static const char* sSports[] = {"N_tennis_00", "N_baseball_00", "N_bowling_00",
                                "N_golf_00", "N_boxing_00"};
static const char* sPanels[] = {
    "N_tennis_00", "N_baseThrow_00", "N_baseHit_00", "N_bowling_00",
    "N_golf_00",   "N_boxing_00",    "N_baseball_00"};
RPSportsLytHandSelect* RPSportsLytHandSelect::spInstance;

inline RPSportsLytHandSelect::CircleCursor::CircleCursor() {
    fn_801CB3B8(this);
}
void RPSportsLytHandSelect::Create() {
    spInstance = new RPSportsLytHandSelect();
}
void RPSportsLytHandSelect::Destroy() {
    delete spInstance;
    spInstance = NULL;
}
RPSportsLytHandSelect::~RPSportsLytHandSelect() {}
void RPSportsLytHandSelect::Configure() {
    accessor = RPSysLytResAccessor::create(NULL);
    controller = 0;
    player = 0;
    sport = 5;
}

void RPSportsLytHandSelect::Load(EGG::Archive* local, EGG::Archive* common) {
    accessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(local, "playerSelect.arc"));
    layout = RPSysLayout::create(NULL, accessor, "playerSelect_01.brlyt");
    intro = layout->createAnmObj(NULL, accessor,
                                 "playerSelect_01_inFrame_00.brlan");
    intro->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
    layout->bindAnmObjToPane(intro, "N_scene_00", true);
    timer = intro->getEndFrame() - intro->getStartFrame();
    CreateButtons(layout);
    cursor.LoadResource(common);
    Circle()->LoadResource(common);
    scene = layout->findPane("N_scene_00");
    const void* messages =
        RPSysResourceManager::GetMessageResource("common_message.bmg");
    msg = new RPSysMessage(messages, NULL);
}

void RPSportsLytHandSelect::Reset(RPSportsLytMenuFrame* menuFrame) {
    timer = intro->getEndFrame() - intro->getStartFrame();
    intro->play();
    state = 3;
    focus = 0;
    current = 0;
    last = 0;
    ResetButtons(layout);
    pointing = true;
    usingKeys = false;
    cursor.Reset();
    Circle()->Reset();
    cursorPane = NULL;
    if (menuFrame)
        frame = menuFrame;
    ResetFocus();
    scene->SetVisible(false);
    SetLabels();
    controller = 0;
    player = 0;
    playSound = false;
    unk608 = 2;
}

void RPSportsLytHandSelect::Calculate() {
    pointing = UpdatePointer();
    UpdateState();
    layout->calc();
    if (cursorPane) {
        cursor.SetPane(cursorPane);
        fn_801CA3DC(&circleCursor, cursorPane);
    }
    cursor.Calculate();
    Circle()->Calculate();
}

void RPSportsLytHandSelect::Draw() {
    layout->draw();
}

void RPSportsLytHandSelect::DrawCursors() {
    Circle()->Draw();
    cursor.Draw();
}

void RPSportsLytHandSelect::Exit() {}

void RPSportsLytHandSelect::UpdateState() {
    switch (state) {
    case 3:
        break;
    case 0:
        if (timer < 0) {
            state = 1;
            focus = 12;
            current = -1;
            last = 12;
            pointing = false;
            usingKeys = true;
            UpdatePointer();
            int choice = HitTest(pointer);
            if (choice == -1) {
                if (!fn_801D72EC(frame, &pointer)) {
                    usingKeys = true;
                    ChangeFocus(focus);
                }
            } else if (choice != -1) {
                ChangeFocus(choice);
                cursor.SetVisible(false);
                PlayCursor(choice, normalized);
                current = choice;
                if (choice != -1)
                    last = choice;
            }
            --timer;
        } else {
            scene->SetVisible(true);
            --timer;
        }
        break;
    case 1:
        UpdateSelection();
        break;
    case 2:
        return;
    }
}
inline void RPSportsLytHandSelect::PlayConfirm(const char* name) {
    if (usingKeys == 1) {
        EGG::Vector2f pos = cursor.GetPanePos();
        RPSndAudioMgr* audio = RPSndAudioMgr::GetInstance();
        audio->startPointCursorSe(
            name, pos, 0.5f, RPSportsLayoutUtility::GetPlayerMask(controller));
    } else {
        RPSndAudioMgr* audio = RPSndAudioMgr::GetInstance();
        audio->startPointCursorSe(
            name, normalized, 0.5f,
            RPSportsLayoutUtility::GetPlayerMask(controller));
    }
}
inline RPSysCoreController* RPSportsLytHandSelect::Controller() const {
    return static_cast<RPSysCoreController*>(
        EGG::CoreControllerMgr::instance()->getNthController(controller));
}

inline int RPSportsLytHandSelect::GetAction(int choice, int on, int off) const {
    if (choice >= 12)
        return on;
    if (hands[choice] == 1)
        return on;
    return off;
}
inline int RPSportsLytHandSelect::NextButton(int previous) {
    int choice;
    if (sport != 5 && sport != 1)
        choice = 12;
    else {
        choice = previous % 2;
        int row = previous / 2;
        row = FilterRow(row + 1);
        choice += row * 2;
        if (row == 6)
            choice = row * 2;
    }
    return choice;
}
inline void RPSportsLytHandSelect::StartPress(int choice) {
    fn_801CE31C(manager, choice, GetAction(choice, 3, 7), layout);
    timer = fn_801CE040(manager, choice);
}
void RPSportsLytHandSelect::UpdateSelection() {
    if (input == 6) {
        if (--timer < 0) {
            state = 3;
            scene->SetVisible(false);
            cursor.SetVisible(false);
        }
        return;
    }
    if (input == 5) {
        if (--timer < 0) {
            input = 0;
            int choice = NextButton(current);
            ChangeFocus(choice);
            focus = choice;
            current = choice;
            if (choice != -1)
                last = choice;
            if (HitTest(pointer) != -1)
                usingKeys = false;
        }
        return;
    }
    if (input == 4) {
        if (--timer < 0) {
            input = 0;
            int choice = HitTest(pointer);
            if (choice == current) {
                current = -1;
                ChangeFocus(choice);
            } else {
                usingKeys = true;
                ChangeFocus(choice);
            }
            current = choice;
        }
        return;
    }
    if (input == 2) {
        if (fn_801D71E0(frame))
            state = 2;
        return;
    }
    if (Controller()->downTrigger(0x1400) && fn_801D7374(frame)) {
        ChangeFocus(-1);
        cursor.SetVisible(false);
        fn_801CB0B8(&circleCursor, false);
        input = 2;
        fn_801D7210(frame, RPSportsLayoutUtility::GetPlayerMask(controller));
        return;
    }
    cursor.SetVisible(false);
    fn_801CB0B8(&circleCursor, false);
    if (Controller()->downTrigger(0x800) && current != -1) {
        if (current == 12) {
            PlayConfirm("RP_COMMON_SE_KEY_A_02_CTSP");
            PlayConfirm("RP_COMMON_SE_KEY_A_02_TVSP");
            input = 6;
        } else {
            PlayConfirm("RP_COMMON_SE_KEY_A_03_CTSP");
            PlayConfirm("RP_COMMON_SE_KEY_A_03_TVSP");
            if (!usingKeys)
                input = 4;
            else
                input = 5;
            int choice = current;
            int offset = 1;
            if (choice % 2 == 1)
                offset = -1;
            int other = choice + offset;
            hands[choice] = true;
            hands[other] = false;
            buttons[choice]->unk30 = 2;
            buttons[other]->unk30 = 6;
            fn_801CBA0C(buttons[other], layout);
            fn_801CE31C(manager, choice, 1, layout);
        }
        StartPress(current);
        return;
    }
    Controller();
    int choice = HitTest(pointer);
    if (choice != -1) {
        moved = true;
        if (choice != 12)
            fn_801CB0B8(&circleCursor, true);
        if (choice != current || usingKeys == 1) {
            Controller()->rumble(RPSysCoreController::cRumblePattern_Cursor);
            PlayCursor(choice, normalized);
        }
        usingKeys = false;
        ChangeFocus(choice);
        back = 2;
    } else if (choice == -1) {
        if (fn_801D72EC(frame, &pointer)) {
            moved = true;
            usingKeys = false;
            ChangeFocus(choice);
            if (Controller()->downTrigger(0x800) && fn_801D7374(frame)) {
                input = 2;
                fn_801D7210(frame,
                            RPSportsLayoutUtility::GetPlayerMask(controller));
            } else if (back == 2) {
                back = 0;
                Controller()->rumble(
                    RPSysCoreController::cRumblePattern_Cursor);
                fn_801D7220(frame, 1, -1);
                PlayCursor(0, normalized);
            }
        } else {
            back = 2;
            fn_801D7220(frame, 0, -1);
            choice = Navigate(choice);
            if (usingKeys == 1) {
                cursor.SetVisible(true);
                if (choice != 12)
                    fn_801CB0B8(&circleCursor, true);
            }
            ChangeFocus(choice);
            if (choice != current && choice != -1) {
                EGG::Vector2f pos = cursor.GetPanePos();
                PlayCursor(choice, pos);
            }
        }
    }
    current = choice;
    if (choice != -1)
        last = choice;
}

void RPSportsLytHandSelect::ChangeFocus(int choice) {
    if (current == choice)
        return;
    if (current != -1) {
        fn_801CE31C(manager, current, GetAction(current, 2, 6), layout);
    }
    if (choice != -1) {
        fn_801CE31C(manager, choice, GetAction(choice, 1, 5), layout);
        cursorPane = fn_801CE134(manager, choice);
        if (cursorPane) {
            cursor.SetPane(cursorPane);
            fn_801CA3DC(&circleCursor, cursorPane);
            if (choice == 12)
                cursor.SetCursorType(RPUtlLytFrameCursor::cCursor_Type_Rounded);
            else
                cursor.SetCursorType(
                    RPUtlLytFrameCursor::cCursor_Type_SharpSmall);
        }
        int row = choice / 2;
        RPSysLayout::becomeYoungestChild(panels[row]);
        if (row == 1 || row == 2)
            RPSysLayout::becomeYoungestChild(panels[6]);
    }
    if (current != -1 && current < 12 && (current + 2) / 2 != (choice + 2) / 2)
        fn_801CE31C(barManager, current / 2, 2, layout);
    if (choice != -1 && choice < 12 && (current + 2) / 2 != (choice + 2) / 2)
        fn_801CE31C(barManager, choice / 2, 1, layout);
}

void RPSportsLytHandSelect::ResetFocus() {
    for (int i = 0; i < 12; ++i) {
        if (hands[i] == 1)
            buttons[i]->unk30 = 2;
        else
            buttons[i]->unk30 = 6;
        fn_801CBA0C(buttons[i], layout);
    }
    buttons[12]->unk30 = 2;
    fn_801CBA0C(buttons[12], layout);
    for (int i = 0; i < 6; i++) {
        bars[i]->unk30 = 2;
        fn_801CBA0C(bars[i], layout);
    }
    cursor.SetVisible(false);
    fn_801CB0B8(&circleCursor, false);
}

void RPSportsLytHandSelect::ResetIntro() {
    timer = intro->getEndFrame() - intro->getStartFrame();
    intro->play();
    intro->setFrame(0.0f);
    state = 3;
    focus = 12;
    current = -1;
    last = 12;
    pointing = false;
    usingKeys = true;
    cursorPane = NULL;
    ResetFocus();
    scene->SetVisible(false);
    input = 0;
    back = 2;
    playSound = false;
    column = 0;
}

void RPSportsLytHandSelect::CreateButtons(RPSysLayout* lyt) {
    manager = new RPSportsLayoutButtonMgr();
    for (int i = 0; i < 13; ++i) {
        void* storage = ::operator new(sizeof(RPUtlLytButton));
        if (storage)
            storage = fn_801CBB00(storage);
        buttons[i] = static_cast<RPUtlLytButton*>(storage);
        if (i != 12) {
            fn_801CB57C(buttons[i], 5,
                        lyt->createAnmObj(NULL, accessor, sActions[0]));
            fn_801CB57C(buttons[i], 1,
                        lyt->createAnmObj(NULL, accessor, sActions[1]));
            fn_801CB57C(buttons[i], 7,
                        lyt->createAnmObj(NULL, accessor, sActions[2]));
            fn_801CB57C(buttons[i], 3,
                        lyt->createAnmObj(NULL, accessor, sActions[3]));
            fn_801CB57C(buttons[i], 6,
                        lyt->createAnmObj(NULL, accessor, sActions[0]));
            fn_801CB57C(buttons[i], 2,
                        lyt->createAnmObj(NULL, accessor, sActions[1]));
            fn_801CB57C(buttons[i], 0,
                        lyt->createAnmObj(NULL, accessor, sActions[6]));
            buttons[i]->unkB6[0] = 1;
        } else {
            fn_801CB57C(buttons[i], 2,
                        lyt->createAnmObj(NULL, accessor, sActions[4]));
            fn_801CB57C(buttons[i], 1,
                        lyt->createAnmObj(NULL, accessor, sActions[4]));
            fn_801CB57C(buttons[i], 3,
                        lyt->createAnmObj(NULL, accessor, sActions[5]));
            buttons[i]->unkB6[0] = 1;
        }
        buttons[i]->unkB4 = true;
    }
    barManager = new RPSportsLayoutButtonMgr();
    for (int i = 0; i < 6; i++) {
        void* storage = ::operator new(sizeof(RPUtlLytButton));
        if (storage)
            storage = fn_801CBB00(storage);
        bars[i] = static_cast<RPUtlLytButton*>(storage);
        fn_801CB57C(bars[i], 2, lyt->createAnmObj(NULL, accessor, sBarAction));
        fn_801CB57C(bars[i], 1, lyt->createAnmObj(NULL, accessor, sBarAction));
        bars[i]->unkB4 = false;
    }
    for (int i = 0; i < 5; i++)
        animations[i] = layout->createAnmObj(NULL, accessor, sSportAction);
}

void RPSportsLytHandSelect::ResetButtons(RPSysLayout* lyt) {
    input = 0;
    for (int i = 0; i < 13; ++i) {
        fn_801CB574(buttons[i], lyt->findPane(sButtons[i][0]));
        fn_801CB56C(buttons[i], lyt->findPane(sButtons[i][1]));
        fn_801CE404(manager, i, buttons[i]);
    }
    for (int i = 0; i < 6; ++i) {
        fn_801CB574(bars[i], lyt->findPane(sBars[i]));
        fn_801CE404(barManager, i, bars[i]);
    }
    for (int i = 0; i < 6; i++) {
        hands[2 * i + 1] = true;
        hands[2 * i] = false;
    }
    for (int i = 0; i < 7; ++i)
        panels[i] = lyt->findPane(sPanels[i]);
}
inline void RPSportsLytHandSelect::DisablePair(int row) {
    buttons[row * 2]->unk30 = 0;
    buttons[row * 2 + 1]->unk30 = 0;
    fn_801CBA0C(buttons[row * 2], layout);
    fn_801CBA0C(buttons[row * 2 + 1], layout);
}

void RPSportsLytHandSelect::FilterSports() {
    if (sport != 5) {
        for (int i = 0; i < 5; ++i)
            if (sport != i) {
                Pane* pane = layout->findPane(sSports[i]);
                RPSysLytAnmObj* anim = animations[i];
                layout->unbindAnmObj(anim);
                anim->setFrame(anim->getEndFrame());
                RPSysLayout::bindAnmObjToPane(anim, pane, true);
                if (i == 0)
                    DisablePair(i);
                else if (i == 1) {
                    DisablePair(i);
                    DisablePair(i + 1);
                } else
                    DisablePair(i + 1);
            }
        layout->findWindow("W_baseLine_02")->applyPlayerColor(player, false);
        layout->findWindow("W_baseLine_01")->applyPlayerColor(player, false);
    }
}

void RPSportsLytHandSelect::SetLabels() {
    for (int i = 0; i < 13; ++i) {
        if (i == 12) {
            labels[i] = layout->findTextBox(sButtons[i][2]);
            labels[i]->setMessage(msg, sHandMessages[2][0], sHandMessages[2][1],
                                  0);
        } else {
            labels[i] = layout->findTextBox(sButtons[i][2]);
            labels[i]->setMessage(msg, sHandMessages[i % 2][0],
                                  sHandMessages[i % 2][1], 0);
        }
    }
    for (int i = 0; i < 12; ++i) {
        labels[i] = layout->findTextBox(sNames[i]);
        labels[i]->setMessage(msg, sLabels[i][0], sLabels[i][1], 0);
    }
}

int RPSportsLytHandSelect::HitTest(nw4r::math::VEC2 point) {
    return FilterButton(fn_801CE28C(manager, point, layout));
}

int RPSportsLytHandSelect::FilterButton(int choice) const {
    if (choice == 12 || sport == 5)
        return choice;
    int lo, hi;
    if (sport == 0) {
        lo = sport * 2;
        hi = (sport + 1) * 2;
    } else if (sport == 1) {
        lo = sport * 2;
        hi = (sport + 2) * 2;
    } else {
        lo = (sport + 1) * 2;
        hi = (sport + 2) * 2;
    }
    if (lo <= choice && choice < hi)
        return choice;
    return -1;
}

int RPSportsLytHandSelect::Navigate(int choice) {
    if (usingKeys == 1) {
        int col = column, row = focus / 2;
        if (Controller()->getCursorTrig() & 0x10008)
            --row;
        if (Controller()->downTrigger(0x40001) && col == 1)
            --col;
        if (Controller()->downTrigger(0x80002) && col == 0)
            ++col;
        if (Controller()->getCursorTrig() & 0x20004)
            ++row;
        if (!moved && focus == 12 && row != focus / 2) {
            if (hands[0] == 1)
                column = col = 1;
            else
                column = col = 0;
            focus = col;
            moved = true;
            return col;
        }
        col = (col + 2) % 2;
        row = (row + 7) % 7;
        if (row != 6)
            column = col;
        row = NavigateRow(row, focus / 2);
        if (row == 6)
            col = 0;
        focus = col + row * 2;
        return focus;
    }
    if ((Controller()->getCursorTrig() & 0x10008) ||
        (Controller()->getCursorTrig() & 0x20004) ||
        (Controller()->getCursorTrig() & 0x40001) ||
        (Controller()->getCursorTrig() & 0x80002)) {
        usingKeys = true;
        int result = last;
        focus = result;
        if (result != 12)
            column = result % 2;
        return result;
    }
    return choice;
}

int RPSportsLytHandSelect::NavigateRow(int row, int previous) const {
    if (sport == 5 || row == previous)
        return row;
    if (sport == 1) {
        if (previous == 6)
            return row == 0 ? sport : sport + 1;
        return FilterRow(row);
    }
    if (previous == 6)
        return sport == 0 ? sport : sport + 1;
    return 6;
}

int RPSportsLytHandSelect::FilterRow(int row) const {
    if (sport == 5)
        return row;
    int lo, hi;
    if (sport == 0) {
        lo = sport;
        hi = sport + 1;
    } else if (sport == 1) {
        lo = sport;
        hi = sport + 2;
    } else {
        lo = sport + 1;
        hi = sport + 2;
    }
    if (lo <= row && row < hi)
        return row;
    return 6;
}

bool RPSportsLytHandSelect::UpdatePointer() {
    EGG::CoreStatus status = *Controller()->getCoreStatus();
    pointer.x = sInvalidPointer[0];
    pointer.y = sInvalidPointer[0];
    if (status.dpd_valid_fg > 0) {
        pointer = RPSysCursorDrawMgr::GetInstance()->getPlayerCursorPos(
            static_cast<RPSysCursorDrawMgr::EPlayer>(player));
        normalized = Normalize(pointer);
        return true;
    }
    return false;
}

bool RPSportsLytHandSelect::IsDone() const {
    return state == 3;
}

bool RPSportsLytHandSelect::IsCancelled() const {
    return state == 2;
}

void RPSportsLytHandSelect::Start() {
    ResetIntro();
    FilterSports();
    moved = false;
    state = 0;
}

void RPSportsLytHandSelect::SetLeftHand(int row, int left) {
    if (left == 1U) {
        hands[row * 2] = true;
        hands[row * 2 + 1] = false;
    } else {
        hands[row * 2] = false;
        hands[row * 2 + 1] = true;
    }
}

int RPSportsLytHandSelect::IsLeftHand(int row) const {
    return hands[row * 2];
}

void RPSportsLytHandSelect::PlayCursor(int choice, nw4r::math::VEC2 point) {
    EGG::Vector2f local = point;
    (void)local;
    if (playSound == 1) {
        if (last / 2 != choice / 2)
            RPSndAudioMgr::GetInstance()->startSystemSe(
                "RP_COMMON_SE_KEY_CURSOR_02");
        else
            RPSndAudioMgr::GetInstance()->startSystemSe(
                "RP_COMMON_SE_KEY_CURSOR_01");
    } else
        playSound = true;
}

EGG::Vector2f RPSportsLytHandSelect::Normalize(EGG::Vector2f point) {
    EGG::Vector2f result;
    result.x = point.x / static_cast<u16>(EGG::Screen::GetSizeXMax() / 2);
    result.y = point.y / static_cast<u16>(EGG::Screen::GetSizeYMax() / 2);
    return result;
}

void RPSportsLytHandSelect::SetPlayer(int remote, int playerNo) {
    controller = remote;
    player = playerNo;
}
