#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytPlayerNumSelect.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytPlayerTag.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerNumSelectMgr.h>

#include <egg/gfxe/eggScreen.h>

#include <stdio.h>

bool RPSportsLytPlayerNumSelect::StateMachine::IsCurrentOrNext(
    int state) const {
    return state == current || (state == next && pending);
}

bool RPSportsLytPlayerNumSelect::StateMachine::IsCurrent(int state) const {
    return state == current && (state == next || !pending);
}

void RPSportsLytPlayerNumSelect::StateMachine::RunEnter() {
    if (enter[current]) {
        (owner->*enter[current])();
    }
}

void RPSportsLytPlayerNumSelect::StateMachine::RunUpdate() {
    if (update[current]) {
        (owner->*update[current])();
    }
}

void RPSportsLytPlayerNumSelect::StateMachine::RunExit() {
    if (exit[current]) {
        (owner->*exit[current])();
    }
}

void RPSportsLytPlayerNumSelect::StateMachine::Calc() {
    if (pending) {
        if (exiting) {
            RunExit();
        }
        previous = current;
        current = next;
        pending = false;
        frame = 0;
        RunEnter();
    }
    RunUpdate();
    if (frame < 0x7fffffff) {
        ++frame;
    }
}

void RPSportsLytPlayerNumSelect::StateMachine::Change(int state) {
    next = state;
    pending = true;
    exiting = true;
}

void RPSportsLytPlayerNumSelect::StateMachine::Reset(int state) {
    previous = state;
    current = state;
    next = state;
    pending = true;
    exiting = false;
    frame = 0;
}

void RPSportsLytPlayerNumSelect::StateMachine::Bind(const Callback& begin,
                                                    const Callback& calc,
                                                    int index) {
    enter[index] = begin;
    update[index] = calc;
}

RPSportsLytPlayerNumSelect::StateMachine::StateMachine(
    RPSportsLytPlayerNumSelect* view, int size) {
    count = size;
    owner = view;
    enter = new Callback[count];
    update = new Callback[count];
    exit = new Callback[count];
    for (int i = 0; i < count; ++i) {
        enter[i] = NULL;
        update[i] = NULL;
        exit[i] = NULL;
    }
}

RPSportsLytPlayerNumSelect::RPSportsLytPlayerNumSelect() {
    state = new StateMachine(this, StateCount);
    Callback empty = NULL;
    Callback callbacks[StateCount][2] = {
        {empty, empty},
        {&RPSportsLytPlayerNumSelect::BeginEnter,
         &RPSportsLytPlayerNumSelect::CalcEnter},
        {&RPSportsLytPlayerNumSelect::BeginReady,
         &RPSportsLytPlayerNumSelect::CalcReady},
        {&RPSportsLytPlayerNumSelect::BeginConfirm,
         &RPSportsLytPlayerNumSelect::CalcConfirm},
        {&RPSportsLytPlayerNumSelect::BeginLeave,
         &RPSportsLytPlayerNumSelect::CalcLeave},
        {empty, empty}};
    for (int i = 0; i < StateCount; ++i)
        state->Bind(callbacks[i][0], callbacks[i][1], i);
    for (int j = 0; j < 2; ++j) {
        buttons[j] = new StateMachine(this, StateCount);
        Callback empty = NULL;
        Callback callbacks[StateCount][2] = {
            {&RPSportsLytPlayerNumSelect::BeginFocused,
             &RPSportsLytPlayerNumSelect::CalcFocused},
            {&RPSportsLytPlayerNumSelect::BeginFocusing,
             &RPSportsLytPlayerNumSelect::CalcFocusing},
            {&RPSportsLytPlayerNumSelect::BeginIdle,
             &RPSportsLytPlayerNumSelect::CalcIdle},
            {&RPSportsLytPlayerNumSelect::BeginUnfocusing,
             &RPSportsLytPlayerNumSelect::CalcUnfocusing},
            {&RPSportsLytPlayerNumSelect::BeginPressed,
             &RPSportsLytPlayerNumSelect::CalcPressed},
            {empty, empty}};
        for (int i = 0; i < StateCount; ++i)
            buttons[j]->Bind(callbacks[i][0], callbacks[i][1], i);
    }
    for (int i = 0; i < 4; ++i)
        tags[i] = new RPSportsLytPlayerTag(i);
}

