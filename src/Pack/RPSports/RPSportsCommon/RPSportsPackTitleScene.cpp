#include <Pack/RPSports/RPSportsCommon/RPSportsPackTitleScene/RPSportsPackTitleScene.h>
#include <Pack/RPSystem.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBuildTimeViewer.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPKernel.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSystem/RPSysGameOption.h>

class RPSportsTitleBgCamera {
public:
    RPSportsTitleBgCamera();
    u8 data[0xc];
};

class RPSportsTitleBgModel {
public:
    RPSportsTitleBgModel();
    u8 data[0x48];
};

class RPSportsLytTitle {
public:
    RPSportsLytTitle();
    struct Prompt {
        u8 data[0x3c];
        int state;
        u8 unk40[8];
        int heldA;
        int heldB;
    };
    u8 data[8];
    Prompt* prompt;
};

class RPUtlGameResourceMgr;
extern "C" {
extern RPUtlGameResourceMgr* lbl_804BF668;
void fn_801BD778();
void fn_801BD734();
void fn_801BD65C(RPUtlGameResourceMgr*, int);
void fn_801CC9F4(RPUtlLoadSaveDataScene*);
void fn_80209F00(RPSportsTitleBgModel*);
void fn_8020B218(RPSportsLytTitle*);
void fn_8020A2F4(RPSportsTitleBgCamera*);
void fn_80209D50(RPSportsTitleBgModel*);
void fn_8020B19C(RPSportsLytTitle*);
void fn_80209ABC(RPSportsTitleBgModel*);
void fn_8020B09C(RPSportsLytTitle*);
bool fn_80209A58(RPSportsTitleBgModel*);
void fn_8020B044(RPSportsLytTitle*);
void fn_80209BE8(RPSportsTitleBgModel*);
void fn_8020A1D8(RPSportsTitleBgCamera*);
void fn_8020B160(RPSportsLytTitle*);
void fn_8020A1A8(RPSportsTitleBgCamera*);
}

RPSportsPackTitleScene* RPSportsPackTitleScene::spInstance;

inline void RPSportsPackTitleScene::ResetBatteryChecks() {
    int i = 3;
    do {
        mBattery[i].state = 0;
        mBattery[i].timer = 0;
    } while (--i >= 0);
}

inline void RPSportsPackTitleScene::PrepareTitle() {
    mState = WaitForDisplay;
    RPSysCursorDrawMgr::GetInstance()->startDpdCheck();
    RPSysCursorDrawMgr::GetInstance()->createActiveCursor();
    ResetBatteryChecks();
    if (getCreatorSceneID() == 0) {
        setFadeColor(nw4r::ut::Color(0xffffffff));
    } else {
        setFadeColor(nw4r::ut::Color(0x000000ff));
    }
}

void RPSportsPackTitleScene::Configure() {
    RPUtlLoadSaveDataScene::Configure();
    spInstance = this;
    mpCamera = new RPSportsTitleBgCamera();
    fn_801BD778();
    mpBackground = new RPSportsTitleBgModel();
    mpTitle = new RPSportsLytTitle();
    mpBuildTime = new RPSportsBuildTimeViewer();
    PrepareTitle();
}

void RPSportsPackTitleScene::LoadResource() {
    RPUtlLoadSaveDataScene::LoadResource();
    const void* common = RPSysResourceManager::GetMessageResource("common_message.bmg");
    mpCommonMessages = new RPSysMessage(common, NULL);
    mpMessage = mpCommonMessages->GetMsg(20, 0);
    fn_801BD65C(lbl_804BF668, 0);
    const void* sports = RPSysResourceManager::GetMessageResource("sports_message.bmg");
    mpSportsMessages = new RPSysMessage(sports, NULL);
    fn_80209F00(mpBackground);
    fn_8020B218(mpTitle);
}

void RPSportsPackTitleScene::Reset() {
    RPUtlLoadSaveDataScene::Reset();
    PrepareTitle();
    fn_8020A2F4(mpCamera);
    fn_80209D50(mpBackground);
    fn_8020B19C(mpTitle);
    // The original also checks the previous stream and the fanfare gate.
    RPSndAudioMgr::GetInstance()->startStream("STRM_SportsPackTittle");
    mTimer = 0;
    int i = 3;
    do {
        mBattery[i].state = 0;
        mBattery[i].timer = 0;
        mBattery[i].channel = i;
    } while (--i >= 0);
    RPSysGameOption::GetInstance()->reset();
}

