#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerNumSelectMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytPlayAdvice.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility/RPUtlLytFrameCursor.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsLytPlayerNumSelect.h>

class RPSportsLytABPress {
public:
    struct Entry {
        u8 unk0[0x48];
        RPSportsPlayerNumSelectMgr::Player* player;
    };
    u8 unk0[0x30];
    Entry entries[4];
};

extern "C" {
bool fn_801D71E0(RPSportsLytMenuFrame*);
void fn_801D7210(RPSportsLytMenuFrame*, u32);
void fn_801D7220(RPSportsLytMenuFrame*, int, int);
bool fn_801D72EC(RPSportsLytMenuFrame*, const nw4r::math::VEC2*);
bool fn_801D7374(RPSportsLytMenuFrame*);
void fn_801D1AA8(RPSportsLytABPress*);
void fn_801D1AC0(RPSportsLytABPress*);
void fn_801D21A8(RPSportsLytABPress*);
void fn_801D2204(RPSportsLytABPress*, EGG::Archive*, RPSysMessage*, bool);
bool fn_801D1948(RPSportsLytABPress*);
bool fn_801D1950(RPSportsLytABPress*, int);
void fn_801D19DC(RPSportsLytABPress*, s32);
}

RPSportsPlayerNumSelectMgr* RPSportsPlayerNumSelectMgr::spInstance;

void RPSportsPlayerNumSelectMgr::StateMachine::RunExit() {
    if (exit[current]) {
        (owner->*exit[current])();
    }
}

void RPSportsPlayerNumSelectMgr::StateMachine::RunUpdate() {
    if (update[current]) {
        (owner->*update[current])();
    }
}

void RPSportsPlayerNumSelectMgr::StateMachine::RunEnter() {
    if (enter[current]) {
        (owner->*enter[current])();
    }
}

bool RPSportsLytPlayAdvice::StateMachine::IsCurrent(int state) const {
    return state == current && (state == next || !pending);
}

