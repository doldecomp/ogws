#include <Pack/RPSports/RPSportsCommon/RPSportsLytTrainingExplain.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLayoutUtility.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>

using nw4r::math::VEC2;
using nw4r::lyt::Pane;

class RPUtlLytButton {
public:
    RPUtlLytButton();
    u8 data[0x30];
    int unk30;
    u8 unk34[0x80];
    bool unkB4;
    bool unkB5;
    u8 unkB6[6];
};

class RPSportsLayoutButtonMgr {
public:
    RPSportsLayoutButtonMgr();
    u8 data[0x324];
};

extern "C" {
void fn_801CB57C(RPUtlLytButton*, int, RPSysLytAnmObj*);
void fn_801CB574(RPUtlLytButton*, Pane*);
Pane* fn_801CB564(RPUtlLytButton*);
void fn_801CBA0C(RPUtlLytButton*, RPSysLayout*);
void fn_801CE404(RPSportsLayoutButtonMgr*, int, RPUtlLytButton*);
void fn_801CE31C(RPSportsLayoutButtonMgr*, int, int, RPSysLayout*);
int fn_801CE040(RPSportsLayoutButtonMgr*, int);
void fn_801D6E40(RPSportsLytMenuFrame*, int, int, RPSysMessage*, u32, u32, int, ...);
bool fn_801D71E0(RPSportsLytMenuFrame*);
bool fn_801D7374(RPSportsLytMenuFrame*);
void fn_801D7210(RPSportsLytMenuFrame*, u32);
void fn_801D7220(RPSportsLytMenuFrame*, int, int);
bool fn_801D72EC(RPSportsLytMenuFrame*, const VEC2*);
}

struct MessageID {
    u32 group;
    u32 index;
};

static const MessageID sTitles[] = {
    {1300, 0}, {1310, 0}, {1320, 0}, {2300, 0}, {2310, 0}, {2320, 0},
    {6300, 0}, {6320, 0}, {6310, 0}, {3300, 0}, {3310, 0}, {3320, 0},
    {5320, 0}, {5310, 0}, {5300, 0}
};
static const MessageID sComments[] = {
    {1301, 0}, {1311, 0}, {1321, 0}, {2301, 0}, {2311, 0}, {2321, 0},
    {6301, 0}, {6321, 0}, {6311, 0}, {3301, 0}, {3311, 0}, {3321, 0},
    {5321, 0}, {5311, 0}, {5301, 0}
};
static const MessageID sFrameLabels[] = {{29200, 0}, {450, 1}, {450, 0}};
static const MessageID sOk = {29300, 0};
static const char* sPanes[] = {"P_ok_00", "B_ok_00", "??????", "??????",
                               "P_gameScreen_00", "P_gameScreen_00"};
static const char* sPress = "training_01_pushA_00.brlan";
static const char* sPreview = "training_01_tpaGameScreen_00.brlan";
static const char* sText[] = {"T_gameTitle_00", "T_comment_00", "T_ok_00", "T_tairyoku_00"};

// Keep the scene and fitness labels before the audio labels in the pooled strings.
static const char* const sScene = "N_scene_00";
static const char* const sFitness = "W_tairyoku_00";

void RPSportsLytTrainingExplain::Configure() {
    mpAccessor = RPSysLytResAccessor::create(NULL);
}

void RPSportsLytTrainingExplain::Load(EGG::Archive* local, EGG::Archive*) {
    void* data = RPSysResourceManager::GetFileFromArchive(local, "training.arc");
    mpAccessor->mountArchive(data);
    RPSysLayout* layout = mpLayout = RPSysLayout::create(NULL, mpAccessor, "training_01.brlyt");
    mpButtons = new RPSportsLayoutButtonMgr();
    mpOk = new RPUtlLytButton();
    fn_801CB57C(mpOk, 3, layout->createAnmObj(NULL, mpAccessor, sPress));
    fn_801CB57C(mpOk, 0, layout->createAnmObj(NULL, mpAccessor, sPress));
    mpPreviewAnimation = layout->createAnmObj(NULL, mpAccessor, sPreview);
    const void* sports = RPSysResourceManager::GetMessageResource("sports_message.bmg");
    mpSports = new RPSysMessage(sports, NULL);
    const void* common = RPSysResourceManager::GetMessageResource("common_message.bmg");
    mpCommon = new RPSysMessage(common, NULL);
}

void RPSportsLytTrainingExplain::Reset() {
    RPSysLayout* layout = mpLayout;
    fn_801CB574(mpOk, layout->findPane("N_scene_00"));
    mpOk->unk30 = 0;
    mpOk->unkB4 = false;
    mpOk->unkB5 = false;
    fn_801CE404(mpButtons, 0, mpOk);
    mpPreview = layout->findPane(sPanes[4]);
    RPSysLayout::bindAnmObjToPane(mpPreviewAnimation, mpPreview);
    mInput = Idle;
    layout->findPane("W_tairyoku_00")->SetVisible(false);
    mPointing = true;
    mUnk75 = false;
    mpRoot = mpLayout->findPane("RootPane");
    mpRoot->SetVisible(false);
    mState = Hidden;
    fn_801CBA0C(mpOk, mpLayout);
}

