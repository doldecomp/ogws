#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTnsMain.h>

#include <revolution/WPAD.h>

void RPTnsScene::OnConfigure() {
    RPTnsMain::CreateInstance();
    mpMain = RPTnsMain::instance();
    mpMain->Configure();
}

void RPTnsScene::OnLoadResource() {
    mpMain->LoadResource();
    mpMain->Create();
}

void RPTnsScene::OnReset() {
    mpMain->Reset();
}

void RPTnsScene::OnCalculate() {
    if (mpMain->IsPaused()) {
        mpMain->CalcView();
    } else {
        mpMain->PreCalculate();

        for (s32 i = 3; i >= 0; i--) {
            mpMain->SubCalculate();
        }

        mpMain->PostCalculate();
        mpMain->CalcView();
    }
}

void RPTnsScene::OnExit() {
    RPTnsMain::DestroyInstance();

    for (s32 i = WPAD_MAX_CONTROLLERS - 1; i >= 0; i--) {
        WPADControlMotor(i, WPAD_MOTOR_OFF);
    }
}

void RPTnsScene::OnUserDraw() {
    mpMain->UserDraw();
}

void RPTnsScene::OnDebugDraw() {}

void RPTnsScene::pauseCallBack(bool enter) {
    mpMain->pauseCallBack(enter);
}
