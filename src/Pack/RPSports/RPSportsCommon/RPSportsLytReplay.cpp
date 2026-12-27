#include <Pack/RPSports/RPSportsCommon/RPSportsLytReplay.h>
#include <Pack/RPSystem.h>

RPSportsLytReplay::RPSportsLytReplay() : mpLayout(NULL) {}

void RPSportsLytReplay::LoadResource(EGG::Archive* archive,
                                     RPSysMessage* message) {
    RPSysLytResAccessor* accessor = RPSysLytResAccessor::create(NULL);
    void* data = RPSysResourceManager::GetFileFromArchive(archive, "replay.arc");
    accessor->mountArchive(data);
    mpLayout = RPSysLayout::create(NULL, accessor, "replay_00.brlyt");
    mpBlink = mpLayout->createAnmObj(NULL, accessor, "replay_00_blink_00.brlan");
    mpLayout->findTextBox("T_replay_00")->setMessage(message, 0x65CC, 0, 0);
}

void RPSportsLytReplay::Reset() {
    mpLayout->reset();
    mpLayout->unbindAllAnmObj();
    mpLayout->bindAnmObj(mpBlink);
    mpBlink->play();
    mVisible = false;
}

void RPSportsLytReplay::Calc() {
    if (mVisible) {
        mpLayout->calc();
    }
}

void RPSportsLytReplay::Draw() {
    if (mVisible) {
        mpLayout->draw();
    }
}

void RPSportsLytReplay::Show() {
    mVisible = true;
}

void RPSportsLytReplay::Hide() {
    mVisible = false;
}
