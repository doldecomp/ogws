#include <Pack/RPSports/RPSportsCommon/RPSportsPhysicalGraph.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPhysicalMgr.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsAlphaCtrl.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLayoutUtility.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytBackButton.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytPhysicalMenu.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPhysicalText.h>

using nw4r::math::VEC2;
extern "C" {
int fn_801CE28C(RPSportsLayoutButtonMgr*, VEC2, RPSysLayout*);
void fn_801CE31C(RPSportsLayoutButtonMgr*, int, int, RPSysLayout*);
void fn_8020D6E0(RPSportsPhysicalGraph*, u8);
void fn_8020D0EC(RPSportsPhysicalGraph*, u8);
void fn_8020DED4(RPSportsPhysicalGraph*);
RPSportsPhysicalGraph* fn_8020F530(RPSportsPhysicalGraph*, int);
}

void RPSportsLytPhysicalMenu::Configure() {
    accessor = RPSysLytResAccessor::create(NULL);
    text = new RPSportsPhysicalText;
    RPSportsPhysicalGraph* storage = new RPSportsPhysicalGraph;
    if (storage)
        storage = fn_8020F530(storage, 0);
    graph = storage;
    prompt = new RPSportsLytBackButton(1);
    fade = new RPSportsAlphaCtrl;
    {
        RPSysKokeshiGenInfo info;
        info.SetGenType(RPSysKokeshiManager::cGenType_Player);
        info.SetPlayerNo(0);
        info.SetIconView((RPSysKokeshiManager::IconView)2);
        info.SetWidth(96);
        info.SetHeight(96);
        icon = new RPSysKokeshiIcon(&info);
    }
}

static inline EGG::Vector2f NormalizeCursor(VEC2 point) {
    EGG::Vector2f value;
    RPSportsLayoutUtility::NormalizePosition(&value, point);
    return value;
}

bool RPSportsLytPhysicalMenu::UpdateCursor() {
    EGG::CoreStatus status =
        *RPSysCoreController::getActiveController()->getCoreStatus();
    cursor.x = -5000.0f;
    cursor.y = -5000.0f;
    if (status.dpd_valid_fg > 0) {
        cursor = RPSysCursorDrawMgr::GetInstance()->getActiveCursorPos();
        normalized = NormalizeCursor(cursor);
        return true;
    }
    return false;
}

int RPSportsLytPhysicalMenu::HitTest(VEC2 pos) {
    return fn_801CE28C(buttonMgr, pos, mainLayout);
}

int RPSportsLytPhysicalMenu::Navigate(int fallback) {
    if (usingKeys == 1) {
        int i = selection;
        u32 buttons = RPSysCoreController::getActiveController()
                          ->getCoreStatus()
                          ->getTrigger();
        if ((buttons & 0x10008) && i == 0)
            ++i;
        else if ((buttons & 0x20004) && i == 1)
            --i;
        i %= 2;
        selection = i;
        return selection;
    }
    u32 buttons = RPSysCoreController::getActiveController()
                      ->getCoreStatus()
                      ->getTrigger();
    if (buttons & 0x10008 || buttons & 0x20004 || buttons & 0x40001 ||
        buttons & 0x80002) {
        usingKeys = 1;
        selection = last;
        return selection;
    }
    return fallback;
}

void RPSportsLytPhysicalMenu::Begin() {
    counter = 3;
    if (RPSportsPhysicalMgr::IsFirstPlay())
        counter = 4;
    state = 2;
    frames = anm[0]->getLength();
    anm[0]->play();
    anm[1]->play();
    if (!graph->GetStatus())
        fn_801CE31C(buttonMgr, 0, 0, mainLayout);
    prompt->Unfocus();
    prompt->Calculate();
    prompt->Calculate();
    prompt->Calculate();
    fade->SetFadeInFrames(frames + 2);
    fade->SetMode(RPSportsAlphaCtrl::Mode_FadeIn);
}

bool RPSportsLytPhysicalMenu::IsReady() const {
    return state == 3;
}

bool RPSportsLytPhysicalMenu::IsClosed() const {
    return state == 1;
}

void RPSportsLytPhysicalMenu::Calculate() {
    prompt->Calculate();
    mainLayout->calc();
    graph->UpdatePosition(mainLayout);
    fn_8020DED4(graph);
    if (target)
        frameCursor.SetPane(target);
    frameCursor.Calculate();
    alpha = (u8)fade->Update();
    secondary->calc();
}

