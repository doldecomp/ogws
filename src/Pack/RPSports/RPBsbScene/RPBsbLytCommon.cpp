#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBsbScene/RPBsbLytCommon.h>

// The layout utility is linked from the original object until its interface
// is recovered. Keep the external declarations local to this translation unit.
typedef RPUtlLayoutObjBase::Animation LayoutAnm;
extern "C" {
void fn_801BFD20(RPUtlObjBase*);
void fn_801C4188(LayoutAnm*);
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
    char layout[sizeof("bblCommon_00.brlyt")];
    char speedAnimation[sizeof("bblCommon_00_inoutSpeed_00.brlan")];
    char feetAnimation[sizeof("bblCommon_00_inoutFeet_00.brlan")];
    char feet[2][sizeof("T_feet_00")];
    char feetScore[2][sizeof("T_feetScore_00")];
    char ballName[2][sizeof("T_ballName_00")];
    char ballSpeed[2][sizeof("T_ballSpeed_00")];
    char mph[2][sizeof("T_mph_00")];
    char speedPane[sizeof("N_ballSpeed_00")];
    char feetPane[sizeof("N_feet_00")];
};

const LayoutNames sNames = {
    "baseball.arc",
    "bblCommon_00.brlyt",
    "bblCommon_00_inoutSpeed_00.brlan",
    "bblCommon_00_inoutFeet_00.brlan",
    {"T_feet_00", "T_feet_01"},
    {"T_feetScore_00", "T_feetScore_01"},
    {"T_ballName_00", "T_ballName_01"},
    {"T_ballSpeed_00", "T_ballSpeed_01"},
    {"T_mph_00", "T_mph_01"},
    "N_ballSpeed_00",
    "N_feet_00",
};
const char* sArchive = sNames.archive;
const char* sLayout = sNames.layout;
const char* sSpeedAnimation = sNames.speedAnimation;
const char* sFeetAnimation = sNames.feetAnimation;
} // namespace

inline void RPUtlLayoutObjBase::Animation::Reset() {
    mpAnimation->reset();
}

RPBsbLytCommon::RPBsbLytCommon() : mUnk2C(0.0f) {}
RPBsbLytCommon::~RPBsbLytCommon() {}

void RPBsbLytCommon::VF_0xC() {
    Allocate(2, 10);
}

void RPBsbLytCommon::VF_0x10() {
    Load(sArchive, sLayout);
    CreateAnimation(0, sSpeedAnimation, -1)->Bind(sNames.speedPane);
    CreateAnimation(1, sFeetAnimation, -1)->Bind(sNames.feetPane);
    BindTextBoxes();
}

void RPBsbLytCommon::Reset() {
    GetAnimation(0)->Reset();
    GetAnimation(1)->Reset();
    fn_801C45A0(this);
}

int RPBsbLytCommon::Update() {
    return fn_801C45A0(this);
}

void RPBsbLytCommon::Stop() {
    fn_801BFD20(this);
}

void RPBsbLytCommon::ShowSpeed(s32 speed, bool highlight) {
    if (highlight) {
        SetSpeed(speed, 0xFF0000FF);
    } else {
        SetSpeed(speed, 0xFFFFFFFF);
    }
    GetAnimation(0)->PlayForward();
}

void RPBsbLytCommon::HideSpeed() {
    GetAnimation(0)->PlayReverse();
}

void RPBsbLytCommon::SetDistance(s32 distance) {
    wchar_t buffer[32];
    RPSysStringUtility::GetStringFullSizeNumber(distance, buffer, 32, false);
    GetTextBox(2)->setText(buffer, 0);
    GetTextBox(3)->setText(buffer, 0);
}

void RPBsbLytCommon::SetPitchName(u32 group, u32 index) {
    RPSysMessage* pMessage = RPBsbGameText2D::spInstance->GetMessage();
    GetTextBox(4)->setMessage(pMessage, group, index, 0);
    GetTextBox(5)->setMessage(pMessage, group, index, 0);
}

void RPBsbLytCommon::SetSpeedUnit(u32 group, u32 index) {
    RPSysMessage* pMessage = RPBsbGameText2D::spInstance->GetMessage();
    GetTextBox(6)->setMessage(pMessage, group, index, 0);
    GetTextBox(7)->setMessage(pMessage, group, index, 0);
}

void RPBsbLytCommon::SetDistanceUnit(u32 group, u32 index) {
    RPSysMessage* pMessage = RPBsbGameText2D::spInstance->GetMessage();
    GetTextBox(8)->setMessage(pMessage, group, index, 0);
    GetTextBox(9)->setMessage(pMessage, group, index, 0);
}

void RPBsbLytCommon::ShowDistance() {
    GetAnimation(1)->PlayForward();
}

void RPBsbLytCommon::HideDistance() {
    GetAnimation(1)->PlayReverse();
}

void RPBsbLytCommon::SetSpeed(s32 speed, const nw4r::ut::Color&) {
    static wchar_t buffer[32];
    RPSysStringUtility::GetStringHalfSizeNumber(speed, buffer, 32, false);
    GetTextBox(0)->setText(buffer, 0);
    GetTextBox(1)->setText(buffer, 0);
}

void RPBsbLytCommon::BindTextBoxes() {

    SetTextBox(0, mpLayout->findTextBox(sNames.ballSpeed[0]));
    SetTextBox(1, mpLayout->findTextBox(sNames.ballSpeed[1]));
    SetTextBox(2, mpLayout->findTextBox(sNames.feetScore[0]));
    SetTextBox(3, mpLayout->findTextBox(sNames.feetScore[1]));
    SetTextBox(4, mpLayout->findTextBox(sNames.ballName[0]));
    SetTextBox(5, mpLayout->findTextBox(sNames.ballName[1]));
    SetTextBox(6, mpLayout->findTextBox(sNames.mph[0]));
    SetTextBox(7, mpLayout->findTextBox(sNames.mph[1]));
    SetTextBox(8, mpLayout->findTextBox(sNames.feet[0]));
    SetTextBox(9, mpLayout->findTextBox(sNames.feet[1]));
}
