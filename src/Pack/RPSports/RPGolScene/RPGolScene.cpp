#include <Pack/RPSports/RPGolScene/RPGolScene.h>
#include <Pack/RPSports/RPGolScene/RPGolMain.h>

RPGolScene::~RPGolScene() {}

void RPGolScene::OnConfigure() {
    RPGolMain::CreateInstance();
    mpMain = lbl_804BF850;
    mpMain->Configure();
    mpMain->mpScene = this;
}

void RPGolScene::OnLoadResource() {
    mpMain->LoadResource();
}

void RPGolScene::OnReset() {
    mpMain->Reset();
    mpMain->ResetField();
}

void RPGolScene::OnCalculate() {
    mpMain->Update();
}

void RPGolScene::OnExit() {
    mpMain->Exit();
    RPGolMain::DestroyInstance();
}

void RPGolScene::OnUserDraw() {
    mpMain->Draw();
}

void RPGolScene::OnDebugDraw() {}
