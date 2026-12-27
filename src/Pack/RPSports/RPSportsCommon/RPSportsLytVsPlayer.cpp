#include <Pack/RPSports/RPSportsCommon/RPSportsLytVsPlayer.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsCpuData.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsSkipAButton.h>

extern "C" int fn_801BEBC0(int);

namespace {
wchar_t sLevel[32];
}

RPSportsLytVsPlayer::RPSportsLytVsPlayer()
    : mpMessage(NULL), mpLayout(NULL), mState(Idle), mCpuIndex(-1),
      mHoldFrames(0.0f), mVisible(false) {
    for (int i = 0; i < 16; ++i) {
        mpPanes[i] = NULL;
    }
}

void RPSportsLytVsPlayer::LoadResource(EGG::Archive* archive, RPSysMessage* message) {
    mpMessage = message;
    RPSysLytResAccessor* accessor = RPSysLytResAccessor::create(NULL);
    accessor->mountArchive(RPSysResourceManager::GetFileFromArchive(archive, "spVsPlayer.arc"));
    mpLayout = RPSysLayout::create(NULL, accessor, "spVsPlayer_00.brlyt");
    mpIn = mpLayout->createAnmObj(NULL, accessor, "spVsPlayer_00_in_00.brlan");
    mpOn = mpLayout->createAnmObj(NULL, accessor, "spVsPlayer_00_on_00.brlan");
    mpOff = mpLayout->createAnmObj(NULL, accessor, "spVsPlayer_00_off_00.brlan");
    mpP2 = mpLayout->createAnmObj(NULL, accessor, "spVsPlayer_00_p2_00.brlan");
    mpCpu = mpLayout->createAnmObj(NULL, accessor, "spVsPlayer_00_cpu_00.brlan");
    mpPanes[2] = mpLayout->findPane("N_lampL_00");
    mpPanes[3] = mpLayout->findPane("P_lampL_00");
    mpPanes[4] = mpLayout->findPane("P_lampL_01");
    mpPanes[5] = mpLayout->findPane("P_lampL_02");
    mpPanes[6] = mpLayout->findPane("P_lampL_03");
    mpPanes[7] = mpLayout->findPane("N_lampR_00");
    mpPanes[8] = mpLayout->findPane("P_lampR_00");
    mpPanes[9] = mpLayout->findPane("P_lampR_01");
    mpPanes[10] = mpLayout->findPane("P_lampR_02");
    mpPanes[11] = mpLayout->findPane("P_lampR_03");
    mpPanes[12] = mpLayout->findPane("P_baseR_00");
    mpPanes[13] = mpLayout->findPane("P_baseR_01");
    mpPanes[14] = mpLayout->findPane("P_wbaseR_00");
    mpPanes[15] = mpLayout->findPane("T_levelR_00");
}

void RPSportsLytVsPlayer::Reset() {
    mpLayout->unbindAllAnmObj();
    mState = Idle;
    mFrame = 0.0f;
    mVisible = false;
    mHoldFrames = 0.0f;
}

void RPSportsLytVsPlayer::Calculate() {
    switch (mState) {
    case Idle:
        mVisible = false;
        break;
    case Starting: {
        mpLayout->unbindAllAnmObj();
        mpLayout->bindAnmObj(mpIn);
        mpIn->play();
        if (RPSportsPlayerMgr::GetInstance()->GetPlayerNum() == 1) {
            RPSysLayout::bindAnmObjToPane(mpCpu, mpPanes[12]);
            RPSysLayout::bindAnmObjToPane(mpCpu, mpPanes[13]);
            RPSysLayout::bindAnmObjToPane(mpCpu, mpPanes[14]);
            RPSysLayout::bindAnmObjToPane(mpCpu, mpPanes[15]);
        } else {
            RPSysLayout::bindAnmObjToPane(mpP2, mpPanes[12]);
            RPSysLayout::bindAnmObjToPane(mpP2, mpPanes[13]);
            RPSysLayout::bindAnmObjToPane(mpP2, mpPanes[14]);
            RPSysLayout::bindAnmObjToPane(mpP2, mpPanes[15]);
        }
        s32 i;
        RPSportsSkipAButton* skip = RPSportsBaseScene::GetInstance()->GetSkipAButton();
        s32 count = RPSportsPlayerMgr::GetInstance()->GetPlayerNum();
        skip->DisableAllPlayers();
        for (i = 0; i < count; ++i) {
            skip->EnablePlayer(i);
        }
        skip->Start(mpLayout->findPane("N_ABuPosition_00"), 0.0f, 0.0f,
                    RPSportsSkipAButton::PressedRemotes);
        SetNames(SetLevels());
        mFrame = 0.0f;
        ++mState;
    }
    // Fall through to update the LEDs on the first frame.
    case Waiting:
        if (RPSportsPlayerMgr::GetInstance()->GetPlayerNum() == 1) {
            UpdateLEDs(0, 2, true);
            UpdateLEDs(1, 7, false);
        } else {
            UpdateLEDs(0, 2, true);
            UpdateLEDs(1, 7, true);
        }
        mpLayout->calc();
        if (RPSportsBaseScene::GetInstance()->GetSkipAButton()->IsFinished()) {
            ++mState;
        }
        mVisible = true;
        break;
    case Finished:
        if (mHoldFrames > 0.0f) {
            mHoldFrames -= 1.0f;
            mpLayout->calc();
            mVisible = true;
        } else {
            mVisible = false;
        }
        break;
    }
}

