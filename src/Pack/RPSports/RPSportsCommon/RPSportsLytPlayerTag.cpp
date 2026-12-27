#include <Pack/RPSports/RPSportsCommon/RPSportsLytPlayerTag.h>

struct TagPlayer {
    u8 padding[0x68];
    wchar_t name[11];
};

struct TagPlayers {
    int count;
    TagPlayer* players[4];
    int channels[4];
    const wchar_t* GetName(int i) { return players[i]->name; }
    int GetChannel(int i) { return channels[i]; }
};

struct TagResources {
    u8 padding[4];
    int mode;
    TagPlayers& GetList() { return list; }
    TagPlayers list;
    u8 reserved[0x74 - 8 - sizeof(TagPlayers)];
    RPSysMessage* message;
};

extern "C" TagResources* lbl_804BF710;

bool RPSportsLytPlayerTag::StateMachine::IsCurrent(int state) const {
    return state == current && (state == next || !pending);
}

void RPSportsLytPlayerTag::StateMachine::RunEnter() {
    if (enter[current]) {
        (owner->*enter[current])();
    }
}

void RPSportsLytPlayerTag::StateMachine::RunUpdate() {
    if (update[current]) {
        (owner->*update[current])();
    }
}

void RPSportsLytPlayerTag::StateMachine::RunExit() {
    if (exit[current]) {
        (owner->*exit[current])();
    }
}

void RPSportsLytPlayerTag::StateMachine::Calc() {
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

void RPSportsLytPlayerTag::StateMachine::Change(int state) {
    next = state;
    pending = true;
    exiting = true;
}

void RPSportsLytPlayerTag::StateMachine::Reset(int state) {
    previous = state;
    current = state;
    next = state;
    pending = true;
    exiting = false;
    frame = 0;
}

void RPSportsLytPlayerTag::StateMachine::Bind(const Callback& begin, const Callback& calc, int index) {
    enter[index] = begin;
    update[index] = calc;
}

RPSportsLytPlayerTag::StateMachine::StateMachine(RPSportsLytPlayerTag* view, int size) {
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

RPSportsLytPlayerTag::RPSportsLytPlayerTag(int player) {
    mpState = new StateMachine(this, StateCount);
    Callback empty = NULL;
    Callback callbacks[StateCount][2] = {
        {empty, empty},
        {&RPSportsLytPlayerTag::BeginVisible, &RPSportsLytPlayerTag::CalcVisible},
    };
    for (int i = 0; i < StateCount; ++i) {
        mpState->Bind(callbacks[i][0], callbacks[i][1], i);
    }
    mPlayer = player;
}

void RPSportsLytPlayerTag::LoadResource(EGG::Archive* archive) {
    mountArchive(archive, "playerSelect.arc", mpAccessor);
    mpLayout = RPSysLayout::create(NULL, mpAccessor, "playerSelect_03.brlyt");
    for (int i = 0; i < 4; ++i) {
        mpAnm[i] = mpLayout->createAnmObj(
            NULL, mpAccessor, "playerSelect_03_onOffLamp_00.brlan");
    }
    mpName = mpLayout->findPane("N_name_00");
    mpModel = mpLayout->findPane("N_3d_00");
    mpLayout->findPicture("P_bg_01")->applyPlayerColor(mPlayer);
    mpLayout->findPicture("P_bgLine_00")->applyPlayerColor(mPlayer);
    int player = mPlayer;
    RPSysMessage* message = lbl_804BF710->message;
    if (player < 2) {
        mpLayout->findTextBox("T_P_00")->setMessage(message, 630 + player, 0, 0);
    }
}

void RPSportsLytPlayerTag::Reset() {
    mpState->Reset(Hidden);
    for (int i = 0; i < 4; ++i) {
        mpAnm[i]->reset();
        mpAnm[i]->stop();
        mpAnm[i]->setFrame(0.0f);
    }
    mpLayout->unbindAllAnmObj();
    mPosition = EGG::Vector2f::zero;
}

void RPSportsLytPlayerTag::Calculate() {
    mpState->Calc();
    if (mpState->current != Hidden) {
        mpName->SetTranslate(mPosition);
        mpLayout->calc();
    }
}

void RPSportsLytPlayerTag::BeginVisible() {}

void RPSportsLytPlayerTag::CalcVisible() {}

void RPSportsLytPlayerTag::Draw() {
    if (mpState->current != Hidden) {
        mpLayout->draw();
    }
}

void RPSportsLytPlayerTag::SetVisible(bool visible) {
    if (!visible) {
        mpState->Change(Hidden);
        return;
    }
    if (!mpState->IsCurrent(Hidden)) {
        return;
    }

    const char* lamps[] = {"P_lamp_00", "P_lamp_01", "P_lamp_02", "P_lamp_03"};
    TagPlayers& list = lbl_804BF710->GetList();
    for (int i = 0; i < 4; ++i) {
        nw4r::lyt::Pane* pane = mpLayout->findPane(lamps[i]);
        pane->UnbindAllAnimation(true);
        RPSysLayout::forceBindAnmObjToPane(mpAnm[i], pane);
        mpAnm[i]->play();
        if (i == EGG::CoreControllerMgr::instance()
                     ->getNthController(list.GetChannel(mPlayer))->getChannelID()) {
            mpAnm[i]->setRate(1.0f);
        } else {
            mpAnm[i]->setRate(0.0f);
        }
    }

    mpLayout->findTextBox("T_name_00")->setMessage(
        lbl_804BF710->message, 640, 0, list.GetName(mPlayer));
    if (lbl_804BF710->mode == 0) {
        mpLayout->findPane("P_bg_00")->SetVisible(true);
        mpLayout->findPane("N_lamp_00")->SetVisible(true);
        mpLayout->findPane("T_P_00")->SetVisible(false);
    } else {
        mpLayout->findPane("P_bg_00")->SetVisible(false);
        mpLayout->findPane("N_lamp_00")->SetVisible(false);
        mpLayout->findPane("T_P_00")->SetVisible(true);
    }
    mpState->Change(Visible);
}
