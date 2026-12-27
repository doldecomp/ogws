#include <egg/gfxe/eggScreen.h>
#include <Pack/RPSports/RPBoxScene/RPBoxMain.h>
#include <Pack/RPSports/RPBoxScene/RPBoxLayoutManager.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSound.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <egg/gfxe/eggDrawGX.h>

extern f32 lbl_804BDC30;
extern u32 lbl_803C1900[];

RPBoxMain::~RPBoxMain() {}

RPBoxMain::RPBoxMain() {
    mode = 5;
    phaseTable = lbl_803C1900;
    phase = last = previous = next = 255;
    frame = priorFrame = 0.0f;
    counter = 0;
    subphaseTable = lbl_803C1900;
    subphase = sublast = subprevious = subnext = 255;
    subframe = subpriorFrame = 0.0f;
    subcounter = 0;
    RPBoxLayoutManager::CreateInstance();
}

void RPBoxMain::Configure() {
    RPBoxLayoutManager::GetInstance()->Create();
    unkE0 = 0;
}

void RPBoxMain::LoadResource() {
    RPBoxLayoutManager::GetInstance()->LoadResource();
}

void RPBoxMain::Reset() {
    RPGrpView::ScreenEffect* effect = RPGrpRenderer::GetCurrent()->GetView(28)->GetScreenEffect();
    GXColor clear = {0, 0, 0, 0};
    effect->SetColorMultiply(EGG::DrawGX::WHITE);
    effect->SetColorBlend(clear);
    ResetScore();
    last = previous = 255;
    frame = priorFrame = 0.0f;
    counter = 0;
    phase = next = 0;
    sublast = subprevious = 255;
    subframe = subpriorFrame = 0.0f;
    subcounter = 0;
    subphase = subnext = 0;
    unkE8 = 0;
    RPBoxLayoutManager::GetInstance()->Reset();
    lbl_804BF958->sound->SetMode(2);
}

void RPBoxMain::Calculate() {}

void RPBoxMain::EndFrame() {
    RPBoxLayoutManager::GetInstance()->SetScale(lbl_804BDC30);
    RPBoxLayoutManager::GetInstance()->Draw();
}

void RPBoxMain::Exit() {
    RPBoxLayoutManager::GetInstance()->Finish();
    RPBoxLayoutManager::DestroyInstance();
}

void RPBoxMain::Draw() {
    if (RPGrpRenderer::sRenderPass != RPGrpRenderer::RENDERPASS_DRAW2D)
        return;
    switch (RPGrpRenderer::sCurrentViewNo) {
    case 7:
        switch (mode) {
        case 1:
            if (RPGrpRenderer::GetCurrent()->GetView(4)->IsSysCalc()) {
                EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR, EGG::DrawGX::ZMODE_ALWAYS);
                nw4r::math::VEC3 line[2];
                line[0] = nw4r::math::VEC3(0.0f, EGG::Screen::GetSizeYMax() / 2, 0.0f);
                line[1] = nw4r::math::VEC3(0.0f, -EGG::Screen::GetSizeYMax() / 2, 0.0f);
                EGG::DrawGX::DrawLine(line, 2, EGG::DrawGX::BLACK, 8);
            }
            break;
        case 2: case 3: case 4: case 7:
            break;
        }
        RPGrpRenderer::PrepareLayoutDraw();
        RPBoxLayoutManager::GetInstance()->Calculate();
        break;
    }
}

bool RPBoxMain::IsRoundStart() const {
    bool result = false;
    bool ready = false;
    bool match = true;
    int current = mode;
    if (current != 0 && current != 1)
        match = false;
    if (match && phase == 3)
        ready = true;
    if (ready && subphase == 0)
        result = true;
    return result;
}

bool RPBoxMain::UsesReplayRate() const {
    bool result = false;
    bool active = false;
    bool match = false;
    int current = mode;
    if ((u32)current <= 7 && ((1 << current) & 0x83))
        match = true;
    if (match && phase == 6)
        active = true;
    bool replay;
    if (active) {
        u32 sub = subphase;
        replay = true;
        if (sub != 6 && sub != 8)
            replay = false;
        if (replay)
            result = true;
    }
    return result;
}

void RPBoxMain::ResetScore() {
    timerA = 0.0f;
    timerB = 0.0f;
    flags = 0;
    round = 0;
    lastRound = -1;
    roundTime = -1.0f;
    result = 0;
    decidingRound = 255;
    for (int i = 0; i < 12; ++i) {
        scores[0][i] = 0.0f;
        scores[1][i] = 0.0f;
        roundResult[i] = 0;
    }
    countA = countB = 0;
}

void RPBoxMain::DecideResult() {
    int winsA = 0, winsB = 0;
    decidingRound = 2;
    f32 threshold = 0.1f;
    for (int i = 0; i < 3; ++i) {
        f32 difference = scores[0][i] - scores[1][i];
        if (difference < -threshold) {
            roundResult[i] = 1;
            ++winsA;
        } else if (difference > threshold) {
            roundResult[i] = 2;
            ++winsB;
        } else {
            roundResult[i] = 3;
        }
        if (winsA == 2 || winsB == 2)
            decidingRound = i;
    }
    if (winsA == winsB)
        result = 3;
    else if (winsA > winsB)
        result = 1;
    else
        result = 2;
}
