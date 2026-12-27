#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBsbScene/RPBsbLytHomerun.h>
#include <cstdio>

// The layout utility is linked from the original object until its interface
// is recovered. Keep the external declarations local to this translation unit.
typedef RPUtlLayoutObjBase::Animation LayoutAnm;
extern "C" {
void fn_801BFD20(RPUtlObjBase*);
void fn_801C41F0(LayoutAnm*);
void fn_801C42A4(LayoutAnm*, void*);
void fn_801C43D0(RPUtlLayoutObjBase*, int, RPSysLytTextBox*);
LayoutAnm* fn_801C43E4(RPUtlLayoutObjBase*, int, const char*, int);
void fn_801C446C(RPUtlLayoutObjBase*, int, int);
RPSysLytTextBox* fn_801C4528(RPUtlLayoutObjBase*, int);
LayoutAnm* fn_801C4538(RPUtlLayoutObjBase*, int);
int fn_801C45A0(RPUtlLayoutObjBase*);
void fn_801C45D4(RPUtlLayoutObjBase*, const char*, const char*);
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
inline void LayoutAnm::HoldFirstFrame() {
    mpAnimation->setRate(0.0f);
    mpAnimation->play();
}

namespace {
struct LayoutNames {
    char archive[sizeof("baseball.arc")];
    char layout[sizeof("bblHomerun_00.brlyt")];
    char hit[sizeof("bblHomerun_00_hit_00.brlan")];
    char bigHit[sizeof("bblHomerun_00_bigHit_00.brlan")];
    char offBall[sizeof("bblHomerun_00_offBall_00.brlan")];
    char threeOn[3][sizeof("P_3ballOn_00")];
    char threeHit[3][sizeof("P_3ballHit_00")];
    char tenOn[10][sizeof("P_10ballOn_00")];
    char tenHit[10][sizeof("P_10ballHit_00")];
    char threeWindow[sizeof("N_3ballWindow_00")];
    char tenWindow[sizeof("N_10ballWindow_00")];
    char hitPane[sizeof("P_hit_%02d")];
    char onPane[sizeof("P_on_%02d")];
};

const LayoutNames sNames = {
    "baseball.arc",
    "bblHomerun_00.brlyt",
    "bblHomerun_00_hit_00.brlan",
    "bblHomerun_00_bigHit_00.brlan",
    "bblHomerun_00_offBall_00.brlan",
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
    "P_hit_%02d",
    "P_on_%02d",
};

const char* sArchive = sNames.archive;
const char* sLayout = sNames.layout;
const char* sHit = sNames.hit;
const char* sBigHit = sNames.bigHit;
const char* sOffBall = sNames.offBall;
} // namespace

RPBsbLytHomerun::RPBsbLytHomerun() : mUnk2C(0.0f) {}
RPBsbLytHomerun::~RPBsbLytHomerun() {}

void RPBsbLytHomerun::VF_0xC() {
    Allocate(3 * BALL_COUNT, 2 * BALL_COUNT);
}

void RPBsbLytHomerun::VF_0x10() {
    Load(sArchive, sLayout);
    for (int i = 0; i < BALL_COUNT; ++i) {
        CreateAnimation(i, sHit, -1);
        CreateAnimation(i + BALL_COUNT, sBigHit, -1);
        CreateAnimation(i + 2 * BALL_COUNT, sOffBall, -1);
    }
    BindTextBoxes();
}

// Keep the loop index separate from the constants in the inlined frame resets.
#pragma push
#pragma opt_propagation off
void RPBsbLytHomerun::Reset() {
    mpLayout->unbindAllAnmObj();
    for (int i = 0; i < BALL_COUNT; ++i) {
        GetAnimation(i)->Reset();
        GetAnimation(i + BALL_COUNT)->Reset();
        GetAnimation(i + 2 * BALL_COUNT)->Reset();
        LayoutAnm* off = GetAnimation(i + 2 * BALL_COUNT);
        fn_801C42A4(off, GetTextBox(i + BALL_COUNT));
        off->HoldFirstFrame();
    }
    fn_801C45A0(this);
}

#pragma pop

int RPBsbLytHomerun::Update() {
    return fn_801C45A0(this);
}

void RPBsbLytHomerun::Stop() {
    fn_801BFD20(this);
}

void RPBsbLytHomerun::Show() {
    mpLayout->startDynAnmIn(0);
}

void RPBsbLytHomerun::Hide() {
    mpLayout->startDynAnmOut(0);
}

void RPBsbLytHomerun::HideBall(int index) {
    GetAnimation(index + 2 * BALL_COUNT)->PlayForward();
}

void RPBsbLytHomerun::PlayHit(int index) {
    LayoutAnm* hit = GetAnimation(index);
    fn_801C42A4(hit, GetTextBox(index));
    hit->PlayForward();
}

void RPBsbLytHomerun::PlayBigHit(int index) {
    LayoutAnm* hit = GetAnimation(index + BALL_COUNT);
    fn_801C42A4(hit, GetTextBox(index));
    hit->PlayForward();
}

void RPBsbLytHomerun::BindTextBoxes() {
    char name[64];
    for (int i = 0; i < BALL_COUNT; ++i) {
        sprintf(name, sNames.hitPane, i);
        SetTextBox(i, reinterpret_cast<RPSysLytTextBox*>(mpLayout->findPane(name)));
        sprintf(name, sNames.onPane, i);
        SetTextBox(i + BALL_COUNT,
                   reinterpret_cast<RPSysLytTextBox*>(mpLayout->findPane(name)));
    }
}
