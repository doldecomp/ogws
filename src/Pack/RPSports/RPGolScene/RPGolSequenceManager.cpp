#include <Pack/RPSports/RPGolScene/RPGolSequenceManager.h>
#include <Pack/RPSports/RPGolScene/RPGolMain.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolBall.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolLayoutManager.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayer.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPKernel/RPSysMessageWinMgr.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <egg/core.h>

extern "C" {
bool fn_802B9624(RPGolSequenceTarget*);
void fn_802B9648(RPGolSequenceTarget*, int, int, int);
bool fn_8029D3AC();
EGG::CoreController* fn_802A0CA8(ClubSettings*);
void fn_8029E62C(ClubSettings*, int);
}

RPGolSequenceManager* lbl_804BF920;


RPGolSequenceDebug::~RPGolSequenceDebug() {}
RPGolSequenceStroke::~RPGolSequenceStroke() {}
RPGolSequenceOnepat::~RPGolSequenceOnepat() {}
RPGolSequenceNearpin::~RPGolSequenceNearpin() {}
RPGolSequenceTarget::~RPGolSequenceTarget() {}

void RPGolSequenceManager::CreateInstance() {
    lbl_804BF920 = new RPGolSequenceManager();
}

void RPGolSequenceManager::DestroyInstance() {
    delete lbl_804BF920;
    lbl_804BF920 = NULL;
}

RPGolSequenceManager::RPGolSequenceManager() {
    mpDebug = new RPGolSequenceDebug();
    mpStroke = new RPGolSequenceStroke();
    mpOnepat = new RPGolSequenceOnepat();
    mpNearpin = new RPGolSequenceNearpin();
    mpTarget = new RPGolSequenceTarget();
}

RPGolSequenceManager::~RPGolSequenceManager() {}

static inline bool IsOnepat(int mode) {
    bool result = false;
    if (mode == 3 || mode == 6) result = true;
    return result;
}

static inline bool IsNearpin(RPGolConfig* config, int mode) {
    bool result = false;
    if (mode == 4 || config->mode == 7) result = true;
    return result;
}

static inline bool IsTarget(RPGolConfig* config, int mode) {
    bool result = false;
    if (mode == 5 || config->mode == 8) result = true;
    return result;
}

void RPGolSequenceManager::Reset() {
    int mode = lbl_804BF8C4->mode;
    RPGolConfig* config = lbl_804BF8C4;
    if (u32(config->mode - 9) <= 3) {
        mpCurrent = &mpStroke->mPhase0;
    } else if (IsOnepat(mode)) {
        mpCurrent = &mpOnepat->mPhase0;
    } else if (IsNearpin(config, mode)) {
        mpCurrent = &mpNearpin->mPhase0;
    } else if (IsTarget(config, mode)) {
        mpCurrent = &mpTarget->mPhase0;
    } else {
        mpCurrent = &mpDebug->mPhase0;
    }
    mpCurrent->ResetPhase();
    mpNext = NULL;
    mFrame = 0;
    ResetHint(false);
    lbl_804BF948->GetArg()->SetHintVisible(false);
}

void RPGolSequenceManager::LoadResource() {}

void RPGolSequenceManager::SetNextPhase(RPGolPhaseBase* phase) {
    lbl_804BF920->mpNext = phase;
}

void RPGolSequenceManager::Update() {
    if (mpNext != NULL) {
        mpCurrent = mpNext;
        mpNext = NULL;
        mpCurrent->ResetPhase();
    }
    mpCurrent->Update();
    ++mFrame;
}

void RPGolSequenceManager::RecordTarget(int ball, int score, int value) {
    RPGolSequenceTarget* target = lbl_804BF920->mpTarget;
    if (!fn_802B9624(target)) {
        fn_802B9648(target, score, ball, value);
    }
}

void RPGolSequenceManager::ResetHint(bool show) {
    RPGolSequenceManager* manager = lbl_804BF920;
    manager->mIdleFrames = 0;
    manager->mResetBalloons = show;
    bool firstPlay = false;
    if (fn_8029D3AC() &&
        RPSportsPlayerMgr::GetInstance()->GetPlayer(lbl_804BF8D0->CurrentIndex())
            ->GetTrainingPlayCount() == 0) {
        firstPlay = true;
    }
    if (show && (lbl_804BF8D0->settings->mUnk38 || firstPlay)) {
        manager->mHint = Opening;
    } else {
        manager->mHint = Inactive;
        lbl_804BF948->GetArg()->SetHintVisible(false);
    }
}

