#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsAlphaCtrl.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLayoutUtility.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytAButton.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytPhysicalResult.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPhysicalText.h>

using nw4r::math::VEC2;
struct PhysicalGraph {
    void Bind(RPGrpScreen* s, void* resource, RPSportsPhysicalText* labels) {
        screen = s;
        unk1970 = resource;
        text = labels;
    }
    u8 data[0x1970];
    void* unk1970;
    RPGrpScreen* screen;
    RPSportsPhysicalText* text;
    u8 rest[0x19f8 - 0x197c];
};
extern "C" {
int fn_801CE28C(RPSportsLayoutButtonMgr*, VEC2, RPSysLayout*);
void fn_8020D6E0(PhysicalGraph*, u8);
void fn_8020D0EC(PhysicalGraph*, u8);
void fn_8020BC40(PhysicalGraph*, u8);
void fn_8021431C(void*);
void fn_802143E8();
extern void* lbl_804BF760;
PhysicalGraph* fn_8020F530(PhysicalGraph*, int);
void fn_8021442C();
}

void RPSportsLytPhysicalResult::Configure() {
    accessor = RPSysLytResAccessor::create(NULL);
    text = new RPSportsPhysicalText;
    PhysicalGraph* storage = new PhysicalGraph;
    if (storage)
        storage = fn_8020F530(storage, 1);
    graph = storage;
    prompt = new RPSportsLytAButton;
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
    fn_8021442C();
}

extern "C" {
void fn_8020F96C(RPSportsLytPhysicalResult*, RPSysLayout*);
void fn_8020F030(PhysicalGraph*, RPSysLayout*);
void fn_801CB504(void*, bool);
void fn_8020EB6C(PhysicalGraph*, RPSysKokeshiIcon*);
}

void RPSportsLytPhysicalResult::Reset(RPGrpScreen* s) {
    selection = 0;
    unk6C = 0;
    last = 0;
    fn_8020F96C(this, mainLayout);
    usingKeys = false;
    active = true;
    frameCursor.Reset();
    target = NULL;
    state = 2;
    unk72 = false;
    window = RPSysSystemWinMgr::GetInstance();
    fn_8020F030(graph, mainLayout);
    graph->Bind(s, unk330, text);
    screen = s;
    text->SetLayouts(mainLayout, secondary);
    text->Init();
    text->SetButton();
    text->SetName(icon->GetName());
    prompt->Reset();
    alpha = 0;
    fn_801CB504(widgets[0], 0);
    fn_801CB504(widgets[5], 0);
    fn_801CB504(widgets[4], 0);
    fn_8020EB6C(graph, icon);
}

static inline EGG::Vector2f NormalizeCursor(VEC2 point) {
    EGG::Vector2f value;
    RPSportsLayoutUtility::NormalizePosition(&value, point);
    return value;
}

bool RPSportsLytPhysicalResult::UpdateCursor() {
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

int RPSportsLytPhysicalResult::HitTest(VEC2 pos) {
    return fn_801CE28C(buttonMgr, pos, mainLayout);
}

int RPSportsLytPhysicalResult::Navigate(int fallback) {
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

void RPSportsLytPhysicalResult::Begin() {
    counter = 0;
    state = 2;
    frames = anm[0]->getLength();
    anm[0]->play();
    anm[1]->play();
    overlay->SetVisible(false);
    fade->SetFadeInFrames(frames + 2);
    fade->SetMode(RPSportsAlphaCtrl::Mode_FadeIn);
}

bool RPSportsLytPhysicalResult::IsReady() const {
    return state == 3;
}

int RPSportsLytPhysicalResult::GetMessage(int i) {
    int id = 0x136;
    switch (i) {
    case 0:
        id = 0x226;
        break;
    case 1:
        id = 0x32F;
        break;
    }
    return id + 40;
}

void RPSportsLytPhysicalResult::Draw() {
    mainLayout->draw();
    frameCursor.Draw();
    prompt->Draw();
    GXColor color;
    color.r = 255;
    color.g = 255;
    color.b = 255;
    color.a = alpha;
    RPSysLayout::drawKokeshiIcon(screen, iconPane, icon, color);
    iconPane->SetAlpha(alpha);
}

void RPSportsLytPhysicalResult::DrawSecondary() {
    secondary->draw();
}

void RPSportsLytPhysicalResult::DrawGraph() {
    fn_8020D6E0(graph, (u8)alpha);
}

void RPSportsLytPhysicalResult::DrawDetails() {
    fn_8020D0EC(graph, (u8)alpha);
    fn_8020BC40(graph, (u8)alpha);
}

void RPSportsLytPhysicalResult::Exit() {
    fn_8021431C(lbl_804BF760);
    fn_802143E8();
}

void RPSportsLytPhysicalResult::PlayCursor(VEC2 pos) {
    (void)pos;
    RPSndAudioMgr::GetInstance()->startSystemSe("RP_COMMON_SE_KEY_CURSOR_02");
}
