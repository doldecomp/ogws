#include <Pack/RPSports/RPSportsCommon/RPSportsLytMenuFrame.h>

class MenuFrameState {
public:
    typedef void (RPSportsLytMenuFrame::*Callback)();
    void Exit() DECOMP_DONT_INLINE;
    void Execute() DECOMP_DONT_INLINE;
    void Enter() DECOMP_DONT_INLINE;
    bool IsStable(int state) const DECOMP_DONT_INLINE;
    bool IsActive(int state) const DECOMP_DONT_INLINE;
    void Update() DECOMP_DONT_INLINE;
    void Change(int state) DECOMP_DONT_INLINE;
    void Reset(int state) DECOMP_DONT_INLINE;
    void Register(Callback begin, Callback update, int state)
        DECOMP_DONT_INLINE;
    MenuFrameState(RPSportsLytMenuFrame* owner, int count);
    int current, previous, next, timer;
    bool pending, callExit;
    RPSportsLytMenuFrame* owner;
    Callback *enter, *execute, *exit;
    int count;
};

void MenuFrameState::Exit() {
    if (exit[current])
        (owner->*exit[current])();
}
void MenuFrameState::Execute() {
    if (execute[current])
        (owner->*execute[current])();
}
void MenuFrameState::Enter() {
    if (enter[current])
        (owner->*enter[current])();
}
bool MenuFrameState::IsStable(int state) const {
    return state == current && (state == next || !pending);
}
bool MenuFrameState::IsActive(int state) const {
    return state == current || (state == next && pending);
}
void MenuFrameState::Update() {
    if (pending) {
        if (callExit)
            Exit();
        previous = current;
        current = next;
        pending = false;
        timer = 0;
        Enter();
    }
    Execute();
    if (timer < 0x7fffffff)
        ++timer;
}
void MenuFrameState::Change(int state) {
    next = state;
    pending = true;
    callExit = true;
}
void MenuFrameState::Reset(int state) {
    previous = state;
    current = state;
    next = state;
    pending = true;
    callExit = false;
    timer = 0;
}
void MenuFrameState::Register(Callback begin, Callback update, int state) {
    enter[state] = begin;
    execute[state] = update;
}
MenuFrameState::MenuFrameState(RPSportsLytMenuFrame* parent, int n) {
    count = n;
    owner = parent;
    enter = new Callback[count];
    execute = new Callback[count];
    exit = new Callback[count];
    for (int i = 0; i < count; ++i) {
        enter[i] = NULL;
        execute[i] = NULL;
        exit[i] = NULL;
    }
}
static const char* sBack = "N_backButton_00";
static const char* sCaption = "T_caption_01";
static const char* sTitle = "N_caption_00";
static const char* sName = "N_name_00";
static const char* sTraining = "N_training_00";
static const char* sFitness = "N_ptGame_00";

#include <cwchar>
extern "C" f32 fn_801C32BC(int, f32);
static const char* sFrameNames[] = {"N_frameUp_00", "N_frameDown_00"};
static f32 sOffset = 80.0f;

void RPSportsLytMenuFrame::Draw() {
    if (frame->current != 0)
        layout->draw();
}

void RPSportsLytMenuFrame::PositionClosed() {
    for (int i = 0; i < 2; ++i) {
        nw4r::lyt::Pane* pane = layout->findPane(sFrameNames[i]);
        f32 y = sOffset;
        y = i == 0 ? y : -y;
        pane->SetTranslate(
            nw4r::math::VEC3(origins[i].x, origins[i].y + y, origins[i].z));
    }
}

void RPSportsLytMenuFrame::StartOpen() {
    animations[0]->play();
}

void RPSportsLytMenuFrame::UpdateOpen() {
    float t = animations[0]->getFrame() / animations[0]->getEndFrame();
    if (animations[0]->isFinished()) {
        frame->Change(2);
        t = 1.0f;
    }
    for (int i = 0; i < 2; ++i) {
        nw4r::lyt::Pane* pane = layout->findPane(sFrameNames[i]);
        f32 y = sOffset * (1.0f - fn_801C32BC(1, t));
        y = i == 0 ? y : -y;
        pane->SetTranslate(
            nw4r::math::VEC3(origins[i].x, origins[i].y + y, origins[i].z));
    }
}