void RPSportsLytPlayerNumSelect::LoadResource(EGG::Archive* archive) {
    mountArchive(archive, "playerSelect.arc", mpAccessor);
    layout = RPSysLayout::create(NULL, mpAccessor, "playerSelect_02.brlyt");
    const char* const frameNames[] = {"playerSelect_02_inFrame_00.brlan",
                                      "playerSelect_02_outFrame_00.brlan"};
    const char* const buttonNames[] = {"playerSelect_02_activeButton_00.brlan",
                                       "playerSelect_02_pushButton_00.brlan"};
    for (int i = 0; i < 2; ++i)
        frames[i] = layout->createAnmObj(NULL, mpAccessor, frameNames[i]);
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
            animations[i][j] =
                layout->createAnmObj(NULL, mpAccessor, buttonNames[i]);
    char name[32];
    for (int i = 0; i < 2; ++i) {
        snprintf(name, 32, "P_button_%02u", i);
        targets[i] = layout->findPane(name);
    }
    for (int i = 0; i < 2; ++i) {
        snprintf(name, 32, "B_button_%02u", i);
        panes[i] = layout->findPane(name);
    }
    RPSysMessage* msg = RPSportsPlayerNumSelectMgr::GetInstance()->GetMessage();
    layout->findTextBox("T_button_00")->setMessage(msg, 650, 0, 0);
    layout->findTextBox("T_button_01")->setMessage(msg, 651, 0, 0);
    for (int i = 0; i < 4; ++i)
        tags[i]->LoadResource(archive);
}

void RPSportsLytPlayerNumSelect::Reset() {
    state->Reset(Hidden);
    for (int i = 0; i < 2; ++i)
        buttons[i]->Reset(Idle);
    for (int i = 0; i < 2; ++i) {
        frames[i]->reset();
        frames[i]->stop();
        frames[i]->setFrame(0.0f);
    }
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j) {
            animations[i][j]->reset();
            animations[i][j]->stop();
            animations[i][j]->setFrame(0.0f);
        }
    layout->unbindAllAnmObj();
    for (int i = 0; i < 2; ++i)
        targets[i]->UnbindAllAnimation(true);
    selection = -1;
    for (int i = 0; i < 4; ++i)
        tags[i]->Reset();
}

void RPSportsLytPlayerNumSelect::Calculate() {
    state->Calc();
    for (int i = 0; i < 2; ++i) {
        index = i;
        buttons[i]->Calc();
    }
    if (state->current == Hidden)
        return;
    if (state->current == Done)
        return;
    layout->calc();
    for (int i = 0;
         i < RPSportsPlayerNumSelectMgr::GetInstance()->GetList().count; ++i) {
        const nw4r::math::MTX34& m = positions[i]->GetGlobalMtx();
        nw4r::math::VEC2 pos(m._03, m._13);
        tags[i]->SetPosition(pos.x, pos.y);
        tags[i]->Calculate();
    }
}

void RPSportsLytPlayerNumSelect::BeginEnter() {
    layout->unbindAllAnmObj();
    layout->bindAnmObj(frames[0]);
    frames[0]->play();
}
void RPSportsLytPlayerNumSelect::CalcEnter() {
    if (frames[0]->isFinished())
        state->Change(Ready);
}
void RPSportsLytPlayerNumSelect::BeginReady() {}
void RPSportsLytPlayerNumSelect::CalcReady() {}
void RPSportsLytPlayerNumSelect::BeginConfirm() {}
void RPSportsLytPlayerNumSelect::CalcConfirm() {
    if (buttons[selection]->current == Complete)
        state->Change(Ready);
}
void RPSportsLytPlayerNumSelect::BeginLeave() {
    layout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(frames[1], layout->findPane("N_scene_00"),
                                  false);
    frames[1]->play();
}
void RPSportsLytPlayerNumSelect::CalcLeave() {
    if (frames[1]->isFinished())
        state->Change(Done);
}
void RPSportsLytPlayerNumSelect::BeginFocused() {}
void RPSportsLytPlayerNumSelect::CalcFocused() {}
void RPSportsLytPlayerNumSelect::BeginFocusing() {
    targets[index]->UnbindAllAnimation(true);
    RPSysLayout::forceBindAnmObjToPane(animations[0][index], targets[index],
                                       true);
    animations[0][index]->play(animations[0][index]->getFrame());
    animations[0][index]->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
    animations[0][index]->setRate(1.0f);
}
void RPSportsLytPlayerNumSelect::CalcFocusing() {
    if (animations[0][index]->isFinished())
        buttons[index]->Change(Focused);
}
void RPSportsLytPlayerNumSelect::BeginIdle() {}
void RPSportsLytPlayerNumSelect::CalcIdle() {}
void RPSportsLytPlayerNumSelect::BeginUnfocusing() {
    targets[index]->UnbindAllAnimation(true);
    RPSysLayout::forceBindAnmObjToPane(animations[0][index], targets[index],
                                       true);
    animations[0][index]->play(animations[0][index]->getFrame());
    animations[0][index]->setPlayMode(RPSysFrameCtrl::cPlayMode_Rewind);
    animations[0][index]->setRate(-1.0f);
}
void RPSportsLytPlayerNumSelect::CalcUnfocusing() {
    if (animations[0][index]->isFinished())
        buttons[index]->Change(Idle);
}
void RPSportsLytPlayerNumSelect::BeginPressed() {
    targets[index]->UnbindAllAnimation(true);
    RPSysLayout::forceBindAnmObjToPane(animations[1][index], targets[index],
                                       true);
    animations[1][index]->play();
    if (selection == 0) {
        RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
            "RP_COMMON_SE_KEY_BACK_01_CTSP", speakerMask);
        RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
            "RP_COMMON_SE_KEY_BACK_01_TVSP", speakerMask);
    } else {
        RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
            "RP_COMMON_SE_KEY_A_02_CTSP", speakerMask);
        RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
            "RP_COMMON_SE_KEY_A_02_TVSP", speakerMask);
    }
}
void RPSportsLytPlayerNumSelect::CalcPressed() {
    if (animations[1][index]->isFinished())
        buttons[index]->Change(Complete);
}
void RPSportsLytPlayerNumSelect::Draw() {
    if (state->current == Hidden)
        return;
    if (state->current == Done)
        return;
    layout->draw();
    for (int i = 0;
         i < RPSportsPlayerNumSelectMgr::GetInstance()->GetList().count; ++i)
        tags[i]->Draw();
}
void RPSportsLytPlayerNumSelect::Show() {
    if (!state->IsCurrent(Hidden) && !state->IsCurrentOrNext(Done))
        return;
    const char* const names[4][4] = {
        {"N_1p_01"},
        {"N_2p_01", "N_2p_02"},
        {"N_3p_01", "N_3p_02", "N_3p_03"},
        {"N_4p_01", "N_4p_02", "N_4p_03", "N_4p_04"}};
    count = RPSportsPlayerNumSelectMgr::GetInstance()->GetList().count;
    for (int i = 0; i < 4; ++i) {
        if (names[count - 1][i])
            positions[i] = layout->findPane(names[count - 1][i]);
        else
            positions[i] = NULL;
    }
    state->Change(Enter);
    for (int i = 0; i < 4; ++i) {
        if (i < count)
            tags[i]->SetVisible(true);
        else
            tags[i]->SetVisible(false);
    }
    selection = -1;
    RPSysMessage* msg = RPSportsPlayerNumSelectMgr::GetInstance()->GetMessage();
    if (count == 1)
        layout->findTextBox("T_playerAll_00")->setMessage(msg, 620, 0, 0);
    else
        layout->findTextBox("T_playerAll_00")->setMessage(msg, 620, 1, 0);
}

