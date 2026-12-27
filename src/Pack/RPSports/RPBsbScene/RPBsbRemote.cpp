#include <Pack/RPSports/RPBsbScene/RPBsbAccAnalyzer.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRemote.h>

RPBsbRemote::RPBsbRemote() : mChannel(0), mpAnalyzer(NULL), mReadLength(0) {
    mpAnalyzer = new RPBsbAccAnalyzer();
}

RPBsbRemote::~RPBsbRemote() {}

void RPBsbRemote::Reset() {
    mpAnalyzer->Reset();
    mReadLength = 0;
}

void RPBsbRemote::Update() {
    EGG::CoreController* controller =
        EGG::CoreControllerMgr::instance()->getNthController(mChannel);
    mReadLength = controller->getReadLength();
    if (mpAnalyzer != NULL) {
        mpAnalyzer->Update(controller, mReadLength);
    }
}

u32 RPBsbRemote::GetHold() const {
    EGG::CoreControllerMgr* mgr = EGG::CoreControllerMgr::instance();
    return mgr->getNthController(mChannel)->getCoreStatus()->getHold();
}

u32 RPBsbRemote::GetTrigger() const {
    EGG::CoreControllerMgr* mgr = EGG::CoreControllerMgr::instance();
    return mgr->getNthController(mChannel)->getCoreStatus()->getTrigger();
}

EGG::Vector3f RPBsbRemote::GetAccel(int index) const {
    if (index == 0) {
        const EGG::CoreStatus* status = EGG::CoreControllerMgr::instance()
            ->getNthController(mChannel)->getCoreStatus();
        return EGG::Vector3f(status->acc.x, status->acc.y, status->acc.z);
    }
    const EGG::CoreStatus* status = EGG::CoreControllerMgr::instance()
        ->getNthController(mChannel)->getCoreStatus(index);
    return EGG::Vector3f(status->acc.x, status->acc.y, status->acc.z);
}

void RPBsbRemote::Rumble(int frames) {
    EGG::CoreControllerMgr::instance()
        ->getNthController(mChannel)->startPowerFrameRumble(1.0f, frames, false);
}