static inline bool IsGreen(u16 surface) {
    bool green = false;
    int offset = surface + static_cast<u16>(-6);
    if (static_cast<u16>(offset) <= 5 && ((1u << offset) & 0x31)) {
        green = true;
    }
    return green;
}

// Sports checks the fanfare flag before resolving a label, and starts the
// system sound by ID. The shared audio wrapper instead always resolves it.
// Provisional offsets follow RPSndAudioMgr::mIsDisableFanfare and mHandleSystemSe.
static inline void PlayHintSound(unsigned int id) {
    RPSndAudioMgr* audio = RPSndAudioMgr::GetInstance();
    u8* data = reinterpret_cast<u8*>(audio);
    if (data[0x970]) {
        const char* name = audio->getSoundArchive().GetSoundLabelString(id);
        if (name[7] == 'B' && name[8] == 'G' && name[9] == 'M') return;
    }
    audio->startSound(reinterpret_cast<nw4r::snd::SoundHandle*>(data + 0x928), id);
}

void RPGolSequenceManager::UpdateHint() {
    RPGolSequenceManager* manager = lbl_804BF920;
    if (manager->mHint == Closing) {
        RPSysMessageWinMgr* window = RPSysMessageWinMgr::GetInstance();
        if (window->isDisp()) {
            if (window->isIdle()) {
                PlayHintSound(0xbf);
            }
            window->startFadeOut();
        } else {
            manager->mHint = Inactive;
            manager->mIdleFrames = 0;
        }
        return;
    }
    if (!lbl_804BF8D0->mUnk33C) {
        if (RPSysMessageWinMgr::GetInstance()->isDisp()) manager->mHint = Closing;
        return;
    }
    switch (manager->mHint) {
    case Inactive:
        if (lbl_804BF8D0->settings->mUnk38) {
            if (++manager->mIdleFrames > 900) {
                lbl_804BF948->GetArg()->SetHintVisible(true);
                manager->mHint = WaitPress;
            }
            if (fn_802A0CA8(lbl_804BF8D0->settings)->down(0x70f)) {
                manager->mIdleFrames = 0;
            }
        }
        break;
    case WaitPress:
        if (fn_802A0CA8(lbl_804BF8D0->settings)->upTrigger(0x800)) {
            manager->mHint = WaitRelease;
        }
        break;
    case WaitRelease:
        if (fn_802A0CA8(lbl_804BF8D0->settings)->upTrigger(0x800)) {
            lbl_804BF8D0->shotEnabled = false;
            manager->mHint = Opening;
        }
        break;
    case Opening: {
        int message = IsGreen(lbl_804BF8D0->settings->surface) ? 0x5a5f : 0x5a5e;
        lbl_804BF948->GetArg()->SetHintVisible(true);
        RPSysMessageWinMgr::GetInstance()->setWindow(RPSysMessageWinMgr::cColor_Black,
                                                    RPSysMessageWinMgr::cPosition_Up);
        RPSysMessageWinMgr::GetInstance()->setMessage(lbl_804BF850->mpMessage, message, 0);
        RPSysMessageWinMgr::GetInstance()->startFadeIn(false, 0);
        PlayHintSound(0xbe);
        manager->mHint = Visible;
        break;
    }
    case Visible:
        lbl_804BF8D0->DelayShot();
        if (fn_802A0CA8(lbl_804BF8D0->settings)->downTrigger(0xf0f)) {
            RPSysMessageWinMgr::GetInstance()->startFadeOut();
            PlayHintSound(0xbf);
            lbl_804BF948->GetArg()->SetHintVisible(false);
            RPGolPlayerManager* players = lbl_804BF8D0;
            fn_8029E62C(players->settings, 0);
            players->shotEnabled = true;
            manager->mHint = Closing;
            manager->mResetBalloons = false;
        } else if (manager->mResetBalloons) {
            lbl_804BF890->ResetBalloons();
        }
        break;
    }
}

bool RPGolSequenceManager::IsHintClosing() { return lbl_804BF920->mHint == Closing; }
bool RPGolSequenceManager::IsHintInactive() { return lbl_804BF920->mHint == Inactive; }
void RPGolSequenceManager::ResetFrame() { lbl_804BF920->mFrame = 0; }
int RPGolSequenceManager::GetFrame() { return lbl_804BF920->mFrame; }
