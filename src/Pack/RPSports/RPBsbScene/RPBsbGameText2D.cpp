#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGameText2D.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <cwchar>

// The layout utility is linked from the original object until its interface
// is recovered. Keep the external declarations local to this translation unit.
typedef RPUtlLayoutObjBase::Animation LayoutAnm;
extern "C" {
int fn_801BFD0C(const RPUtlObjBase*);
void fn_801BFD48(RPUtlObjBase*, u32, int);
void fn_801C40C4(LayoutAnm*);
void fn_801BFD20(RPUtlObjBase*);
void fn_801C41F0(LayoutAnm*);
void fn_801C4308(LayoutAnm*, const char*);
void fn_801C43D0(RPUtlLayoutObjBase*, int, RPSysLytTextBox*);
LayoutAnm* fn_801C43E4(RPUtlLayoutObjBase*, int, const char*, int);
void fn_801C446C(RPUtlLayoutObjBase*, int, int);
RPSysLytTextBox* fn_801C4528(RPUtlLayoutObjBase*, int);
LayoutAnm* fn_801C4538(RPUtlLayoutObjBase*, int);
int fn_801C45A0(RPUtlLayoutObjBase*);
void fn_801C45D4(RPUtlLayoutObjBase*, const char*, const char*);
}

inline void LayoutAnm::Bind(const char* name) {
    fn_801C4308(this, name);
}
inline void LayoutAnm::PlayForward() {
    fn_801C41F0(this);
}
inline void RPUtlLayoutObjBase::Allocate(int animations, int textBoxes) {
    fn_801C446C(this, animations, textBoxes);
}
inline void RPUtlLayoutObjBase::Load(const char* archive, const char* layout) {
    fn_801C45D4(this, archive, layout);
}
inline LayoutAnm*
RPUtlLayoutObjBase::CreateAnimation(int index, const char* name, int count) {
    return fn_801C43E4(this, index, name, count);
}
inline LayoutAnm* RPUtlLayoutObjBase::GetAnimation(int index) {
    return fn_801C4538(this, index);
}
inline RPSysLytTextBox* RPUtlLayoutObjBase::GetTextBox(int index) {
    return fn_801C4528(this, index);
}
inline void RPUtlLayoutObjBase::SetTextBox(int index,
                                           RPSysLytTextBox* pTextBox) {
    fn_801C43D0(this, index, pTextBox);
}

inline void LayoutAnm::Reset() {
    mpAnimation->reset();
}
inline void LayoutAnm::Stop() {
    mpAnimation->stop();
}
inline void LayoutAnm::Resume() {
    mpAnimation->play(-1);
}
inline bool LayoutAnm::IsFinished() const {
    return mpAnimation->isFinished();
}

RPBsbGameText2D* RPBsbGameText2D::spInstance;

