#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsWipeText3D.h>
struct WipeModel {
    u8 unk0[8];
    u16 flags;
};
struct WipeState {
    RPSportsWipeText3D* owner;
    int current, next, last, previous;
    f32 frame, lastFrame;
    int flags;
    u32 unk20;
    s16 view;
    s8 mode;
    void SetState(int state) {
        last = previous = -1;
        frame = lastFrame = 0.0f;
        flags = 0;
        current = next = state;
    }
    void ResetState() {
        SetState(0);
        view = -1;
        mode = -1;
    }
    bool Active() const {
        return current == 1 || next == 1;
    }
};
class WipeTransition : public WipeState {
public:
    virtual ~WipeTransition();
};
class WipeEffect : public WipeTransition {
public:
    virtual ~WipeEffect();
    virtual void Reset();
    virtual void Update();
    virtual void Draw();
};
class WipeText : public WipeEffect {
public:
    virtual ~WipeText();
    RPGrpView* GetView() const {
        return view != -1 ? owner->views[view].view : NULL;
    }
    virtual void Reset();
    virtual void Update();
    virtual void UpdateVisibility();
    virtual f32 GetScale();
    virtual bool IsReady();
    WipeModel* model;
    f32 x, y;
    u8 unk38[8];
    u8 status;
    void ResetText() {
        ResetState();
        x = y = 0.0f;
        status = 0;
    }
    void Start(u8 slot, f32 px, f32 py) {
        view = slot;
        x = px;
        y = py;
        SetState(1);
    }
};
class WipeNumberEffect {
public:
    virtual ~WipeNumberEffect();
    virtual void Start();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void SetHidden(bool);
};
class WipeNumber : public WipeText {
public:
    virtual ~WipeNumber();
    virtual void Reset();
    virtual void Update();
    virtual void UpdateVisibility();
    virtual f32 GetScale();
    virtual bool IsReady();
    int phase;
    union {
        WipeModel** models;
        WipeNumberEffect* effect;
    };
};
class WipeLabel : public WipeText {
public:
    virtual ~WipeLabel();
    virtual void Reset();
    virtual void Update();
};
class WipeScore : public WipeText {
public:
    virtual ~WipeScore();
    virtual void Reset();
    virtual void Update();
    s8 changed;
    struct Score {
        int from, to;
    } values[2];
    f32 elapsed;
    int duration;
};

class WipeOverlay : public WipeEffect {
public:
    virtual ~WipeOverlay();
    virtual void Reset();
    virtual void Update();
    virtual void Draw();
    virtual void StartColor(s16 slot, u16 duration, const GXColor& color);
    virtual void StartMode(s16 slot, u8 mode);
    virtual bool IsReady();
    virtual bool Prepare(int) = 0;
    virtual void Finish(int) = 0;
    s16 duration;
    GXColor color;
    f32 progress;
    void ResetOverlay() {
        ResetState();
        duration = 0;
        GXColor white = {255, 255, 255, 255};
        color = white;
        progress = 0.0f;
    }
};
class WipeCapture : public WipeOverlay {
public:
    virtual ~WipeCapture();
    virtual void Reset();
    virtual void Draw();
    virtual bool Prepare(int);
    virtual void Finish(int);
    void* unk38;
    RPGrpScreen* screen;
};
class WipeFade : public WipeOverlay {
public:
    virtual ~WipeFade();
    virtual void Reset();
    virtual void Draw();
    virtual bool Prepare(int);
    virtual void Finish(int);
    WipeModel* models[2];
    u32 unk40;
    bool visible;
};
class WipeSplit : public WipeOverlay {
public:
    virtual ~WipeSplit();
    virtual void Reset();
    virtual void Draw();
    virtual bool Prepare(int);
    virtual void Finish(int);
    virtual bool IsSplit();
    WipeModel* model;
    u16 length;
    bool active;
    s8 viewNos[2];
    RPGrpCaptureTexture* textures[2];
    RPGrpScreen* splitScreens[2];
    RPGrpScreen* screens[2];
};