void RPSportsPackTitleScene::Calculate() {
    RPUtlLoadSaveDataScene::Calculate();
    switch (mState) {
    case WaitForDisplay:
        if (isSceneDisplay()) {
            mState = WaitForBackground;
            fn_80209ABC(mpBackground);
            fn_8020B09C(mpTitle);
        }
        break;
    case WaitForBackground:
        if (fn_80209A58(mpBackground)) {
            mState = WaitForPrompt;
            fn_8020B044(mpTitle);
        }
        break;
    case WaitForPrompt:
        if (mpTitle->prompt->state == 2) {
            mState = WaitForInput;
            mTimer = 0;
        }
        break;
    case BatteryWarning:
        switch (mpWindow->getResult()) {
        case RPSysSystemWinMgr::cResult_Continue:
            mState = WaitForInput;
            mTimer = 18000;
            break;
        }
        break;
    case WaitForInput:
        CheckInput();
        break;
    case LeavingTitle:
        if (--mTimer < 0) {
            // TODO: use the stream handle's 30-frame Stop when exposed.
            RPSndAudioMgr::GetInstance()->setStreamVolume(0.0f, 30);
            setFadeColor(nw4r::ut::Color(0x000000ff));
            fn_801CC9F4(this);
        }
        break;
    }
    fn_80209BE8(mpBackground);
    fn_8020A1D8(mpCamera);
    fn_8020B160(mpTitle);
    mpBuildTime->Update();
}

void RPSportsPackTitleScene::UserDraw() {
    RPUtlLoadSaveDataScene::UserDraw();
    fn_8020A1A8(mpCamera);
    if (RPGrpRenderer::sCurrentViewNo == 1 &&
        RPGrpRenderer::sRenderPass == RPGrpRenderer::RENDERPASS_DRAW2D) {
        RPSysTextWriter* writer = RPSysTextWriter::GetInstance();
        writer->Begin();
        writer->SetDrawFlag(0x111);
        writer->SetTextColor(nw4r::ut::Color(0xffffffff));
        writer->End();
        if (mpBuildTime->IsVisible()) {
            drawTimeStamp(nw4r::ut::Color(0x000000ff));
        }
    }
}

void RPSportsPackTitleScene::Exit() {
    fn_801BD734();
    spInstance = NULL;
    RPUtlLoadSaveDataScene::Exit();
}

void RPSportsPackTitleScene::CheckInput() {
    if (--mTimer < 0) {
        mTimer = 0;
        bool low = false;
        for (int i = 3; i >= 0; --i) {
            switch (mBattery[i].Poll()) {
            case 3:
                low = true;
                break;
            }
        }
        if (low) {
            mState = BatteryWarning;
            mpWindow->setSystemWindow(RPSysSystemWinMgr::cWindowType_Warning,
                                      150, NULL, 0);
            ResetBatteryChecks();
            return;
        }
    }
    u32 hold = RPSysCoreController::getActiveController()->getCoreStatus()->getHold();
    mpTitle->prompt->heldA = (hold & WPAD_BUTTON_A) != 0;
    mpTitle->prompt->heldB = (hold & WPAD_BUTTON_B) != 0;
    if (mpTitle->prompt->state == 3) {
        mState = LeavingTitle;
        mTimer = 10;
    }
}

void RPSportsPackTitleScene::StateLoadFinish() {
    RPSysSceneCreator::GetInstance()->changeSceneAfterFade(
        RPSysSceneCreator::cSceneID_RPSportsMainScene);
}

int RPSportsPackTitleScene::BatteryCheck::Poll() {
    RPSysCoreController* controller = static_cast<RPSysCoreController*>(
        EGG::CoreControllerMgr::instance()->getNthController(channel));
    switch (state) {
    case 0:
        if (controller->requestCoreInfoAsync()) {
            state = 1;
            timer = 0;
        }
        break;
    case 1: {
        const RPSysCoreInfo& info = controller->getCoreInfo();
        if (info.isGetInfoFinish()) {
            bool low = info.isLowBattery();
            int result = 2;
            if (low) {
                result = 3;
            }
            return result;
        }
        if (++timer > 600) {
            timer = 0;
            state = 0;
        }
        break;
    }
    }
    return state;
}