void RPSportsLytMenuFrame::EnterIdle() {}

void RPSportsLytMenuFrame::UpdateIdle() {}

void RPSportsLytMenuFrame::StartClose() {
    animations[1]->play();
}

void RPSportsLytMenuFrame::UpdateClose() {
    float t = animations[1]->getFrame() / animations[1]->getEndFrame();
    if (animations[1]->isFinished()) {
        frame->Change(0);
        t = 1.0f;
    }
    for (int i = 0; i < 2; ++i) {
        nw4r::lyt::Pane* pane = layout->findPane(sFrameNames[i]);
        f32 y = sOffset * fn_801C32BC(1, t);
        y = i == 0 ? y : -y;
        pane->SetTranslate(
            nw4r::math::VEC3(origins[i].x, origins[i].y + y, origins[i].z));
    }
}

bool RPSportsLytMenuFrame::Open() {
    if (frame->IsStable(2) || frame->IsActive(1))
        return true;
    if (frame->IsStable(0)) {
        frame->Change(1);
        return true;
    }
    return false;
}

void RPSportsLytMenuFrame::StartBackIn() {
    nw4r::lyt::Pane* pane = layout->findPane(sBack);
    pane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(animations[2], pane, true);
    animations[2]->play();
    hovered = false;
}

void RPSportsLytMenuFrame::UpdateBackIn() {
    if (animations[2]->isFinished())
        back->Change(2);
}

void RPSportsLytMenuFrame::EnterBackIdle() {}

void RPSportsLytMenuFrame::UpdateBackIdle() {}

void RPSportsLytMenuFrame::UpdateBackOver() {
    if (animations[4]->isFinished())
        back->Change(2);
}

void RPSportsLytMenuFrame::StartBackOff() {
    nw4r::lyt::Pane* pane = layout->findPane(sBack);
    pane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(animations[4], pane, true);
    animations[4]->play(animations[4]->getFrame());
    animations[4]->setPlayMode(RPSysFrameCtrl::cPlayMode_Rewind);
    animations[4]->setRate(-1.0f);
    hovered = false;
}

void RPSportsLytMenuFrame::UpdateBackOff() {
    if (animations[4]->isFinished())
        back->Change(2);
}

void RPSportsLytMenuFrame::UpdateBackPress() {
    if (animations[5]->isFinished()) {
        back->Change(2);
        animations[4]->play(0);
        animations[4]->setPlayMode(RPSysFrameCtrl::cPlayMode_Rewind);
        animations[4]->setRate(-1.0f);
        hovered = false;
    }
}

void RPSportsLytMenuFrame::StartBackOut() {
    nw4r::lyt::Pane* pane = layout->findPane(sBack);
    pane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(animations[3], pane, true);
    animations[3]->play();
}

void RPSportsLytMenuFrame::UpdateBackOut() {
    if (animations[3]->isFinished())
        back->Change(0);
}

bool RPSportsLytMenuFrame::IsBackReady() {
    return back->current == 2 && !back->pending;
}

bool RPSportsLytMenuFrame::ContainsBack(const EGG::Vector2f& pos) {
    for (int i = 0; i < 2; ++i) {
        if (layout->isInsideBounding(RPSysLayout::castToBounding(bounds[i]),
                                     pos))
            return true;
    }
    return false;
}

bool RPSportsLytMenuFrame::HoverBack(u32 on, int id) {
    if (back->IsStable(2) || (on && back->IsStable(4)) ||
        (!on && back->IsStable(3))) {
        if (on != hovered) {
            if (on) {
                player = id;
                back->Change(3);
            } else
                back->Change(4);
        }
        return true;
    }
    return false;
}

void RPSportsLytMenuFrame::PressBack(u32 players) {
    mask = players;
    back->Change(5);
}

bool RPSportsLytMenuFrame::IsBackReleased() {
    return !back->IsActive(5);
}