void WipeEffect::Draw() {}
WipeScore::~WipeScore() {}
WipeLabel::~WipeLabel() {}
WipeNumber::~WipeNumber() {}
bool WipeOverlay::IsReady() {
    return false;
}
WipeSplit::~WipeSplit() {}
void WipeFade::Finish(int) {}
WipeFade::~WipeFade() {}
void WipeCapture::Finish(int) {}
WipeCapture::~WipeCapture() {}
void WipeOverlay::Draw() {}

RPSportsWipeText3D::RPSportsWipeText3D(u8 id) {
    sport = id;
    unk02 = 0;
    capture = NULL;
    fade = NULL;
    split = NULL;
    score = NULL;
    unkAC = NULL;
    unkB4 = NULL;
    for (int i = 0; i < 3; ++i)
        views[i].Reset();
    for (int i = 0; i < 18; ++i)
        text[i] = NULL;
    for (int i = 0; i < 2; ++i)
        numbers[i] = NULL;
}
void RPSportsWipeText3D::Configure() {}
inline u8 RPSportsWipeText3D::FindView(u32 channel) {
    for (int i = 0; i < 3; ++i)
        if (views[i].channel == channel)
            return i;
    u8 slot = nextView;
    views[slot].channel = channel;
    nextView = (nextView + 1) % 3;
    return slot;
}
static const u16 sDurations[] = {30, 30};
void RPSportsWipeText3D::StartCapture(u32 channel, int type,
                                      const GXColor& color) {
    u8 slot = FindView(channel);
    capture->StartColor(slot, sDurations[type], color);
    views[slot].flags |= 1;
    views[slot].view->EnableCalc();
}
bool RPSportsWipeText3D::IsCaptureDone() const {
    return !capture->Active();
}
void RPSportsWipeText3D::StartFade(u32 channel, int mode) {
    u8 slot = FindView(channel);
    fade->StartMode(slot, mode);
    views[slot].flags |= 2;
    views[slot].view->EnableCalc();
}
bool RPSportsWipeText3D::IsFadeDone() const {
    return !fade->Active();
}
bool RPSportsWipeText3D::IsFadeActive() const {
    return fade->Active() && fade->visible;
}
void RPSportsWipeText3D::StartSplit() {
    for (int i = 0; i < 3; ++i)
        if (views[i].flags |= 4) {
            split->StartMode((u8)i, 1);
            return;
        }
}
bool WipeSplit::IsSplit() {
    return active;
}
void RPSportsWipeText3D::SetTextFlagA(int index) {
    text[index]->status |= 1;
}
void RPSportsWipeText3D::SetTextFlagB(int index) {
    text[index]->status |= 2;
}
bool RPSportsWipeText3D::IsTextDone(int index) const {
    return !text[index]->Active();
}
void RPSportsWipeText3D::ShowNumber(u32 channel, int index, int value, f32 x,
                                    f32 y) {
    u8 slot = FindView(channel);
    WipeNumber* number = numbers[index];
    number->model = number->models[(u16)value];
    number->Start(slot, x, y);
    views[slot].flags |= 16;
    views[slot].numberId = index;
    views[slot].view->EnableCalc();
}
bool RPSportsWipeText3D::IsNumberDone(int index) const {
    return !numbers[index]->Active();
}
void RPSportsWipeText3D::ShowScore(u32 channel, int* end, int* start,
                                   int duration, f32 x, f32 y) {
    u8 slot = FindView(channel);
    WipeScore* effect = score;
    effect->Start(slot, x, y);
    effect->changed = -1;
    for (int i = 0; i < 2; ++i) {
        effect->values[i].to = end[i];
        effect->values[i].from = start[i];
        if (start[i] != end[i])
            effect->changed = i;
    }
    effect->duration = duration;
    views[slot].flags |= 32;
    views[slot].view->EnableCalc();
}
void RPSportsWipeText3D::ClearScore() {
    score->duration = 0;
}

