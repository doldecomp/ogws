#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBsbScene/RPBsbBatting2D.h>

// The layout utility is linked from the original object until its interface
// is recovered. Keep the external declarations local to this translation unit.
typedef RPUtlLayoutObjBase::Animation LayoutAnm;
extern "C" {
void fn_801BFD20(RPUtlObjBase*);
void fn_801C4188(LayoutAnm*);
void fn_801C41F0(LayoutAnm*);
void fn_801C4248(LayoutAnm*);
void fn_801C42F0(LayoutAnm*, void*);
void fn_801C42FC(LayoutAnm*, void*);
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
inline void LayoutAnm::PlayReverse() {
    fn_801C4188(this);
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

class RPBsbGameText2D {
public:
    static RPBsbGameText2D* spInstance;
    RPSysMessage* GetMessage() const;
};

namespace {
struct LayoutNames {
    char archive[sizeof("baseball.arc")];
    char layout[sizeof("bblBatting_00.brlyt")];
    char countDown[sizeof("bblBatting_00_countDown_00.brlan")];
    char hit[sizeof("bblBatting_00_hit_00.brlan")];
    char inOutHit[sizeof("bblBatting_00_inoutHit_00.brlan")];
    char inOutCombo[sizeof("bblBatting_00_inoutCombo_00.brlan")];
    char combo[sizeof("bblBatting_00_Combo_00.brlan")];
    char threeOn[3][sizeof("P_3ballOn_00")];
    char threeHit[3][sizeof("P_3ballHit_00")];
    char tenOn[10][sizeof("P_10ballOn_00")];
    char tenHit[10][sizeof("P_10ballHit_00")];
    char threeWindow[sizeof("N_3ballWindow_00")];
    char tenWindow[sizeof("N_10ballWindow_00")];
    char remaining[sizeof("T_rest_01")];
    char hits[sizeof("T_hit_01")];
    char hitPane[sizeof("N_hit_00")];
    char comboMark[sizeof("N_comboMark_00")];
    char hitCount[sizeof("N_hitCount_00")];
    char comboText[2][sizeof("T_hitCount_00")];
    char remainingLabel[sizeof("T_rest_00")];
    char hitsLabel[sizeof("T_hit_00")];
    char hitUnit[2][sizeof("T_hitM_01")];
};

const LayoutNames sNames = {
    "baseball.arc",
    "bblBatting_00.brlyt",
    "bblBatting_00_countDown_00.brlan",
    "bblBatting_00_hit_00.brlan",
    "bblBatting_00_inoutHit_00.brlan",
    "bblBatting_00_inoutCombo_00.brlan",
    "bblBatting_00_Combo_00.brlan",
    {
        "P_3ballOn_00",
        "P_3ballOn_01",
        "P_3ballOn_02",
    },
    {
        "P_3ballHit_00",
        "P_3ballHit_01",
        "P_3ballHit_02",
    },
    {
        "P_10ballOn_00",
        "P_10ballOn_01",
        "P_10ballOn_02",
        "P_10ballOn_03",
        "P_10ballOn_04",
        "P_10ballOn_05",
        "P_10ballOn_06",
        "P_10ballOn_07",
        "P_10ballOn_08",
        "P_10ballOn_09",
    },
    {
        "P_10ballHit_00",
        "P_10ballHit_01",
        "P_10ballHit_02",
        "P_10ballHit_03",
        "P_10ballHit_04",
        "P_10ballHit_05",
        "P_10ballHit_06",
        "P_10ballHit_07",
        "P_10ballHit_08",
        "P_10ballHit_09",
    },
    "N_3ballWindow_00",
    "N_10ballWindow_00",
    "T_rest_01",
    "T_hit_01",
    "N_hit_00",
    "N_comboMark_00",
    "N_hitCount_00",
    {
        "T_hitCount_00",
        "T_hitCount_01",
    },
    "T_rest_00",
    "T_hit_00",
    {
        "T_hitM_01",
        "T_hitM_00",
    },
};
const char* sArchive = sNames.archive;
const char* sLayout = sNames.layout;
const char* sCountDown = sNames.countDown;
const char* sHit = sNames.hit;
const char* sInOutHit = sNames.inOutHit;
const char* sInOutCombo = sNames.inOutCombo;
const char* sCombo = sNames.combo;
} // namespace

inline void LayoutAnm::Reset() {
    mpAnimation->reset();
}

inline bool LayoutAnm::IsFinished() const {
    return mpAnimation->isFinished();
}

RPBsbBatting2D::RPBsbBatting2D()
    : mpRemaining(NULL), mpHits(NULL), mpCombo(NULL), mFrame(0.0f) {}

RPBsbBatting2D::~RPBsbBatting2D() {}

void RPBsbBatting2D::VF_0xC() {
    Allocate(5, 9);
    mpRemaining = new Counter();
    mpHits = new Counter();
    mpCombo = new Combo();
}

void RPBsbBatting2D::VF_0x10() {
    Load(sArchive, sLayout);
    CreateAnimation(0, sCountDown, -1)->Bind(sNames.remaining);
    CreateAnimation(1, sHit, -1)->Bind(sNames.hits);
    CreateAnimation(2, sInOutHit, -1)->Bind(sNames.hitPane);
    CreateAnimation(3, sInOutCombo, -1);
    CreateAnimation(4, sCombo, -1);
    BindTextBoxes();

    mpCombo->intro = GetAnimation(3);
    mpCombo->loop = GetAnimation(4);
    mpCombo->mark = GetTextBox(5);
    mpCombo->count = GetTextBox(6);
    mpRemaining->animation = GetAnimation(0);
    mpRemaining->pane = GetTextBox(0);
    mpRemaining->owner = this;
    mpRemaining->type = 0;
    mpHits->animation = GetAnimation(1);
    mpHits->pane = GetTextBox(2);
    mpHits->owner = this;
    mpHits->type = 1;
}

void RPBsbBatting2D::Reset() {
    GetAnimation(0)->Reset();
    GetAnimation(1)->Reset();
    GetAnimation(2)->Reset();
    RPSysMessage* message = RPBsbGameText2D::spInstance->GetMessage();
    mpLayout->findTextBox(sNames.remainingLabel)->setMessage(message, 0x5848, 0, 0);
    mpLayout->findTextBox(sNames.hitsLabel)->setMessage(message, 0x5852, 0, 0);
    mpLayout->findTextBox(sNames.hitUnit[0])->setMessage(message, 0x5854, 0, 0);
    mpLayout->findTextBox(sNames.hitUnit[1])->setMessage(message, 0x5854, 0, 0);
    fn_801C45A0(this);
}

int RPBsbBatting2D::Update() {
    return fn_801C45A0(this);
}

void RPBsbBatting2D::Stop() {
    fn_801BFD20(this);
}

void RPBsbBatting2D::Show() {
    mpLayout->startDynAnmIn(0);
}

void RPBsbBatting2D::Hide() {
    mpLayout->startDynAnmOut(0);
}

void RPBsbBatting2D::AnimateRemaining(s32 value) {
    mpRemaining->Show(value);
}

void RPBsbBatting2D::AnimateHits(s32 value) {
    mpHits->Show(value);
}

void RPBsbBatting2D::ShowHits() {
    GetAnimation(2)->PlayForward();
    fn_801C42F0(GetAnimation(4), GetTextBox(5));
    fn_801C42F0(GetAnimation(3), GetTextBox(5));
    fn_801C42F0(GetAnimation(3), GetTextBox(6));
}

void RPBsbBatting2D::HideHits() {
    GetAnimation(2)->PlayReverse();
}

void RPBsbBatting2D::SetCombo(s32 value) {
    mpCombo->Show();
    wchar_t buffer[32];
    RPSysStringUtility::GetStringHalfSizeNumber(value, buffer, 32, false);
    GetTextBox(7)->setText(buffer, 0);
    GetTextBox(8)->setText(buffer, 0);
}

void RPBsbBatting2D::SetRemaining(s32 value) {
    wchar_t buffer[32];
    RPBsbGameText2D::spInstance->GetMessage();
    RPSysStringUtility::GetStringFullSizeNumber(value, buffer, 32, false);
    GetTextBox(0)->setText(buffer, 0);
}

void RPBsbBatting2D::SetHits(s32 value) {
    wchar_t buffer[32];
    RPBsbGameText2D::spInstance->GetMessage();
    RPSysStringUtility::GetStringFullSizeNumber(value, buffer, 32, false);
    GetTextBox(2)->setText(buffer, 0);
}

void RPBsbBatting2D::BindTextBoxes() {
    SetTextBox(0, mpLayout->findTextBox(sNames.remaining));
    SetTextBox(2, mpLayout->findTextBox(sNames.hits));
    SetTextBox(4, reinterpret_cast<RPSysLytTextBox*>(mpLayout->findPane(sNames.hitPane)));
    SetTextBox(5, reinterpret_cast<RPSysLytTextBox*>(mpLayout->findPane(sNames.comboMark)));
    SetTextBox(6, reinterpret_cast<RPSysLytTextBox*>(mpLayout->findPane(sNames.hitCount)));
    SetTextBox(7, mpLayout->findTextBox(sNames.comboText[0]));
    SetTextBox(8, mpLayout->findTextBox(sNames.comboText[1]));
}

RPBsbBatting2D::Counter::~Counter() {}

inline void SetCounterText(RPBsbBatting2D* layout, s32 count, int kind) {
    switch (kind) {
    case 0: layout->SetRemaining(count); break;
    case 1: layout->SetHits(count); break;
    }
}

int RPBsbBatting2D::Counter::Update() {
    switch (state) {
    case 2: break;
    case 0:
        animation->PlayForward();
        frame = 0.0f;
        ++state;
        break;
    case 1:
        if (frame >= 10.0f) {
            SetCounterText(owner, value, type);
            fn_801BFD20(this);
            ++state;
        }
        break;
    }
    frame += 1.0f;
    return 0;
}

RPBsbBatting2D::Combo::~Combo() {}

int RPBsbBatting2D::Combo::Update() {
    switch (state) {
    case 2: break;
    case 0:
        fn_801C42F0(loop, mark);
        fn_801C42F0(intro, mark);
        fn_801C42F0(intro, count);
        fn_801C42FC(intro, mark);
        fn_801C42FC(intro, count);
        intro->PlayForward();
        ++state;
        break;
    case 1:
        if (intro->IsFinished()) {
            fn_801C42F0(intro, mark);
            fn_801C42FC(loop, mark);
            fn_801C4248(loop);
            fn_801BFD20(this);
            ++state;
        }
        break;
    }
    return 0;
}