bool RPSportsLytMenuFrame::ShowBack() {
    if (!back->IsActive(6) && !back->IsActive(0))
        return true;
    if (back->IsStable(0)) {
        back->Change(1);
        return true;
    }
    return false;
}

bool RPSportsLytMenuFrame::HideBack() {
    if (back->IsStable(0) || back->IsActive(6))
        return true;
    if (back->IsStable(2)) {
        back->Change(6);
        return true;
    }
    return false;
}

void RPSportsLytMenuFrame::EnterCaptionIdle() {}

void RPSportsLytMenuFrame::UpdateCaptionIdle() {
    if (changeCaption)
        caption->Change(1);
}

void RPSportsLytMenuFrame::StartCaptionChange() {
    nw4r::lyt::Pane* pane = layout->findPane(sCaption);
    pane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(animations[6], pane, true);
    animations[6]->play();
}

void RPSportsLytMenuFrame::UpdateCaptionChange() {
    if (animations[6]->getFrame() == animations[6]->getEndFrame() / 2) {
        captionBox->setMessage(captionMessage, captionGroup, captionIndex,
                               captionText);
        captionId = nextCaption;
        changeCaption = false;
    }
    if (animations[6]->isFinished())
        caption->Change(0);
}

void RPSportsLytMenuFrame::EnterTitleIdle() {}

void RPSportsLytMenuFrame::UpdateTitleIdle() {
    if (changeTitle)
        title->Change(1);
}

void RPSportsLytMenuFrame::StartTitleChange() {
    nw4r::lyt::Pane* pane = layout->findPane(sTitle);
    pane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(animations[7], pane, true);
    animations[7]->play();
}

void RPSportsLytMenuFrame::UpdateTitleChange() {
    if (animations[7]->getFrame() == animations[7]->getEndFrame() / 2) {
        titleBox->setMessage(titleMessage, titleGroup, titleIndex, titleText);
        titleId = nextTitle;
        changeTitle = false;
    }
    if (animations[7]->isFinished())
        title->Change(0);
}

void RPSportsLytMenuFrame::EnterNameHidden() {}

void RPSportsLytMenuFrame::UpdateNameHidden() {
    if (showName)
        name->Change(1);
    if (changeName) {
        currentPlayer = nextPlayer;
        ShowPlayer(currentPlayer);
        changeName = false;
    }
    if (pendingName) {
        nameBox->setMessage(nameMessage, nameGroup, nameIndex, nameText);
        pendingName = false;
    }
}

void RPSportsLytMenuFrame::UpdateNameIn() {
    if (animations[8]->isFinished())
        name->Change(2);
}

void RPSportsLytMenuFrame::EnterNameIdle() {}

void RPSportsLytMenuFrame::UpdateNameIdle() {
    if (hideName)
        name->Change(3);
}

void RPSportsLytMenuFrame::StartNameOut() {
    hideName = false;
    nw4r::lyt::Pane* pane = layout->findPane(sName);
    pane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(animations[9], pane, true);
    animations[9]->play();
}

void RPSportsLytMenuFrame::UpdateNameOut() {
    if (animations[9]->isFinished())
        name->Change(0);
}

void RPSportsLytMenuFrame::ShowPlayer(int id) {
    if (name->current == 0) {
        currentPlayer = id;
        showName = true;
        hideName = false;
    } else if (currentPlayer != id) {
        changeName = true;
        nextPlayer = id;
        hideName = true;
        showName = false;
    }
}

void RPSportsLytMenuFrame::HidePlayer() {
    hideName = true;
    showName = false;
}

void RPSportsLytMenuFrame::SetPlayerName(RPSysMessage* message, u32 group,
                                         u32 index, const wchar_t* value) {
    if (name->IsActive(3)) {
        swprintf(nameText, 32, value);
        nameMessage = message;
        pendingName = true;
        nameGroup = group;
        nameIndex = index;
    } else
        nameBox->setMessage(message, group, index, value);
}

nw4r::lyt::Pane* RPSportsLytMenuFrame::GetAvatarPane() {
    return avatarPane;
}

void RPSportsLytMenuFrame::EnterTrainingHidden() {}

