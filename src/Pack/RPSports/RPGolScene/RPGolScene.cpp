#include <Pack/RPSports/RPGolScene/RPGolScene.h>

class RPGolMain {
public:
    u32 mUnk0;
    RPGolScene* mpScene;
};

extern RPGolMain* lbl_804BF850;
extern "C" void fn_8028E858();
extern "C" void fn_8028E584(RPGolMain*);
extern "C" void fn_8028E40C(RPGolMain*);
extern "C" void fn_8028E3A4(RPGolMain*);
extern "C" void fn_8028E39C(RPGolMain*);
extern "C" void fn_8028E158(RPGolMain*);
extern "C" void fn_8028E0E4(RPGolMain*);
extern "C" void fn_8028E814();
extern "C" void fn_8028E0B0(RPGolMain*);

RPGolScene::~RPGolScene() {}

void RPGolScene::OnConfigure() {
    fn_8028E858();
    mpMain = lbl_804BF850;
    fn_8028E584(mpMain);
    mpMain->mpScene = this;
}

void RPGolScene::OnLoadResource() {
    fn_8028E40C(mpMain);
}

void RPGolScene::OnReset() {
    fn_8028E3A4(mpMain);
    fn_8028E39C(mpMain);
}

void RPGolScene::OnCalculate() {
    fn_8028E158(mpMain);
}

void RPGolScene::OnExit() {
    fn_8028E0E4(mpMain);
    fn_8028E814();
}

void RPGolScene::OnUserDraw() {
    fn_8028E0B0(mpMain);
}

void RPGolScene::OnDebugDraw() {}