void WipeEffect::Reset() {
    ResetState();
}
void WipeEffect::Update() {
    lastFrame = frame;
    if (next != -1) {
        if (next != current) {
            last = current;
            current = next;
        }
        next = -1;
    }
    if (current != last) {
        previous = last;
        frame = lastFrame = 0.0f;
        flags = 0;
    } else
        frame += 1.0f;
    last = current;
}
void WipeOverlay::Reset() {
    ResetOverlay();
}
void WipeOverlay::StartColor(s16 slot, u16 time, const GXColor& tint) {
    current = next = -1;
    view = slot;
    mode = -1;
    duration = time;
    color = tint;
    SetState(1);
}
void WipeOverlay::StartMode(s16 slot, u8 type) {
    view = slot;
    mode = type;
    duration = -1;
    SetState(1);
}
void WipeCapture::Reset() {
    ResetOverlay();
}
bool WipeCapture::Prepare(int) {
    screen->CopyFromAnother(*owner->views[view].screen);
    return false;
}
void WipeFade::Reset() {
    ResetOverlay();
    visible = false;
}
void WipeFade::Draw() {
    if (current != 1)
        return;
    if (RPGrpRenderer::sRenderPass != RPGrpRenderer::RENDERPASS_SYSDRAW)
        return;
    WipeModel* model = models[mode];
    if (!(model->flags & 2))
        return;
    bool show = view >= 0
                    ? owner->views[view].viewNo == RPGrpRenderer::sCurrentViewNo
                    : false;
    if (show)
        model->flags |= 1;
    else
        model->flags &= ~1;
}
WipeOverlay::~WipeOverlay() {}
void WipeSplit::Reset() {
    ResetOverlay();
    active = false;
    for (int i = 0; i < 2; ++i)
        if (screens[i]) {
            RPGrpRenderer::GetCurrent()
                ->GetView((u8)viewNos[i])
                ->AttachScreen(screens[i]);
            screens[i] = NULL;
            viewNos[i] = -1;
        }
}
extern "C" void fn_801F3780(WipeSplit*);
void WipeSplit::Finish(int state) {
    if (state == 0 && mode == 1)
        active = false;
    if (active)
        fn_801F3780(this);
}
void WipeText::Reset() {
    ResetText();
}
bool WipeText::IsReady() {
    return false;
}
void WipeText::UpdateVisibility() {
    WipeModel* target = model;
    if (model && model->flags & 2) {
        bool show = GetView() && RPGrpRenderer::GetCurrentView() == GetView();
        if (show)
            target->flags |= 1;
        else
            target->flags &= ~1;
    }
}
void WipeNumber::Reset() {
    ResetText();
}
bool WipeNumber::IsReady() {
    return phase == 3;
}
void WipeLabel::Reset() {
    ResetText();
}
void WipeLabel::Update() {
    WipeText::Update();
}
WipeTransition::~WipeTransition() {}
WipeEffect::~WipeEffect() {}
WipeText::~WipeText() {}
void WipeScore::Reset() {
    flags = 0;
    ResetText();
    duration = 0;
    elapsed = 0.0f;
}

extern const f32 lbl_804C2050;
f32 WipeText::GetScale() {
    f32 base = 22.0f;
    f32 minScale = EGG::Screen::GetTVMode() == EGG::Screen::TV_MODE_WIDE
                       ? 0.625f : 0.25f;
    u16 width = EGG::Screen::GetSizeXMax();
    f32 ratio = static_cast<f32>(GetView()->GetScreen()->GetWidth()) / width;
    return base * (minScale * (lbl_804C2050 - ratio) + lbl_804C2050 * ratio);
}

f32 WipeNumber::GetScale() {
    return lbl_804C2050 * WipeText::GetScale();
}

void WipeNumber::UpdateVisibility() {
    WipeText::UpdateVisibility();
    if (current == 1 && phase == 0) {
        bool show = GetView() && RPGrpRenderer::GetCurrentView() == GetView();
        effect->SetHidden(!show);
    }
}