void RPSportsLytMenuFrame::UpdateTrainingHidden() {
    if (training.show)
        training.state->Change(1);
    if (training.change) {
        training.box->setMessage(training.message, training.group,
                                 training.index, training.value);
        training.show = true;
        training.hide = false;
        training.current = training.next;
        training.change = false;
    }
}

void RPSportsLytMenuFrame::StartTrainingIn() {
    training.show = false;
    nw4r::lyt::Pane* pane = layout->findPane(sTraining);
    pane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(animations[10], pane, true);
    animations[10]->play();
}

void RPSportsLytMenuFrame::UpdateTrainingIn() {
    if (animations[10]->isFinished())
        training.state->Change(2);
}

void RPSportsLytMenuFrame::EnterTrainingIdle() {}

void RPSportsLytMenuFrame::UpdateTrainingIdle() {
    if (training.hide)
        training.state->Change(4);
    else if (training.change)
        training.state->Change(3);
}

void RPSportsLytMenuFrame::StartTrainingChange() {
    nw4r::lyt::Pane* pane = layout->findPane(sTraining);
    pane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(animations[12], pane, true);
    animations[12]->play();
}

void RPSportsLytMenuFrame::UpdateTrainingChange() {
    if (animations[12]->getFrame() == animations[12]->getEndFrame() / 2) {
        training.box->setMessage(training.message, training.group,
                                 training.index, training.value);
        training.current = training.next;
        training.change = false;
    }
    if (animations[12]->isFinished())
        training.state->Change(2);
}

void RPSportsLytMenuFrame::StartTrainingOut() {
    training.hide = false;
    nw4r::lyt::Pane* pane = layout->findPane(sTraining);
    pane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(animations[11], pane, true);
    animations[11]->play();
}

void RPSportsLytMenuFrame::UpdateTrainingOut() {
    if (animations[11]->isFinished())
        training.state->Change(0);
}

void RPSportsLytMenuFrame::ShowTraining() {
    training.show = true;
    training.hide = false;
}

void RPSportsLytMenuFrame::HideTraining() {
    training.hide = true;
    training.show = false;
}

void RPSportsLytMenuFrame::EnterFitnessHidden() {}

void RPSportsLytMenuFrame::UpdateFitnessHidden() {
    if (fitness.show)
        fitness.state->Change(1);
    if (fitness.change) {
        fitness.box->setMessage(fitness.message, fitness.group, fitness.index,
                                fitness.value);
        fitness.show = true;
        fitness.current = fitness.next;
        fitness.change = false;
    }
}

void RPSportsLytMenuFrame::StartFitnessIn() {
    fitness.show = false;
    nw4r::lyt::Pane* pane = layout->findPane(sFitness);
    pane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(animations[13], pane, true);
    animations[13]->play();
}

void RPSportsLytMenuFrame::UpdateFitnessIn() {
    if (animations[13]->isFinished())
        fitness.state->Change(2);
}

void RPSportsLytMenuFrame::EnterFitnessIdle() {}

void RPSportsLytMenuFrame::UpdateFitnessIdle() {
    if (fitness.hide)
        fitness.state->Change(4);
    else if (fitness.change)
        fitness.state->Change(3);
}

void RPSportsLytMenuFrame::StartFitnessChange() {
    nw4r::lyt::Pane* pane = layout->findPane(sFitness);
    pane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(animations[15], pane, true);
    animations[15]->play();
}

void RPSportsLytMenuFrame::UpdateFitnessChange() {
    if (animations[15]->getFrame() == animations[15]->getEndFrame() / 2) {
        fitness.box->setMessage(fitness.message, fitness.group, fitness.index,
                                fitness.value);
        fitness.current = fitness.next;
        fitness.change = false;
    }
    if (animations[15]->isFinished())
        fitness.state->Change(2);
}

void RPSportsLytMenuFrame::StartFitnessOut() {
    fitness.hide = false;
    nw4r::lyt::Pane* pane = layout->findPane(sFitness);
    pane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(animations[14], pane, true);
    animations[14]->play();
}

void RPSportsLytMenuFrame::UpdateFitnessOut() {
    if (animations[14]->isFinished())
        fitness.state->Change(0);
}