void RPSportsLytPhysicalMenu::Draw() {
    prompt->Draw();
    mainLayout->draw();
    frameCursor.Draw();
    GXColor color;
    color.r = 255;
    color.g = 255;
    color.b = 255;
    color.a = alpha;
    RPSysLayout::drawKokeshiIcon(screen, iconPane, icon, color);
    iconPane->SetAlpha(alpha);
}

void RPSportsLytPhysicalMenu::DrawSecondary() {
    secondary->draw();
}

void RPSportsLytPhysicalMenu::DrawGraph() {
    fn_8020D6E0(graph, (u8)alpha);
}

void RPSportsLytPhysicalMenu::DrawDetails() {
    fn_8020D0EC(graph, (u8)alpha);
}

void RPSportsLytPhysicalMenu::Exit() {}

void RPSportsLytPhysicalMenu::PlayCursor(VEC2 pos) {
    (void)pos;
    RPSndAudioMgr::GetInstance()->startSystemSe("RP_COMMON_SE_KEY_CURSOR_02");
}

extern "C" {
void fn_801CB574(void*, nw4r::lyt::Pane*);
void fn_801CB56C(void*, nw4r::lyt::Pane*);
void fn_801CE404(RPSportsLayoutButtonMgr*, int, void*);
extern const char* lbl_803C3408[][3];
void fn_8020EB6C(RPSportsPhysicalGraph*, RPSysKokeshiIcon*);
void fn_801CE228(RPSportsLayoutButtonMgr*, RPSysLayout*);
extern const char* lbl_803C3438[];
}

void RPSportsLytPhysicalMenu::Reset(RPGrpScreen* s) {
    selection = 0;
    unk6C = 0;
    last = 0;
    alpha = 0;
    ResetButtons(mainLayout);
    usingKeys = false;
    active = true;
    frameCursor.Reset();
    target = NULL;
    state = 2;
    unk72 = false;
    window = RPSysSystemWinMgr::GetInstance();
    graph->BindLayout(mainLayout);
    graph->Bind(s, unk334, text);
    screen = s;
    text->SetLayouts(mainLayout, secondary);
    text->Init();
    text->SetName(icon->GetName());
    fn_8020EB6C(graph, NULL);
    if (!graph->GetStatus())
        buttons[0]->state = 0;
    fn_801CE228(buttonMgr, mainLayout);
    frameCursor.SetVisible(false);
    prompt->Reset();
    prompt->Show();
    if (graph->IsHistoryEmpty()) {
        age[0] = mainLayout->findPane(lbl_803C3438[6]);
        age[0]->SetVisible(false);
        age[1] = mainLayout->findPane(lbl_803C3438[7]);
        age[1]->SetVisible(false);
        age[2] = mainLayout->findPane(lbl_803C3438[8]);
        age[2]->SetVisible(false);
    }
}

void RPSportsLytPhysicalMenu::ResetButtons(RPSysLayout* layout) {
    counter = 0;
    for (int i = 0; i < 2; ++i) {
        buttons[i]->unkB4 = false;
        buttons[i]->unkB5 = false;
        fn_801CB574(buttons[i], layout->findPane(lbl_803C3408[i][0]));
        fn_801CB56C(buttons[i], layout->findPane(lbl_803C3408[i][1]));
        fn_801CE404(buttonMgr, i, buttons[i]);
    }
    for (int i = 0; i < 2; ++i) {
        fn_801CB574(secondaryButtons[i], layout->findPane(lbl_803C3408[i + 2][0]));
        fn_801CE404(secondMgr, i, secondaryButtons[i]);
    }
    fn_801CE228(secondMgr, mainLayout);

    month[0] = layout->findPane(lbl_803C3438[0]);
    month[0]->SetVisible(true);
    month[1] = layout->findPane(lbl_803C3438[1]);
    month[1]->SetVisible(false);
    month[2] = layout->findPane(lbl_803C3438[2]);
    month[2]->SetVisible(false);
    graph->SetMonthPanes(month[0], month[1], month[2]);

    choices[0] = layout->findPane(lbl_803C3438[3]);
    choices[0]->SetVisible(false);
    choices[1] = layout->findPane(lbl_803C3438[4]);
    choices[1]->SetVisible(false);
    choices[2] = layout->findPane(lbl_803C3438[5]);
    choices[2]->SetVisible(true);
    hint = layout->findPane(lbl_803C3438[9]);
    hint->SetVisible(false);
    overlay = secondary->findPane(lbl_803C3438[10]);
    overlay->SetVisible(false);
}