int RPSportsLytPlayerNumSelect::HitTest(const EGG::Vector2f& point) {
    for (int i = 0; i < 2; ++i) {
        RPSysLytBounding* bound = RPSysLayout::castToBounding(panes[i]);
        if (layout->isInsideBounding(bound, point))
            return i;
    }
    return -1;
}
inline void RPSportsLytPlayerNumSelect::ClearButton(int i) {
    if (state->IsCurrent(Ready) && !buttons[i]->IsCurrentOrNext(Idle) &&
        !buttons[i]->IsCurrentOrNext(Unfocusing))
        buttons[i]->Change(Unfocusing);
}
inline void RPSportsLytPlayerNumSelect::ClearOthers(int choice) {
    for (int i = 0; i < 2; ++i) {
        if (i == choice)
            continue;
        ClearButton(i);
    }
}
bool RPSportsLytPlayerNumSelect::Focus(int choice) {
    ClearOthers(choice);
    if (!state->IsCurrent(Ready))
        return false;
    if (!buttons[choice]->IsCurrentOrNext(Focused) &&
        !buttons[choice]->IsCurrentOrNext(Focusing))
        buttons[choice]->Change(Focusing);
    return true;
}
void RPSportsLytPlayerNumSelect::ClearFocus() {
    for (int i = 0; i < 2; ++i)
        ClearButton(i);
}
bool RPSportsLytPlayerNumSelect::Press(int choice, u32 mask) {
    if (!state->IsCurrent(Ready))
        return false;
    ClearOthers(choice);
    if (state->IsCurrentOrNext(Confirm) || state->IsCurrentOrNext(Done))
        return true;
    selection = choice;
    speakerMask = mask;
    state->Change(Confirm);
    buttons[choice]->Change(Pressed);
    return true;
}
void RPSportsLytPlayerNumSelect::Hide() {
    if (state->IsCurrent(Leave) || state->IsCurrentOrNext(Done))
        return;
    state->Change(Leave);
}
nw4r::lyt::Pane* RPSportsLytPlayerNumSelect::GetPlayerModelPane(int player) {
    if (player < RPSportsPlayerNumSelectMgr::GetInstance()->GetList().count)
        return tags[player]->GetModelPane();
    return NULL;
}
void RPSportsLytPlayerNumSelect::PlayCursor(int choice) {
    const nw4r::math::MTX34& m = panes[choice]->GetGlobalMtx();
    nw4r::math::VEC2 pos(m._03, m._13);
    pos.x /= static_cast<u16>(EGG::Screen::GetSizeXMax() / 2);
    pos.y /= static_cast<u16>(EGG::Screen::GetSizeYMax() / 2);
    RPSndAudioMgr::GetInstance()->startPointCursorSe(
        "RP_COMMON_SE_KEY_CURSOR_01", pos, 0.5f, 0);
}
