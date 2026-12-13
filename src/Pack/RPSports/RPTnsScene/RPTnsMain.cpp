#include <Pack/RPSports/RPTnsScene/RPTnsMain.h>

#include <Pack/RPAudio.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPTnsScene/RPTnsCameraMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTnsCourtMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTnsEffectMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTnsGameConfig.h>
#include <Pack/RPSports/RPTnsScene/RPTnsModelMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTnsPlayerMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTnsSeqMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTnsUiMgr.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPUtility/RPUtlRand.h>

#include <egg/audio.h>
#include <egg/core.h>

#include <nw4r/snd.h>

#include <revolution/WPAD.h>

/**
 * @brief Constructor
 */
inline RPTnsMain::RPTnsMain() : mIsPaused(FALSE) {}

RP_SINGLETON_IMPL(RPTnsMain);

/**
 * @brief Destructor
 */
RPTnsMain::~RPTnsMain() {
    RPSndAudioMgr::instance()->changeScene();
    RPUtlGameResourceMgr::DestroyInstance();
    RPTnsGameConfig::DestroyInstance();
}

void RPTnsMain::SndFxSetter::Apply(bool reset) {
    switch (reset) {
    case false: {
        EGG::ExpAudioMgr::TAudioSound3DMgrArg arg;
        arg.maxPrioReduction = 32;
        arg.interiorSize = 700.0f;
        arg.maxVolumeDistance = 60.0f;
        arg.unitDistance = 310.0f;
        mpAudioMgr->setParam3D(&arg);

        RPSndAudioMgr* pAudioMgr;
        const nw4r::snd::FxReverbHi::ReverbHiParam* pReverbParam =
            EGG::AudioFxMgr::getDefaultFxReverbHi();
        pAudioMgr = mpAudioMgr;

        if (nw4r::snd::detail::AxManager::GetInstance().GetOutputMode() ==
            nw4r::snd::OUTPUT_MODE_DPL2) {
            pAudioMgr->setFxReverbHiDpl2(
                nw4r::snd::AUX_A,
                reinterpret_cast<
                    const nw4r::snd::FxReverbHiDpl2::ReverbHiDpl2Param*>(
                    pReverbParam));
        } else {
            pAudioMgr->setFxReverbHi(nw4r::snd::AUX_A, pReverbParam);
        }

        EGG::AudioFxMgr& rFxMgr = *mpAudioMgr;
        rFxMgr.setFxChorus(nw4r::snd::AUX_B,
                           EGG::AudioFxMgr::getDefaultFxChorus());
    }
    }
}

void RPTnsMain::Configure() {
    RPTnsGameConfig::CreateInstance();
    mpConfig = RPTnsGameConfig::instance();

    mpUiMgr = new RPTnsUiMgr();
    mpCameraMgr = new RPTnsCameraMgr();
    mpEffectMgr = new RPTnsEffectMgr();
    mpPlayerMgr = new RPTnsPlayerMgr();
    mpCourtMgr = new RPTnsCourtMgr();

    RPSndAudioMgr::instance()->configureMiniGame(2);

    mpSndFxSetter = new SndFxSetter();
    mpSndFxSetter->Apply(false);

    mpSndActor = new SndActor();
    mpSeqMgr = new RPTnsSeqMgr();
    mpModelMgr = new RPTnsModelMgr();

    RPUtlGameResourceMgr::CreateInstance();

    mWaitTimer = 0;
    unk4 = 0.97f;
    mWaitRequest = 0;
}

void RPTnsMain::LoadResource() {
    const char* pFieldName;

    switch (mpConfig->GetCourtType()) {
    case RPTnsGameConfig::ECourtType_Blue: {
        pFieldName = "tns_Field_b.carc";
        break;
    }

    case RPTnsGameConfig::ECourtType_Green: {
        pFieldName = "tns_Field_a.carc";
        break;
    }
    }

    RPUtlGameResourceMgr::instance()->LoadArchive(pFieldName);

    RPSndAudioMgr::instance()->attachArchive("rp_Tns_sound.brsar", false,
                                             NULL);
    RPSndAudioMgr::instance()->loadGroup(0u, NULL, 0);
}