namespace {
typedef RPBsbGameText2D::Entry Entry;
Entry sEntries[] = {
    Entry(1, 2, 0x5780, 0, 0.0f, 0.0f, false),
    Entry(2, 2, 0x5780, 1, 0.0f, 0.0f, false),
    Entry(3, 4, 0x578A, 0, 0.0f, 60.0f, false),
    Entry(4, 4, 0x578A, 1, 0.0f, 60.0f, false),
    Entry(5, 4, 0x578A, 2, 0.0f, 60.0f, false),
    Entry(6, 4, 0x578A, 3, 0.0f, 60.0f, false),
    Entry(7, 0, 0x5668, 0, 0.0f, 0.0f, false),
    Entry(8, 0, 0x5668, 1, 0.0f, 0.0f, true),
    Entry(9, 0, 0x5668, 2, 0.0f, 0.0f, true),
    Entry(10, 0, 0x5668, 3, 0.0f, 0.0f, true),
    Entry(11, 0, 0x5668, 4, 0.0f, 0.0f, false),
    Entry(12, 0, 0x5668, 5, 0.0f, 0.0f, false),
    Entry(13, 1, 0x565E, 0, 0.0f, 0.0f, false),
    Entry(14, 1, 0x565E, 1, 0.0f, 0.0f, false),
    Entry(15, 1, 0x565E, 2, 0.0f, 0.0f, false),
    Entry(16, 1, 0x565E, 3, 0.0f, 0.0f, false),
    Entry(17, 3, 0x5672, 0, 0.0f, 0.0f, true),
    Entry(18, 3, 0x5672, 1, 0.0f, 0.0f, true),
    Entry(19, 3, 0x5672, 2, 0.0f, 0.0f, false),
    Entry(20, 3, 0x5672, 3, 0.0f, 0.0f, false),
    Entry(21, 3, 0x5672, 4, 0.0f, 0.0f, false),
    Entry(0, 0, 0, 0, 0.0f, 0.0f, false),
};

inline const Entry* FindEntry(int id) {
    for (int i = 0; sEntries[i].id != 0; ++i) {
        if (id == sEntries[i].id) {
            return &sEntries[i];
        }
    }
    return NULL;
}

struct LayoutNames {
    char message[sizeof("sports_message.bmg")];
    char archive[sizeof("baseball.arc")];
    char layout[sizeof("bblGameText_00.brlyt")];
    char batting[sizeof("bblGameText_00_batting_00.brlan")];
    char pitching[sizeof("bblGameText_00_pitching_00.brlan")];
    char ball[sizeof("bblGameText_00_ball_00.brlan")];
    char game[sizeof("bblGameText_00_game00.brlan")];
    char advise[sizeof("bblGameText_00_advise_00.brlan")];
    char root[sizeof("RootPane")];
    char batting0[sizeof("T_batting_00")];
    char batting1[sizeof("T_batting_01")];
    char pitching0[sizeof("T_pitching_00")];
    char pitching1[sizeof("T_pitching_01")];
    char ball0[sizeof("T_ball_00")];
    char ball1[sizeof("T_ball_01")];
    char game0[sizeof("T_gameTex_00")];
    char game1[sizeof("T_gameTex_01")];
    char advise0[sizeof("T_advise_00")];
    char advise1[sizeof("T_advise_01")];
    char battingPane[sizeof("N_batting_00")];
    char pitchingPane[sizeof("N_pitching_00")];
    char ballPane[sizeof("N_ball_00")];
    char gamePane[sizeof("N_gameTex_00")];
    char advisePane[sizeof("N_advise_00")];
};
const LayoutNames sNames = {
    "sports_message.bmg",
    "baseball.arc",
    "bblGameText_00.brlyt",
    "bblGameText_00_batting_00.brlan",
    "bblGameText_00_pitching_00.brlan",
    "bblGameText_00_ball_00.brlan",
    "bblGameText_00_game00.brlan",
    "bblGameText_00_advise_00.brlan",
    "RootPane",
    "T_batting_00",
    "T_batting_01",
    "T_pitching_00",
    "T_pitching_01",
    "T_ball_00",
    "T_ball_01",
    "T_gameTex_00",
    "T_gameTex_01",
    "T_advise_00",
    "T_advise_01",
    "N_batting_00",
    "N_pitching_00",
    "N_ball_00",
    "N_gameTex_00",
    "N_advise_00",
};
const char* sMessage = sNames.message;
const char* sArchive = sNames.archive;
const char* sLayout = sNames.layout;
const char* sBatting = sNames.batting;
const char* sPitching = sNames.pitching;
const char* sBall = sNames.ball;
const char* sGame = sNames.game;
const char* sAdvise = sNames.advise;
f32 sFrameStep = 1.0f;
f32 sRaisedY = -90.0f;
} // namespace

inline RPBsbGameText2D::Label::Label()
    : mState(0), mFrame(0.0f), mHold(false), mpEntry(NULL), mpAnimation(NULL),
      mpMessage(NULL) {
    std::swprintf(mText, 30, L"no message");
}

RPBsbGameText2D::Label::~Label() {}

void RPBsbGameText2D::Label::Reset() {
    mState = 0;
    mFrame = 0.0f;
}

int RPBsbGameText2D::Label::Update() {
    mFrame += sFrameStep;
    switch (mState) {
    case 0:
        if (mFrame > mpEntry->delay) {
            mpAnimation->PlayForward();
            mFrame = 0.0f;
            ++mState;
        }
        break;
    case 1:
        if (mFrame > 30.0f) {
            fn_801C40C4(mpAnimation);
            mFrame = 0.0f;
            ++mState;
        }
        break;
    case 2:
        if (!mHold && mFrame > mpEntry->duration) {
            mpAnimation->Resume();
            ++mState;
        }
        break;
    case 3:
        if (mpAnimation->IsFinished()) {
            fn_801BFD20(this);
        }
        break;
    }
    return 1;
}

int RPBsbGameText2D::Label::VF_0x1C() {
    return 0;
}

void RPBsbGameText2D::Label::Stop() {
    fn_801BFD20(this);
}

inline RPBsbGameText2D::RPBsbGameText2D() : mpMessage(NULL), mUnk58(0) {
    for (int i = 0; i < LABEL_COUNT; ++i) {
        mpLabels[i] = NULL;
    }
}

void RPBsbGameText2D::CreateInstance() {
    spInstance = new RPBsbGameText2D();
}

void RPBsbGameText2D::DestroyInstance() {
    delete spInstance;
    spInstance = NULL;
}

RPBsbGameText2D::~RPBsbGameText2D() {}

void RPBsbGameText2D::VF_0xC() {
    Allocate(ANIMATION_COUNT, LABEL_COUNT);
    for (int i = 0; i < LABEL_COUNT; ++i) {
        mpLabels[i] = new Label();
    }
}

