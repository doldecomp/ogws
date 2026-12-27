#include <Pack/RPSports/RPSportsCommon/RPSportsLytPlayAdvice.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>

struct AdviceResources {
    u8 padding[0x74];
    RPSysMessage* message;
};

extern "C" {
extern AdviceResources* lbl_804BF710;
bool fn_801EA678(const void* state, int index);
}

void RPSportsLytPlayAdvice::StateMachine::RunEnter() {
    if (enter[current]) {
        (owner->*enter[current])();
    }
}


void RPSportsLytPlayAdvice::StateMachine::RunUpdate() {
    if (update[current]) {
        (owner->*update[current])();
    }
}

void RPSportsLytPlayAdvice::StateMachine::RunExit() {
    if (exit[current]) {
        (owner->*exit[current])();
    }
}

void RPSportsLytPlayAdvice::StateMachine::Calc() {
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

void RPSportsLytPlayAdvice::StateMachine::Change(int state) {
    next = state;
    pending = true;
    exiting = true;
}

void RPSportsLytPlayAdvice::StateMachine::Reset(int state) {
    previous = state;
    current = state;
    next = state;
    pending = true;
    exiting = false;
    frame = 0;
}

void RPSportsLytPlayAdvice::StateMachine::Bind(const Callback& begin, const Callback& calc, int index) {
    enter[index] = begin;
    update[index] = calc;
}

RPSportsLytPlayAdvice::StateMachine::StateMachine(RPSportsLytPlayAdvice* view, int size) {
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

RPSportsLytPlayAdvice::RPSportsLytPlayAdvice() {
    mpState = new StateMachine(this, StateCount);
    Callback empty = NULL;
    Callback callbacks[StateCount][2] = {
        {empty, empty},
        {&RPSportsLytPlayAdvice::BeginIn, &RPSportsLytPlayAdvice::CalcIn},
        {&RPSportsLytPlayAdvice::BeginButtonIn, &RPSportsLytPlayAdvice::CalcButtonIn},
        {&RPSportsLytPlayAdvice::BeginWait, &RPSportsLytPlayAdvice::CalcWait},
        {&RPSportsLytPlayAdvice::BeginPress, &RPSportsLytPlayAdvice::CalcPress},
        {&RPSportsLytPlayAdvice::BeginOut, &RPSportsLytPlayAdvice::CalcOut},
        {empty, empty},
    };
    for (int i = 0; i < StateCount; ++i) {
        mpState->Bind(callbacks[i][0], callbacks[i][1], i);
    }
}

void RPSportsLytPlayAdvice::LoadResource(EGG::Archive* archive) {
    mountArchive(archive, "playAdvice.arc", mpAccessor);
    mpLayout = RPSysLayout::create(NULL, mpAccessor, "playAdvice_00.brlyt");
    const char* names[] = {
        "playAdvice_00_in_00.brlan", "playAdvice_00_inAButton_00.brlan",
        "playAdvice_00_blinkAButton_00.brlan", "playAdvice_00_out_00.brlan",
    };
    for (int i = 0; i < AnimationCount; ++i) {
        mpAnm[i] = mpLayout->createAnmObj(NULL, mpAccessor, names[i]);
    }
}

void RPSportsLytPlayAdvice::Reset() {
    mpState->Reset(Hidden);
    for (int i = 0; i < AnimationCount; ++i) {
        mpAnm[i]->reset();
        mpAnm[i]->stop();
        mpAnm[i]->setFrame(0.0f);
    }
    mpLayout->unbindAllAnmObj();
    mpAnm[Blink]->setPlayMode(RPSysFrameCtrl::cPlayMode_Loop);
}

void RPSportsLytPlayAdvice::Calculate() {
    mpState->Calc();
    if (mpState->current != Hidden) {
        mpLayout->calc();
    }
}

void RPSportsLytPlayAdvice::BeginIn() {
    mpLayout->unbindAllAnmObj();
    mpLayout->bindAnmObj(mpAnm[In]);
    mpAnm[In]->play();
}

void RPSportsLytPlayAdvice::CalcIn() {
    if (mpAnm[In]->isFinished() && RPSysSaveDataMgr::GetInstance()->isAsyncFinish()) {
        mpState->Change(ShowButton);
    }
}

void RPSportsLytPlayAdvice::BeginButtonIn() {
    mpLayout->unbindAllAnmObj();
    mpLayout->bindAnmObj(mpAnm[ButtonIn]);
    mpAnm[ButtonIn]->play();
}

void RPSportsLytPlayAdvice::CalcButtonIn() {
    if (mpAnm[ButtonIn]->isFinished()) {
        mpState->Change(Wait);
    }
}

void RPSportsLytPlayAdvice::BeginWait() {
    mpLayout->unbindAllAnmObj();
    mpLayout->bindAnmObj(mpAnm[Blink]);
    mpAnm[Blink]->play();
}

void RPSportsLytPlayAdvice::CalcWait() {}

void RPSportsLytPlayAdvice::BeginPress() {
    RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
        "RP_COMMON_SE_KEY_A_04_CTSP", mSpeakers);
    RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
        "RP_COMMON_SE_KEY_A_04_TVSP", mSpeakers);
    mpAnm[Blink]->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
}

void RPSportsLytPlayAdvice::CalcPress() {
    if (mpAnm[Blink]->isFinished()) {
        if (mAnimateOut) {
            mpState->Change(Leave);
        } else {
            mpState->Change(Done);
        }
    }
}

void RPSportsLytPlayAdvice::BeginOut() {
    mpLayout->unbindAllAnmObj();
    mpLayout->bindAnmObj(mpAnm[Out]);
    mpAnm[Out]->play();
}

void RPSportsLytPlayAdvice::CalcOut() {
    if (mpAnm[Out]->isFinished()) {
        mpState->Change(Done);
    }
}

void RPSportsLytPlayAdvice::Draw() {
    if (mpState->current != Hidden) {
        mpLayout->draw();
    }
}

void RPSportsLytPlayAdvice::Show(int advice, bool animateOut) {
    if (!fn_801EA678(mpState, Hidden)) {
        return;
    }

    RPSysMessage* message = lbl_804BF710->message;
    RPSysLytTextBox* text = mpLayout->findTextBox("T_advice_00");
    RPSysLytPicture* pause = mpLayout->findPicture("P_break_00");
    RPSysLytPicture* range = mpLayout->findPicture("P_range_00");
    if (advice == 0) {
        text->setMessage(message, 901, 0, 0);
        pause->SetVisible(true);
        range->SetVisible(false);
    } else {
        text->setMessage(message, 900, 0, 0);
        pause->SetVisible(false);
        range->SetVisible(true);
    }
    mAnimateOut = animateOut;
    mpState->Change(Enter);
}

bool RPSportsLytPlayAdvice::Confirm(u32 speakers) {
    if (!fn_801EA678(mpState, Wait)) {
        return false;
    }
    mSpeakers = speakers;
    mpState->Change(Press);
    return true;
}