void RPSportsLytTrainingExplain::SetPosition(VEC2 position) {
    mpRoot->SetTranslate(position);
}

static inline void SetPreview(RPSysLayout* layout, RPSysLytAnmObj* animation,
                              int index) {
    layout->unbindAnmObj(animation);
    animation->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
    animation->reset();
    animation->stop();
    animation->setFrame(index);
}

void RPSportsLytTrainingExplain::Show(int index) {
    mpRoot->SetVisible(true);
    mpText[0] = mpLayout->findTextBox(sText[0]);
    mpText[0]->setMessage(mpSports, sTitles[index].group, sTitles[index].index, 0);
    mpText[1] = mpLayout->findTextBox(sText[1]);
    mpText[1]->setMessage(mpSports, sComments[index].group, sComments[index].index, 0);
    mpText[2] = mpLayout->findTextBox(sText[2]);
    mpText[2]->setMessage(mpSports, sOk.group, sOk.index, 0);
    mInput = Opening;
    mState = Active;
    mPointer.y = -5000.0f;
    mPointing = false;
    mUnk75 = true;
    mSelection = -1;
    fn_801D6E40(frame, 0, 1, mpCommon, sFrameLabels[2].group, sFrameLabels[2].index, 0);
    mHover = 2;
    RPSysLytAnmObj* animation = mpPreviewAnimation;
    SetPreview(mpLayout, animation, index);
    RPSysLayout::bindAnmObjToPane(animation, mpPreview);
}

bool RPSportsLytTrainingExplain::IsConfirmed() const {
    return mState == Confirmed;
}

bool RPSportsLytTrainingExplain::IsCancelled() const {
    return mState == Cancelled;
}

void RPSportsLytTrainingExplain::Hide() {
    mpRoot->SetVisible(false);
    fn_801CBA0C(mpOk, mpLayout);
}

static inline u32 PlayerMask() {
    return RPSportsLayoutUtility::GetPlayerMask(
        RPSysCoreController::getActiveController()->getPlayerNo());
}

static inline void PlayButtonSound(const char* name, RPUtlLytButton* button) {
    VEC2 center = RPSportsLayoutUtility::GetPaneCenter(fn_801CB564(button));
    RPSndAudioMgr* audio = RPSndAudioMgr::GetInstance();
    audio->startPointCursorSe(name, center, 0.5f, PlayerMask());
}

void RPSportsLytTrainingExplain::CheckInput() {
    if (mState != Active) {
        return;
    }
    if (mInput == Accepting) {
        if (--mTimer < 0) {
            mState = Confirmed;
        }
        return;
    }
    if (mInput == Closing) {
        if (fn_801D71E0(frame)) {
            RPSndAudioMgr::GetInstance()->startSystemSe("RP_COMMON_SE_WIN_CLOSE_01");
            mState = Cancelled;
        }
        return;
    }
    if ((RPSysCoreController::getActiveController()->getCoreStatus()->getTrigger() &
         (WPAD_BUTTON_B | WPAD_BUTTON_MINUS)) && fn_801D7374(frame)) {
        mInput = Closing;
        fn_801D7210(frame, PlayerMask());
        return;
    }
    if (mInput == Opening) {
        mInput = Ready;
        return;
    }
    if (fn_801D72EC(frame, &mPointer)) {
        mUnk75 = false;
        if ((RPSysCoreController::getActiveController()->getCoreStatus()->getTrigger() &
             WPAD_BUTTON_A) && fn_801D7374(frame)) {
            mInput = Closing;
            fn_801D7210(frame, PlayerMask());
            return;
        }
        if (mHover == 2) {
            mHover = 0;
            RPSysCoreController::getActiveController()->rumble(
                RPSysCoreController::cRumblePattern_Cursor);
            RPSndAudioMgr::GetInstance()->startSystemSe("RP_COMMON_SE_KEY_CURSOR_02");
            fn_801D7220(frame, 1, -1);
        }
    } else if (RPSysCoreController::getActiveController()->getCoreStatus()->getTrigger() &
               WPAD_BUTTON_A) {
        PlayButtonSound("RP_COMMON_SE_KEY_A_01_CTSP", mpOk);
        PlayButtonSound("RP_COMMON_SE_KEY_A_01_TVSP", mpOk);
        mInput = Accepting;
        fn_801CE31C(mpButtons, 0, 3, mpLayout);
        mTimer = fn_801CE040(mpButtons, 0);
    } else {
        mHover = 2;
        fn_801D7220(frame, 0, -1);
    }
}

void RPSportsLytTrainingExplain::Calculate() {
    mpLayout->calc();
    EGG::CoreStatus status = *RPSysCoreController::getActiveController()->getCoreStatus();
    mPointer.x = -5000.0f;
    mPointer.y = -5000.0f;
    bool pointing;
    if (status.dpd_valid_fg > 0) {
        const EGG::Vector2f& position = RPSysCursorDrawMgr::GetInstance()->getActiveCursorPos();
        mPointer.x = position.x;
        mPointer.y = position.y;
        pointing = true;
    } else {
        pointing = false;
    }
    mPointing = pointing;
}

void RPSportsLytTrainingExplain::Draw() {
    mpLayout->draw();
}

void RPSportsLytTrainingExplain::Exit() {}