void RPBsbGameText2D::VF_0x10() {
    void* data = RPSysResourceManager::GetMessageResource(sMessage);
    mpMessage = new RPSysMessage(data);
    for (int i = 0; i < LABEL_COUNT; ++i) {
        mpLabels[i]->mpMessage = mpMessage;
    }
    Load(sArchive, sLayout);
    CreateAnimation(0, sBatting, -1);
    CreateAnimation(1, sPitching, -1);
    CreateAnimation(2, sBall, -1);
    CreateAnimation(3, sGame, -1);
    CreateAnimation(4, sAdvise, -1);
    BindTextBoxes();
}

void RPBsbGameText2D::Reset() {
    mpLayout->unbindAllAnmObj();
    GetAnimation(0)->Bind(sNames.battingPane);
    GetAnimation(1)->Bind(sNames.pitchingPane);
    GetAnimation(2)->Bind(sNames.ballPane);
    GetAnimation(3)->Bind(sNames.gamePane);
    GetAnimation(4)->Bind(sNames.advisePane);
    for (int i = 0; i < ANIMATION_COUNT; ++i) {
        GetAnimation(i)->Reset();
        GetAnimation(i)->Stop();
    }
}

RPSysMessage* RPBsbGameText2D::GetMessage() const {
    return mpMessage;
}

inline const wchar_t* RPBsbGameText2D::FindMessage(int id) const {
    const Entry* entry = FindEntry(id);
    const wchar_t* text = NULL;
    if (entry->group || entry->index) {
        text = mpMessage->GetMsg(entry->group, entry->index);
    }
    return text;
}

void RPBsbGameText2D::Show(int id, bool hold) {
    const Entry* entry = FindEntry(id);
    if (FindMessage(id)) {
        ShowEntry(entry, hold);
    }
}

bool RPBsbGameText2D::IsShowing(int id) const {
    for (int i = 0; i < LABEL_COUNT; ++i) {
        Label* label = mpLabels[i];
        if (fn_801BFD0C(label) && id == (label->mpEntry ? label->mpEntry->id : 0)) {
            return true;
        }
    }
    return false;
}

bool RPBsbGameText2D::IsShowing() const {
    for (int i = 0; i < LABEL_COUNT; ++i) {
        if (fn_801BFD0C(mpLabels[i])) {
            return true;
        }
    }
    return false;
}

int RPBsbGameText2D::Update() {
    return fn_801C45A0(this);
}

void RPBsbGameText2D::Stop() {
    for (int i = 0; i < LABEL_COUNT; ++i) {
        mpLabels[i]->Stop();
    }
    fn_801BFD20(this);
}

void RPBsbGameText2D::BindTextBoxes() {
    SetTextBox(0, mpLayout->findTextBox(sNames.batting0));
    SetTextBox(1, mpLayout->findTextBox(sNames.batting1));
    SetTextBox(2, mpLayout->findTextBox(sNames.pitching0));
    SetTextBox(3, mpLayout->findTextBox(sNames.pitching1));
    SetTextBox(4, mpLayout->findTextBox(sNames.ball0));
    SetTextBox(5, mpLayout->findTextBox(sNames.ball1));
    SetTextBox(6, mpLayout->findTextBox(sNames.game0));
    SetTextBox(7, mpLayout->findTextBox(sNames.game1));
    SetTextBox(8, mpLayout->findTextBox(sNames.advise0));
    SetTextBox(9, mpLayout->findTextBox(sNames.advise1));
}

void RPBsbGameText2D::SetText(const Entry* entry) {
    int index = 0;
    switch (entry->type) {
    case 0: index = 0; break;
    case 1: index = 2; break;
    case 2: index = 4; break;
    case 3: index = 6; break;
    case 4: index = 8; break;
    }
    GetTextBox(index)->setMessage(mpMessage, entry->group, entry->index, 0);
    GetTextBox(index + 1)->setMessage(mpMessage, entry->group, entry->index, 0);
}

void RPBsbGameText2D::ShowEntry(const Entry* entry, bool hold) {
    for (int i = 0; i < LABEL_COUNT; ++i) {
        Label* label = mpLabels[i];
        if (fn_801BFD0C(label)) {
            continue;
        }
        label->Reset();
        label->mpEntry = entry;
        LayoutAnm* animation = NULL;
        switch (entry->type) {
        case 0: animation = GetAnimation(0); break;
        case 1: animation = GetAnimation(1); break;
        case 2: animation = GetAnimation(2); break;
        case 3: animation = GetAnimation(3); break;
        case 4: animation = GetAnimation(4); break;
        }
        label->mpAnimation = animation;
        label->mHold = hold;
        SetText(entry);
        if (entry->raised) {
            nw4r::math::VEC3 pos(0.0f, sRaisedY, 0.0f);
            mpLayout->findPane(sNames.root)->SetTranslate(pos);
        } else {
            nw4r::math::VEC3 pos(0.0f, 0.0f, 0.0f);
            mpLayout->findPane(sNames.root)->SetTranslate(pos);
        }
        fn_801BFD48(label, 0x4000, 0);
        break;
    }
}