RPSportsPlayerNumSelectMgr::StateMachine::StateMachine(RPSportsPlayerNumSelectMgr* view, int size) {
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

void RPSportsPlayerNumSelectMgr::StateMachine::Bind(const Callback& begin, const Callback& calc, int index) {
    enter[index] = begin;
    update[index] = calc;
}

void RPSportsPlayerNumSelectMgr::StateMachine::Reset(int state) {
    previous = state;
    current = state;
    next = state;
    pending = true;
    exiting = false;
    frame = 0;
}

void RPSportsPlayerNumSelectMgr::StateMachine::Change(int state) {
    next = state;
    pending = true;
    exiting = true;
}

void RPSportsPlayerNumSelectMgr::StateMachine::Calc() {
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

RPSportsPlayerNumSelectMgr::Players::Players() {
    count = 0;
    for (int i = 0; i < 4; ++i) {
        players[i] = NULL;
        channels[i] = -1;
    }
    advice = -1;
    checkButtons = false;
}

RPSportsPlayerNumSelectMgr* RPSportsPlayerNumSelectMgr::Create(int mode) {
    return spInstance = new RPSportsPlayerNumSelectMgr(mode);
}

RPSportsPlayerNumSelectMgr::~RPSportsPlayerNumSelectMgr() {}

void RPSportsPlayerNumSelectMgr::Destroy() {
    delete spInstance;
    spInstance = NULL;
}

RPSportsPlayerNumSelectMgr::RPSportsPlayerNumSelectMgr(int mode) {
    mMode = mode;
    mpState = new StateMachine(this, StateCount);
    Callback empty = NULL;
    Callback callbacks[StateCount][2] = {
        {empty, empty},
        {&RPSportsPlayerNumSelectMgr::BeginEnter, &RPSportsPlayerNumSelectMgr::CalcEnter},
        {&RPSportsPlayerNumSelectMgr::BeginSelect, &RPSportsPlayerNumSelectMgr::CalcSelect},
        {&RPSportsPlayerNumSelectMgr::BeginConfirm, &RPSportsPlayerNumSelectMgr::CalcConfirm},
        {&RPSportsPlayerNumSelectMgr::BeginCancel, &RPSportsPlayerNumSelectMgr::CalcCancel},
        {&RPSportsPlayerNumSelectMgr::BeginAdvice, &RPSportsPlayerNumSelectMgr::CalcAdvice},
        {&RPSportsPlayerNumSelectMgr::BeginButtons, &RPSportsPlayerNumSelectMgr::CalcButtons},
        {&RPSportsPlayerNumSelectMgr::BeginLeave, &RPSportsPlayerNumSelectMgr::CalcLeave},
        {&RPSportsPlayerNumSelectMgr::BeginDone, empty},
    };
    for (int i = 0; i < StateCount; ++i) {
        mpState->Bind(callbacks[i][0], callbacks[i][1], i);
    }
    mpSelect = new RPSportsLytPlayerNumSelect();
    mpAdvice = new RPSportsLytPlayAdvice();
    mpFrame = NULL;
    mpCursor = new RPUtlLytFrameCursor();
    if (mMode == 0) {
        mpButtons = new RPSportsLytABPress;
    } else {
        mpButtons = NULL;
    }
}

void RPSportsPlayerNumSelectMgr::LoadResource() {
    EGG::Archive* local = RPSysResourceManager::GetInstance()->GetStaticLocalArchive();
    EGG::Archive* game = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);
    const void* message = RPSysResourceManager::GetMessageResource("common_message.bmg");
    mpMessage = new RPSysMessage(message, NULL);
    mpSelect->LoadResource(game);
    mpAdvice->LoadResource(game);
    mpCursor->LoadResource(local);
    if (mpButtons) {
        fn_801D2204(mpButtons, local, mpMessage, false);
    }
}

void RPSportsPlayerNumSelectMgr::Reset(RPSportsLytMenuFrame* frame) {
    mpState->Reset(Hidden);
    mResult = -1;
    mChoice = 1;
    mLastChoice = 1;
    mPointer = EGG::Vector2f::zero;
    mHover = -1;
    mPreviousHover = -1;
    mOverBack = false;
    mpFrame = frame;
    mpSelect->Reset();
    mpAdvice->Reset();
    mpCursor->Reset();
    mpCursor->SetCursorType(RPUtlLytFrameCursor::cCursor_Type_Rounded);
    mpCursor->SetVisible(false);
    if (mpButtons) {
        fn_801D21A8(mpButtons);
    }
}

void RPSportsPlayerNumSelectMgr::Calculate() {
    mPointer = RPSysCursorDrawMgr::GetInstance()->getActiveCursorPos();
    mPreviousHover = mHover;
    mHover = mpSelect->HitTest(mPointer);
    mpState->Calc();
    if (mpState->current == Hidden || (mpState->current == Done && mResult != 0)) {
        return;
    }
    if (mChoice != -1) {
        mLastChoice = mChoice;
    }
    mpSelect->Calculate();
    mpAdvice->Calculate();
    mpCursor->Calculate();
    if (mpButtons) {
        fn_801D1AC0(mpButtons);
    }
}

void RPSportsPlayerNumSelectMgr::BeginEnter() {
    mpSelect->Show();
    int choice = mChoice;
    mUsingButtons = true;
    mHover = choice;
}

void RPSportsPlayerNumSelectMgr::CalcEnter() {
    if (mpSelect->IsCurrent(2)) {
        mpState->Change(Select);
    }
}

void RPSportsPlayerNumSelectMgr::BeginSelect() {
    mPreviousHover = -1;
}

void RPSportsPlayerNumSelectMgr::CalcSelect() {
    int previous = mChoice;
    if (mHover != -1) {
        mChoice = mHover;
        mUsingButtons = false;
        if (!fn_801D72EC(mpFrame, &mPointer) && (mHover != mPreviousHover || mOverBack)) {
            RPSysCoreController::getActiveController()->rumble(RPSysCoreController::cRumblePattern_Cursor);
            mpSelect->PlayCursor(mChoice);
        }
    } else if (!mUsingButtons) {
        if (RPSysCoreController::getActiveController()->downTrigger(0xF000F)) {
            mUsingButtons = true;
            mChoice = mLastChoice;
            mpSelect->PlayCursor(mChoice);
        } else {
            mChoice = -1;
        }
    } else {
        u32 direction = RPSysCoreController::getActiveController()->getCursorTrig();
        if (direction & 0x40001) {
            mChoice = 0;
        } else if (direction & 0x80002) {
            mChoice = 1;
        }
        if (mChoice != previous) {
            mpSelect->PlayCursor(mChoice);
        }
    }

    if (fn_801D72EC(mpFrame, &mPointer)) {
        fn_801D7220(mpFrame, 1, RPSysCoreController::getActiveController()->getPlayerNo());
        mChoice = -1;
        mUsingButtons = false;
        mOverBack = true;
    } else {
        fn_801D7220(mpFrame, 0, -1);
        mOverBack = false;
    }
    if (mChoice != -1) {
        mpSelect->Focus(mChoice);
    } else {
        mpSelect->ClearFocus();
    }
    if (mChoice != -1 && RPSysCoreController::getActiveController()->downTrigger(WPAD_BUTTON_A)) {
        mpState->Change(Confirm);
    } else if (fn_801D7374(mpFrame) &&
               (RPSysCoreController::getActiveController()->downTrigger(WPAD_BUTTON_B | WPAD_BUTTON_MINUS) ||
                (fn_801D72EC(mpFrame, &mPointer) &&
                 RPSysCoreController::getActiveController()->downTrigger(WPAD_BUTTON_A)))) {
        mpState->Change(Cancel);
        mChoice = -1;
        mUsingButtons = false;
    }
    if (mUsingButtons) {
        mpCursor->SetVisible(true);
        mpCursor->SetPane(mpSelect->GetChoicePane(mChoice));
    } else {
        mpCursor->SetVisible(false);
    }
}

void RPSportsPlayerNumSelectMgr::BeginConfirm() {
    mpSelect->Press(mChoice, RPSysPlayerMgr::GetInstance()->getSpeakerFlag(-1));
    mUsingButtons = false;
    mpCursor->SetVisible(false);
    switch (mChoice) {
    case -1: break;
    case 1: mResult = 0; break;
    case 0: mResult = 1; break;
    }
}

void RPSportsPlayerNumSelectMgr::CalcConfirm() {
    if (mChoice != -1) {
        mpSelect->Focus(mChoice);
    } else {
        mpSelect->ClearFocus();
    }
    bool confirmed = false;
    if (mpSelect->GetSelection() != -1 && mpSelect->IsCurrent(2)) {
        confirmed = true;
    }
    if (confirmed) {
        if (mChoice == 1) {
            if (mPlayers.advice == -1) {
                mpState->Change(Done);
            } else {
                mpState->Change(Advice);
            }
        } else {
            mpState->Change(Leave);
        }
    }
}

void RPSportsPlayerNumSelectMgr::BeginCancel() {
    fn_801D7210(mpFrame, RPSysPlayerMgr::GetInstance()->getSpeakerFlag(-1));
    mpCursor->SetVisible(false);
    mResult = 2;
}

void RPSportsPlayerNumSelectMgr::CalcCancel() {
    mpSelect->ClearFocus();
    if (fn_801D71E0(mpFrame)) {
        mpState->Change(Leave);
    }
}

void RPSportsPlayerNumSelectMgr::BeginAdvice() {
    bool animate = false;
    if (mPlayers.checkButtons && mpButtons && fn_801D1950(mpButtons, -1)) {
        animate = true;
    }
    mpAdvice->Show(mPlayers.advice, animate);
    mpCursor->SetVisible(false);
}

void RPSportsPlayerNumSelectMgr::CalcAdvice() {
    if (mpAdvice->mpState->IsCurrent(RPSportsLytPlayAdvice::Wait) &&
        RPSysCoreController::getActiveController()->downTrigger(WPAD_BUTTON_A)) {
        mpAdvice->Confirm(RPSysPlayerMgr::GetInstance()->getSpeakerFlag(-1));
    }
    if (mpAdvice->mpState->IsCurrent(RPSportsLytPlayAdvice::Done)) {
        if (mPlayers.checkButtons && mpButtons && fn_801D1950(mpButtons, -1)) {
            mpState->Change(Buttons);
        } else {
            mpState->Change(Done);
        }
    }
}

void RPSportsPlayerNumSelectMgr::BeginButtons() {
    for (int i = 0; i < 4; ++i) {
        mpButtons->entries[i].player = mPlayers.players[i];
    }
    fn_801D19DC(mpButtons, -1);
}

void RPSportsPlayerNumSelectMgr::CalcButtons() {
    if (fn_801D1948(mpButtons)) {
        mpState->Change(Done);
    }
}

void RPSportsPlayerNumSelectMgr::BeginLeave() {
    mpSelect->Hide();
}

void RPSportsPlayerNumSelectMgr::CalcLeave() {
    if (mpSelect->IsCurrent(5)) {
        mpState->Change(Done);
    }
}

void RPSportsPlayerNumSelectMgr::BeginDone() {}

void RPSportsPlayerNumSelectMgr::DrawSelect() {
    if (mpState->current == Hidden || (mpState->current == Done && mResult != 0)) {
        return;
    }
    mpSelect->Draw();
}

void RPSportsPlayerNumSelectMgr::DrawCursor() {
    if (mpState->current == Hidden || (mpState->current == Done && mResult != 0)) {
        return;
    }
    mpCursor->Draw();
}

void RPSportsPlayerNumSelectMgr::DrawAdvice() {
    if (mpState->current == Hidden || (mpState->current == Done && mResult != 0)) {
        return;
    }
    mpAdvice->Draw();
    if (mpButtons) {
        fn_801D1AA8(mpButtons);
    }
}

void RPSportsPlayerNumSelectMgr::Start(const Players& players) {
    Reset(mpFrame);
    mPlayers = players;
    mResult = -1;
    mpState->Change(Enter);
}

nw4r::lyt::Pane* RPSportsPlayerNumSelectMgr::GetPlayerModelPane(int player) const {
    return mpSelect->GetPlayerModelPane(player);
}