void RPSportsLytVsPlayer::Draw() {
    if (mVisible) {
        mpLayout->draw();
    }
}

void RPSportsLytVsPlayer::Start() {
    if (mState == Idle) {
        mState = Starting;
    }
}

bool RPSportsLytVsPlayer::IsFinished() const {
    return mState == Finished;
}

void RPSportsLytVsPlayer::SetCpuPlayer(s32 index) {
    mCpuIndex = index;
}

void RPSportsLytVsPlayer::UpdateLEDs(s32 player, int base, bool enabled) {
    int first = base + 1;
    for (int i = 0; i < 4; ++i) {
        RPSysLayout::unbindAnmObjToPane(mpOn, mpPanes[first + i]);
        RPSysLayout::unbindAnmObjToPane(mpOff, mpPanes[first + i]);
    }
    int firstLED = base + 1;
    if (enabled) {
        RPSportsPlayerMgr* mgr = RPSportsPlayerMgr::GetInstance();
        // The original resolves the channel twice before reading the controller ID.
        int remote = mgr->GetChannel(mgr->GetChannel(player));
        int channel = EGG::CoreControllerMgr::instance()->getNthController(remote)->getChannelID();
        for (int i = 0; i < 4; ++i) {
            if (i == channel) {
                RPSysLayout::bindAnmObjToPane(mpOn, mpPanes[firstLED + i]);
            } else {
                RPSysLayout::bindAnmObjToPane(mpOff, mpPanes[firstLED + i]);
            }
        }
    } else {
        mpPanes[base]->SetVisible(false);
    }
}

void RPSportsLytVsPlayer::SetNames(f32 opponentLevel) {
    RPSysMessage* message = RPSportsBaseScene::GetInstance()->GetMessage();
    RPSportsPlayerMgr* mgr = RPSportsPlayerMgr::GetInstance();
    RPSportsPlayer* first = mgr->GetPlayer(0);
    RPSportsPlayer* second = mgr->GetPlayer(1);
    s32 count = mgr->GetPlayerNum();
    mpLayout->findTextBox("T_pNameL_00")->setMessage(
        message, 0x58B6, 0, 2, first->GetName(), first->GetProLabel());
    mpLayout->findTextBox("T_pNameL_01")->setMessage(
        message, 0x58B6, 0, 2, first->GetName(), first->GetProLabel());
    if (count == 1) {
        if (mCpuIndex >= 0) {
            const wchar_t* name = RPSportsBaseScene::GetInstance()->GetCpuData()->GetPlayer(mCpuIndex)->GetName();
            mpLayout->findTextBox("T_pNameR_00")->setMessage(
                message, 0x58C0, 0, 2, name, mgr->GetProLabel(opponentLevel));
            mpLayout->findTextBox("T_pNameR_01")->setMessage(
                message, 0x58C0, 0, 2, name, mgr->GetProLabel(opponentLevel));
        } else {
            mpLayout->findTextBox("T_pNameR_00")->setMessage(
                message, 0x58C0, 0, 2, second->GetName(), mgr->GetProLabel(opponentLevel));
            mpLayout->findTextBox("T_pNameR_01")->setMessage(
                message, 0x58C0, 0, 2, second->GetName(), mgr->GetProLabel(opponentLevel));
        }
    } else {
        mpLayout->findTextBox("T_pNameR_00")->setMessage(
            message, 0x58C0, 0, 2, second->GetName(), second->GetProLabel());
        mpLayout->findTextBox("T_pNameR_01")->setMessage(
            message, 0x58C0, 0, 2, second->GetName(), second->GetProLabel());
    }
}

f32 RPSportsLytVsPlayer::SetLevels() {
    RPSysMessage* message = RPSportsBaseScene::GetInstance()->GetMessage();
    RPSportsPlayerMgr* mgr = RPSportsPlayerMgr::GetInstance();
    s32 count = mgr->GetPlayerNum();
    int opponent;
    int level = mgr->GetPlayer(0)->GetSkillLevel(0);
    RPSysStringUtility::GetStringHalfSizeNumber(level, sLevel, 32, false);
    mpLayout->findTextBox("T_levelL_00")->setMessage(message, 0x58B7, 0, 1, sLevel);
    mpLayout->findTextBox("T_levelL_01")->setMessage(message, 0x58B7, 0, 1, sLevel);
    if (count == 2) {
        opponent = mgr->GetPlayer(1)->GetSkillLevel(0);
    } else {
        int sport = RPSportsBaseScene::GetInstance()->GetSport();
        int limit = 1500;
        if (sport == 0) {
            limit = 1200;
        }
        if (level > limit) {
            level = limit;
        }
        int sumLevel = level + fn_801BEBC0(100);
        opponent = sumLevel + 50;
    }
    RPSysStringUtility::GetStringHalfSizeNumber(opponent, sLevel, 32, false);
    mpLayout->findTextBox("T_levelR_00")->setMessage(message, 0x58C1, 0, 1, sLevel);
    mpLayout->findTextBox("T_levelR_01")->setMessage(message, 0x58C1, 0, 1, sLevel);
    return opponent;
}
