#include <Pack/RPSports/RPSportsCommon/RPSportsLytPlayerChange.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsSkipAButton.h>

#include <cstdio>

extern "C" {
void fn_801D19DC(RPSportsLytABPress*, s32);
bool fn_801D1948(RPSportsLytABPress*);
void fn_801EE518(RPSportsBaseScene*, bool);
}

int lbl_804BF6E8;

namespace {
struct PlayerChangeArgs {
    s32 player;
    u8 unk4[0x30 - 4];
    int frame;
};
}

void RPSportsLytPlayerChange::init(RPSysLytResAccessor* accessor, RPSysMessage* message) {
    mpMessage = message;
    mpLayout = RPSysLayout::create(NULL, accessor, "playerIntroduction_01.brlyt");
    mpIn = mpLayout->createAnmObj(NULL, accessor, "playerIntroduction_01_in_00.brlan");
    mpOut = mpLayout->createAnmObj(NULL, accessor, "playerIntroduction_01_out_00.brlan");
    mpStrap = mpLayout->findPane("N_strap_00");
    for (int i = 0; i < 4; ++i) {
        char name[64];
        std::sprintf(name, "P_P%dLED_00", i + 1);
        mpLEDs[i] = mpLayout->findPane(name);
        mpLEDAnims[i][0] = mpLayout->createAnmObj(NULL, accessor, "playerIntroduction_01_offLED_00.brlan");
        mpLEDAnims[i][1] = mpLayout->createAnmObj(NULL, accessor, "playerIntroduction_01_onLED_00.brlan");
    }
    mpBase = mpLayout->findPicture("p_base_00");
    mpName = mpLayout->findTextBox("T_pName_00");
}

void RPSportsLytPlayerChange::reset() {
    mpLayout->reset();
    mpLayout->unbindAllAnmObj();
    state = Idle;
    mLEDState[0] = mLEDState[1] = mLEDState[2] = mLEDState[3] = -1;
    RPSportsBaseScene::GetInstance()->GetSkipAButton()->Reset();
    mAutoAdvance = false;
    mWaitFrames = 0;
    mPlayedSound = false;
}

void RPSportsLytPlayerChange::calc(SceneContext* __restrict context) {
    PlayerChangeArgs* args = reinterpret_cast<PlayerChangeArgs*>(context);
    if ((state == Entering || state == Waiting) && !mPlayedSound &&
        (lbl_804BF6E8 == 1 || args->frame > 30)) {
        u32 speakers = 0;
        int channel = RPSportsPlayerMgr::GetInstance()->GetChannel(args->player);
        if (channel == 0) {
            speakers = 1;
        }
        if (channel == 1) {
            speakers = 2;
        }
        if (channel == 2) {
            speakers = 4;
        }
        if (channel == 3) {
            speakers = 8;
        }
        RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
            "SE_TR_Common_Jyunban", speakers);
        RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
            "SE_TR_Common_Jyunban_TVSP", speakers);
        mPlayedSound = true;
    }

    switch (state) {
    case Idle:
        if (mIsVisible) {
            mPlayedSound = false;
            mpLayout->unbindAllAnmObj();
            mpLayout->bindAnmObj(mpIn);
            s32 index = args->player;
            mpIn->play();
            mLEDState[0] = mLEDState[1] = mLEDState[2] = mLEDState[3] = -1;
            state = Entering;
            mpBase->applyPlayerColor(index);
            if (lbl_804BF6E8 == 1 && RPSportsPlayerMgr::GetInstance()->GetPlayerNum() == 1) {
                mAutoAdvance = true;
            } else {
                mAutoAdvance = false;
            }
            mWaitFrames = 0;
            if (!mAutoAdvance) {
                RPSportsSkipAButton* skip = RPSportsBaseScene::GetInstance()->GetSkipAButton();
                skip->Start(mpLayout->findPane("N_ABuPosition_00"), 0.0f, 0.0f,
                            RPSportsSkipAButton::AllEnabledRemotes);
            }
        }
        break;
    case Entering:
        if (mpIn->isFinished()) {
            state = Waiting;
            fn_801D19DC(RPSportsBaseScene::GetInstance()->GetABPress(), args->player);
        }
        break;
    case Waiting:
        RPSportsBaseScene::GetInstance()->GetSkipAButton()->DisableAllPlayers();
        if (!fn_801D1948(RPSportsBaseScene::GetInstance()->GetABPress())) {
            RPSportsBaseScene::GetInstance()->GetSkipAButton()->SetVisible(false);
            fn_801EE518(RPSportsBaseScene::GetInstance(), false);
        } else {
            ++mWaitFrames;
            RPSportsBaseScene::GetInstance()->GetSkipAButton()->SetVisible(true);
            fn_801EE518(RPSportsBaseScene::GetInstance(), true);
            RPSportsBaseScene::GetInstance()->GetSkipAButton()->EnablePlayer(args->player);
            bool advance = false;
            if (!mAutoAdvance && RPSportsBaseScene::GetInstance()->GetSkipAButton()->IsFinished()) {
                advance = true;
            }
            if (mAutoAdvance && mWaitFrames > 102) {
                advance = true;
            }
            if (advance) {
                mpLayout->unbindAllAnmObj();
                mpLayout->bindAnmObj(mpOut);
                mpOut->play();
                mLEDState[0] = mLEDState[1] = mLEDState[2] = mLEDState[3] = -1;
                state = Leaving;
            }
        }
        break;
    case Leaving:
        if (mpOut->isFinished() && RPSportsBaseScene::GetInstance()->GetSkipAButton()->IsIdle()) {
            state = Idle;
        }
        break;
    }

    for (int i = 0; i < 4; ++i) {
        int led = 0;
        int remote = RPSportsPlayerMgr::GetInstance()->GetChannel(args->player);
        if (i == EGG::CoreControllerMgr::instance()->getNthController(remote)->getChannelID()) {
            led = 1;
        }
        if (led != mLEDState[i]) {
            if (mLEDState[i] >= 0) {
                RPSysLayout::unbindAnmObjToPane(mpLEDAnims[i][mLEDState[i]], mpLEDs[i]);
            }
            RPSysLayout::bindAnmObjToPane(mpLEDAnims[i][led], mpLEDs[i]);
            mpLEDAnims[i][led]->play();
            mLEDState[i] = led;
        }
    }

    bool shared = false;
    if (RPSportsPlayerMgr::GetInstance()->GetRemoteNum() < RPSportsPlayerMgr::GetInstance()->GetPlayerNum()) {
        shared = true;
    }
    s32 playerIndex = args->player;
    mpStrap->SetVisible(shared);
    RPSportsPlayer* player = RPSportsPlayerMgr::GetInstance()->GetPlayer(playerIndex);
    player->GetName();
    mpName->setMessage(mpMessage, 0x5A51, 0, 2, player->GetName(), player->GetProLabel());
    mpLayout->calc();
}

void RPSportsLytPlayerChange::draw() {
    mpLayout->draw();
}

bool RPSportsLytPlayerChange::isFinished() const {
    return state == Idle;
}