void RPTnsMain::Create() {
    RPUtlGameResourceMgr* pResourceMgr = RPUtlGameResourceMgr::instance();

    void* pBreff = pResourceMgr->GetFile("effect/sports_tennis.breff", 0);
    void* pBreft = pResourceMgr->GetFile("effect/sports_tennis.breft", 0);

    RPSportsBaseScene::getCurrentScene()->getEffectCreator()->setEffectResource(
        pBreff, pBreft);

    unk34 = RPSportsBaseScene::getCurrentScene()->getUnk60();

    mpCameraMgr->Create();
    mpPlayerMgr->Create();
    mpCourtMgr->Create();
    mpModelMgr->Create();
    mpUiMgr->Create();
    mpCameraMgr->PostCreate();
}

void RPTnsMain::Reset() {
    RPUtlRand::Initialize();

    mIsPaused = FALSE;

    mpConfig->Reset();
    mpCameraMgr->Reset();
    mpModelMgr->Reset();
    mpCourtMgr->Reset();
    mpSeqMgr->Reset();
    mpPlayerMgr->Reset();
    mpUiMgr->Reset();
    mpEffectMgr->fn_801C8138();
}

void RPTnsMain::PreCalculate() {
    for (int i = WPAD_MAX_CONTROLLERS - 1; i >= 0; i--) {
        if (EGG::CoreControllerMgr::instance()->getNthController(i)->down(
                0xF0F)) {
            RPUtlRand::Advance();
        }
    }

    mpSeqMgr->PreCalculate();
    mpCameraMgr->PreCalculate();

    if (mWaitRequest > 0) {
        mWaitTimer = mWaitRequest + 1;
        mWaitRequest = 0;
    }

    if (--mWaitTimer <= 0) {
        mWaitTimer = 0;

        mpUiMgr->PreCalculate();
        mpModelMgr->PreCalculate();
        mpCourtMgr->PreCalculate();
        mpPlayerMgr->PreCalculate();
    }
}

void RPTnsMain::SubCalculate() {
    if (mWaitTimer > 0) {
        return;
    }

    mpCourtMgr->SubCalculate();
    mpPlayerMgr->SubCalculate();
    mpModelMgr->SubCalculate();
}

void RPTnsMain::PostCalculate() {
    if (mWaitTimer > 0) {
        return;
    }

    mpModelMgr->PostCalculate();
    mpCourtMgr->PostCalculate();
    mpPlayerMgr->PostCalculate();
    mpEffectMgr->PostCalculate();
    mpSeqMgr->PostCalculate();
}

void RPTnsMain::CalcView() {
    mpUiMgr->CalcView();
    mpModelMgr->UpdateModels();
    mpCourtMgr->CalcView();
    mpPlayerMgr->CalcView();
    mpCameraMgr->CalcView();
    mpModelMgr->CalcView();

    // TODO(Sino) Each call is guarded by a camera count check, which is not
    // accessible from outside of EGG::TAudioSound3DMgr
    RPSndAudioMgr::instance()->setListenerMatrix(0,
                                                 mpCameraMgr->GetViewMtx(0));
    RPSndAudioMgr::instance()->setListenerMatrix(1,
                                                 mpCameraMgr->GetViewMtx(1));
}

void RPTnsMain::UserDraw() {
    mpCameraMgr->UserDraw();
}

void RPTnsMain::pauseCallBack(bool enter) {
    mpUiMgr->PauseCallBack(enter);
}

// TODO(Sino) This function is unused and stripped from the final binary,
// but its string literal remains in the pool.
const char* RPTnsMain_GetMessageFileName() {
    return "sports_message.bmg";
}
