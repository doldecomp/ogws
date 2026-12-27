#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBsbScene/RPBsbAvatar.h>
#include <Pack/RPSports/RPBsbScene/RPBsbLytPlayerInfo.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>

// The layout utility is linked from the original object until its interface
// is recovered. Keep the external declarations local to this translation unit.
typedef RPUtlLayoutObjBase::Animation LayoutAnm;
extern "C" {
void fn_801BFD20(RPUtlObjBase*);
void fn_801C41F0(LayoutAnm*);
void fn_801C42F0(LayoutAnm*, void*);
void fn_801C42FC(LayoutAnm*, void*);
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

inline bool LayoutAnm::IsFinished() const {
    return mpAnimation->isFinished();
}

extern "C" {
int fn_801BFD0C(const RPUtlObjBase*);
void fn_801BFD48(RPUtlObjBase*, u32, int);
int fn_8025E298(RPBsbAvatar*, int);
}

namespace {
// Batting order lies in the derived batter, beyond the base avatar fields.
struct PlayerInfo {
    u8 unk0[0xF6];
    bool isCpu;
    u8 unkF7[0x104 - 0xF7];
    int player;
    u8 unk108[0x4DC - 0x108];
    s32 battingOrder;
};

struct LayoutNames {
    char archive[sizeof("baseball.arc")];
    char layout[sizeof("pIBbl_00.brlyt")];
    char inAnm[sizeof("pIBbl_00_in_00.brlan")];
    char outAnm[sizeof("pIBbl_00_out_00.brlan")];
    char ledOn[sizeof("pIBbl_00_onLED_00.brlan")];
    char ledOff[sizeof("pIBbl_00_offLED_00.brlan")];
    char firstBatAnm[sizeof("pIBbl_00_pIFirstBat_00.brlan")];
    char batAnm[sizeof("pIBbl_00_pIBat_00.brlan")];
    char root[sizeof("N_pI_00")];
    char base[sizeof("W_base_00")];
    char firstBat[sizeof("N_firstBat_00")];
    char score[sizeof("N_score_00")];
    char led[sizeof("N_LED_00")];
    char led1[sizeof("P_P1LED_00")];
    char led2[sizeof("P_P2LED_00")];
    char led3[sizeof("P_P3LED_00")];
    char led4[sizeof("P_P4LED_00")];
    char order0[sizeof("T_nBatting_00")];
    char order1[sizeof("T_nBatting_01")];
    char playerName[sizeof("T_pName_00")];
    char score0[sizeof("T_score_00")];
    char score1[sizeof("T_score_01")];
    char score2[sizeof("T_score_02")];
    char playerColor[sizeof("P_playerColor_00")];
};

const LayoutNames sNames = {
    "baseball.arc",
    "pIBbl_00.brlyt",
    "pIBbl_00_in_00.brlan",
    "pIBbl_00_out_00.brlan",
    "pIBbl_00_onLED_00.brlan",
    "pIBbl_00_offLED_00.brlan",
    "pIBbl_00_pIFirstBat_00.brlan",
    "pIBbl_00_pIBat_00.brlan",
    "N_pI_00",
    "W_base_00",
    "N_firstBat_00",
    "N_score_00",
    "N_LED_00",
    "P_P1LED_00",
    "P_P2LED_00",
    "P_P3LED_00",
    "P_P4LED_00",
    "T_nBatting_00",
    "T_nBatting_01",
    "T_pName_00",
    "T_score_00",
    "T_score_01",
    "T_score_02",
    "P_playerColor_00",
};
const char* sArchive = sNames.archive;
const char* sLayout = sNames.layout;
const char* sInAnm = sNames.inAnm;
const char* sOutAnm = sNames.outAnm;
const char* sLedOn = sNames.ledOn;
const char* sLedOff = sNames.ledOff;
const char* sFirstBatAnm = sNames.firstBatAnm;
const char* sBatAnm = sNames.batAnm;
} // namespace

RPBsbLytPlayerInfo::RPBsbLytPlayerInfo()
    : mTime(0.0f), mState(0), mPlayer(0), mIsCpu(false), mFirstBat(true) {}

RPBsbLytPlayerInfo::~RPBsbLytPlayerInfo() {}

void RPBsbLytPlayerInfo::VF_0xC() {
    Allocate(6, 15);
}

void RPBsbLytPlayerInfo::VF_0x10() {
    Load(sArchive, sLayout);
    CreateAnimation(0, sInAnm, -1);
    CreateAnimation(1, sOutAnm, -1);
    CreateAnimation(2, sLedOn, -1);
    CreateAnimation(3, sLedOff, -1);
    CreateAnimation(4, sFirstBatAnm, -1);
    CreateAnimation(5, sBatAnm, -1);
    BindTextBoxes();
}

void RPBsbLytPlayerInfo::Reset() {
    mState = 0;
    mpLayout->unbindAllAnmObj();
    fn_801C45A0(this);
}

int RPBsbLytPlayerInfo::Update() {
    UpdateLEDs();
    switch (mState) {
    case 3:
        break;
    case 0:
        if (GetAnimation(0)->IsFinished()) {
            ++mState;
        }
        break;
    case 1:
        if (mTime < 0.0f) {
            fn_801BFD20(this);
            ++mState;
        }
        break;
    case 2:
        if (GetAnimation(1)->IsFinished()) {
            fn_801BFD20(this);
            ++mState;
        }
        break;
    }
    mTime -= 1.0f;
    return fn_801C45A0(this);
}

int RPBsbLytPlayerInfo::VF_0x1C() {
    return RPUtlLayoutObjBase::VF_0x1C();
}

void RPBsbLytPlayerInfo::Stop() {
    fn_801BFD20(this);
}

inline void RPBsbLytPlayerInfo::BindPane(int animation, int pane) {
    RPSysLytTextBox* target = GetTextBox(pane);
    fn_801C42FC(GetAnimation(animation), target);
}

void RPBsbLytPlayerInfo::Show(RPBsbAvatar* avatar, f32 duration) {
    Reset();
    mTime = duration;
    mState = 0;
    SetPlayer(avatar);
    mpLayout->unbindAllAnmObj();
    BindPane(0, 0);
    if (mFirstBat) {
        BindPane(4, 1);
        BindPane(4, 2);
        BindPane(4, 3);
        GetAnimation(4)->PlayForward();
    } else {
        BindPane(5, 1);
        BindPane(5, 2);
        BindPane(5, 3);
        GetAnimation(5)->PlayForward();
    }
    GetAnimation(0)->PlayForward();
    if (!fn_801BFD0C(this)) {
        fn_801BFD48(this, 0x4000, 0);
    }
}

void RPBsbLytPlayerInfo::SetPlayer(RPBsbAvatar* avatar) {
    static wchar_t buffer[8];
    const PlayerInfo* info = reinterpret_cast<const PlayerInfo*>(avatar);
    RPSysMessage* message = RPSportsBaseScene::GetInstance()->GetMessage();
    RPSysStringUtility::GetStringHalfSizeNumber(info->battingOrder, buffer, 8, false);
    GetTextBox(9)->setText(buffer, 0);
    GetTextBox(10)->setText(buffer, 0);
    GetTextBox(11)->setText(avatar->GetName(), 0);
    mFirstBat = true;
    for (int i = 0; i < 3; ++i) {
        int result = fn_8025E298(avatar, i);
        RPSysLytTextBox* box = GetTextBox(12 + i);
        if (result < 0) {
            box->setText(L"", 0);
        } else {
            box->setMessage(message, 0x56C2, result, 0);
            mFirstBat = false;
        }
    }
    mPlayer = info->player;
    if (info->isCpu) {
        mIsCpu = true;
        mpLayout->findPicture(sNames.playerColor)->applyCpuColor();
    } else {
        mIsCpu = false;
        mpLayout->findPicture(sNames.playerColor)->applyPlayerColor(mPlayer);
    }
}

void RPBsbLytPlayerInfo::UpdateLEDs() {
    if (mIsCpu) {
        GetTextBox(4)->SetVisible(false);
        return;
    }
    GetTextBox(4)->SetVisible(true);
    int channel = RPSportsPlayerMgr::GetInstance()->GetChannel(mPlayer);
    int led = EGG::CoreControllerMgr::instance()->getNthController(channel)->getChannelID();
    for (int i = 0; i < 4; ++i) {
        RPSysLytTextBox* pane = GetTextBox(5 + i);
        fn_801C42F0(GetAnimation(2), pane);
        pane = GetTextBox(5 + i);
        fn_801C42F0(GetAnimation(3), pane);
    }
    for (int i = 0; i < 4; ++i) {
        if (i == led) {
            BindPane(2, 5 + i);
        } else {
            BindPane(3, 5 + i);
        }
    }
}

void RPBsbLytPlayerInfo::BindTextBoxes() {
    SetTextBox(0, reinterpret_cast<RPSysLytTextBox*>(mpLayout->findPane(sNames.root)));
    SetTextBox(1, reinterpret_cast<RPSysLytTextBox*>(mpLayout->findPane(sNames.base)));
    SetTextBox(2, reinterpret_cast<RPSysLytTextBox*>(mpLayout->findPane(sNames.firstBat)));
    SetTextBox(3, reinterpret_cast<RPSysLytTextBox*>(mpLayout->findPane(sNames.score)));
    SetTextBox(4, reinterpret_cast<RPSysLytTextBox*>(mpLayout->findPane(sNames.led)));
    SetTextBox(5, reinterpret_cast<RPSysLytTextBox*>(mpLayout->findPane(sNames.led1)));
    SetTextBox(6, reinterpret_cast<RPSysLytTextBox*>(mpLayout->findPane(sNames.led2)));
    SetTextBox(7, reinterpret_cast<RPSysLytTextBox*>(mpLayout->findPane(sNames.led3)));
    SetTextBox(8, reinterpret_cast<RPSysLytTextBox*>(mpLayout->findPane(sNames.led4)));
    SetTextBox(9, mpLayout->findTextBox(sNames.order0));
    SetTextBox(10, mpLayout->findTextBox(sNames.order1));
    SetTextBox(11, mpLayout->findTextBox(sNames.playerName));
    SetTextBox(12, mpLayout->findTextBox(sNames.score0));
    SetTextBox(13, mpLayout->findTextBox(sNames.score1));
    SetTextBox(14, mpLayout->findTextBox(sNames.score2));
}