void WipeSplit::Draw() {
    if (current == 0 && !active) return;
    if (RPGrpRenderer::sRenderPass == RPGrpRenderer::RENDERPASS_SYSDRAW) {
        bool show = view >= 0
                        ? owner->views[view].viewNo == RPGrpRenderer::sCurrentViewNo
                        : false;
        WipeModel* target = model;
        if (show) {
            target->flags |= 1;
        } else {
            target->flags &= ~1;
        }
    } else if (RPGrpRenderer::sRenderPass == RPGrpRenderer::RENDERPASS_DRAW) {
        for (int i = 0; i < 2; i++) {
            if (RPGrpRenderer::sCurrentViewNo == viewNos[i]) {
                textures[i]->Capture(-1);
            }
        }
    }
}

void WipeOverlay::Update() {
    WipeEffect::Update();
    int time = static_cast<int>(frame);
    switch (current) {
    case 0:
        if (time == 0) progress = 0.0f;
        Finish(time);
        break;
    case 1:
        if (duration > 0) {
            progress = static_cast<f32>(time) / duration;
        }
        if (Prepare(time) || (duration >= 0 && duration <= time)) next = 0;
        break;
    }
}

void RPSportsWipeText3D::CreateViews(u32 first, u32 second, u32 third) {
    views[0].viewNo = first;
    views[1].viewNo = second;
    views[2].viewNo = third;
    if (first < second && first < third) {
        unk02 = first;
    } else if (second < first && second < third) {
        unk02 = second;
    } else {
        unk02 = third;
    }
    RPGrpModelManager::GetCurrent()->CreateScene(7, 0, 3, NULL, NULL);
    for (int i = 0; i < 3; ++i) {
        views[i].channel = 0;
        views[i].camera = new RPGrpCamera();
        views[i].screen = new RPGrpScreen();
        RPGrpRenderer::GetCurrent()->CreateView3D(views[i].viewNo, views[i].camera, views[i].screen);
        views[i].view = RPGrpRenderer::GetCurrent()->GetView(views[i].viewNo);
        views[i].view->SetDrawScene(7);
        views[i].view->EnableFillBufferTexture();
        views[i].flags = 0;
    }
}


void RPSportsWipeText3D::ShowText(u32 channel, int index, int sound, f32 x, f32 y) {
    u8 slot = FindView(channel);
    text[index]->Start(slot, x, y);
    views[slot].flags |= 8;
    views[slot].textId = index;
    views[slot].view->EnableCalc();
    if (sound && (sport == 1 || sport == 0 || sport == 3)) {
        switch (index) {
        case 0:
            RPSndAudioMgr::GetInstance()->startSystemSe("FANFARE_GameSet_Win");
            break;
        case 1:
            RPSndAudioMgr::GetInstance()->startSystemSe("FANFARE_GameSet_Lose");
            break;
        case 2:
            RPSndAudioMgr::GetInstance()->startSystemSe("FANFARE_GameSet_Tie");
            break;
        }
    }
}

void RPSportsWipeText3D::BeginSplit(u32 channel, int first, int second) {
    u8 slot = FindView(channel);
    split->StartMode(slot, 0);
    WipeSplit* effect = split;
    effect->viewNos[0] = first;
    effect->viewNos[1] = second;
    for (int i = 0; i < 2; ++i) {
        effect->screens[i] = RPGrpRenderer::GetCurrent()
            ->GetView((u8)effect->viewNos[i])->AttachScreen(effect->splitScreens[i]);
        effect->splitScreens[i]->SetFovy(effect->screens[i]->GetFovy());
        effect->splitScreens[i]->SetNearZ(effect->screens[i]->GetNearZ());
        effect->splitScreens[i]->SetFarZ(effect->screens[i]->GetFarZ());
    }
    views[slot].flags |= 4;
    views[slot].view->EnableCalc();
}
