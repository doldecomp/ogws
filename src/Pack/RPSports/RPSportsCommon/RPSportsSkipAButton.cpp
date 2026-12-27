#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsSkipAButton.h>

void RPSportsSkipAButton::LoadResource(EGG::Archive* pArchive) {
    mpButton = new RPSportsLytAButton();
    mpButton->LoadResource(pArchive);
}

void RPSportsSkipAButton::Reset() {
    mpButton->Reset();
    mStatus = Idle;
}

void RPSportsSkipAButton::Calculate() {
    if (mStatus == FadeIn && mpButton->isDisp()) {
        mStatus = Display;
    }

    if (mStatus == Display) {
        bool pressed = false;
        u32 speakers = 0;
        for (int i = 0; i < 4; ++i) {
            if (!mEnabled[i]) {
                continue;
            }

            s32 channel = RPSportsPlayerMgr::GetInstance()->GetChannel(i);
            const u32 flags[] = {1, 2, 4, 8};
            if (mSoundMode == AllEnabledRemotes) {
                speakers |= flags[channel];
                if (RP_GET_CORE_CTRL(channel)->downTrigger(
                        EGG::cCORE_BUTTON_A)) {
                    pressed = true;
                }
            } else if (RP_GET_CORE_CTRL(channel)->downTrigger(
                           EGG::cCORE_BUTTON_A)) {
                pressed = true;
                speakers |= flags[channel];
            }
        }

        if (pressed) {
            RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
                "SE_TR_Common_Sports_DemoSkipButton", speakers);
            RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(
                "SE_TR_Common_Sports_DemoSkipButton_TVSP", speakers);
            mpButton->startFadeOut();
            mStatus = FadeOut;
        }
    }

    if (mStatus == FadeOut && mpButton->isIdle()) {
        mStatus = Idle;
    }
    mpButton->Calculate();
}

void RPSportsSkipAButton::Draw() {
    mpButton->Draw();
}

void RPSportsSkipAButton::Start(nw4r::lyt::Pane* pParent, f32 x, f32 y,
                                SoundMode mode) {
    mpButton->startFadeIn(pParent, x, y);
    mSoundMode = mode;
    mStatus = FadeIn;
}

bool RPSportsSkipAButton::IsFinished() const {
    return mStatus == Idle || mStatus == FadeOut;
}

bool RPSportsSkipAButton::IsIdle() const {
    return mStatus == Idle;
}

void RPSportsSkipAButton::DisableAllPlayers() {
    mEnabled[0] = mEnabled[1] = mEnabled[2] = mEnabled[3] = false;
}

void RPSportsSkipAButton::EnablePlayer(s32 player) {
    if (player < 0) {
        mEnabled[0] = mEnabled[1] = mEnabled[2] = mEnabled[3] = true;
    } else {
        mEnabled[player] = true;
    }
}

void RPSportsSkipAButton::SetVisible(bool visible) {
    mpButton->setVisible(visible);
}
