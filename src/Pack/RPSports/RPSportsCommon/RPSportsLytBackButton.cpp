#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytBackButton.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <egg/gfxe/eggScreen.h>

static const char* sBounds[] = {"B_backButton_00", "B_backButton_01"};
static const char* sArchive = "backCommon.arc";
static const char* sLayout = "backCommon_00.brlyt";
static const char* sAnimations[] = {
    "backCommon_00_outFrame_00.brlan", "backCommon_00_inFrame_00.brlan",
    "backCommon_00_activeBack_00.brlan", "backCommon_00_pushBack_00.brlan"};
static const char* sCaption = "T_caption_01";
static const char* sCursorPane = "B_backButton_00";
static const u16 sMessages[][2] = {{450, 0}, {450, 1}};

// Preserve the layout and sound label ordering in the pooled strings.
static const char* const sFrame = "N_frameDown_00";
static const char* const sCaptionDown0 = "P_captionDown_00";
static const char* const sCaptionDown1 = "P_captionDown_01";
static const char* const sButton1 = "P_backButton_01";
static const char* const sButton0 = "P_backButton_00";
static const char* const sBackMark = "P_backMark_00";
static const char* const sBackTV = "RP_COMMON_SE_KEY_BACK_01_TVSP";
static const char* const sBackRemote = "RP_COMMON_SE_KEY_BACK_01_CTSP";
static const char* const sCursor = "RP_COMMON_SE_KEY_CURSOR_01";

RPSportsLytBackButton::RPSportsLytBackButton(int caption) : mCaption(caption) {}
RPSportsLytBackButton::~RPSportsLytBackButton() {}

void RPSportsLytBackButton::LoadResource(EGG::Archive* archive) {
    mountArchive(archive, sArchive, mpAccessor);
    mpLayout = RPSysLayout::create(NULL, mpAccessor, sLayout);
    for (u8 i = 0; i < AnimationCount; ++i)
        mpAnm[i] = mpLayout->createAnmObj(NULL, mpAccessor, sAnimations[i]);
    const void* resource =
        RPSysResourceManager::GetMessageResource("common_message.bmg");
    mpMessage = new RPSysMessage(resource, NULL);
    RPSysLytTextBox* box = mpLayout->findTextBox(sCaption);
    box->setMessage(mpMessage, sMessages[mCaption][0], sMessages[mCaption][1],
                    0);
}

inline void RPSportsLytBackButton::Play(Animation animation, const char* name,
                                        bool reverse) {
    RPSysLayout::bindAnmObjToPane(mpAnm[animation], mpLayout->findPane(name),
                                  true);
    mpAnm[animation]->setFrame(sStartFrame);
    if (!reverse) {
        mpAnm[animation]->play();
        mpAnm[animation]->setRate(sFrameStep);
        mpAnm[animation]->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
    } else {
        RPSysLytAnmObj* anm = mpAnm[animation];
        anm->play(anm->getFrameMax() - sFrameStep);
        mpAnm[animation]->setRate(sReverseRate);
        mpAnm[animation]->setPlayMode(RPSysFrameCtrl::cPlayMode_Rewind);
    }
}

void RPSportsLytBackButton::Reset() {
    mState = Hidden;
    mpLayout->unbindAllAnmObj();
    Play(InFrame, "N_frameDown_00");
    mpAnm[InFrame]->stop();
    mNextState = Hidden;
    mChannel = 0;
}

void RPSportsLytBackButton::Calculate() {
    if (mNextState != mState) {
        switch (mNextState) {
        case Hidden:
            mState = Hidden;
            mpLayout->unbindAllAnmObj();
            Play(InFrame, "N_frameDown_00");
            mpAnm[InFrame]->stop();
            break;
        case Entering:
            mState = Entering;
            mpLayout->unbindAllAnmObj();
            Play(InFrame, "N_frameDown_00");
            break;
        case Idle:
            mState = Idle;
            mpLayout->unbindAllAnmObj();
            Play(OutFrame, "N_frameDown_00");
            mpAnm[OutFrame]->stop();
            break;
        case Focused:
            BeginFocus();
            break;
        case Unfocusing:
            BeginUnfocus();
            break;
        case Pressed:
            BeginPress();
            break;
        case Leaving:
            mState = Leaving;
            mpLayout->unbindAllAnmObj();
            Play(OutFrame, "N_frameDown_00");
            break;
        }
    }
    switch (mState) {
    case Hidden:
        break;
    case Entering:
        if (mpAnm[InFrame]->isFinished())
            mNextState = Idle;
        break;
    case Unfocusing:
        if (mpAnm[ActiveBack]->isFinished())
            mNextState = Idle;
        break;
    case Pressed:
        if (mpAnm[PushBack]->isFinished())
            mNextState = Idle;
        break;
    case Leaving:
        if (mpAnm[OutFrame]->isFinished())
            mNextState = Hidden;
        break;
    }
    mpLayout->calc();
}

void RPSportsLytBackButton::Draw() {
    mpLayout->draw();
}
void RPSportsLytBackButton::Exit() {}
bool RPSportsLytBackButton::IsIdle() const {
    return mState == Idle;
}

bool RPSportsLytBackButton::IsInside(const EGG::Vector2f& point) {
    for (u16 i = 0; i < 2; ++i) {
        RPSysLytBounding* bound =
            RPSysLayout::castToBounding(mpLayout->findPane(sBounds[i]));
        if (mpLayout->isInsideBounding(bound, point))
            return true;
    }
    return false;
}

bool RPSportsLytBackButton::IsEnabled() const {
    return (u32)(mState - Idle) <= 1;
}
void RPSportsLytBackButton::Show() {
    if (mState == Hidden)
        mNextState = Entering;
}
void RPSportsLytBackButton::Focus(int channel) {
    if (mState == Idle) {
        mChannel = channel;
        mNextState = Focused;
    }
}
void RPSportsLytBackButton::Unfocus() {
    if (mState == Focused)
        mNextState = Unfocusing;
}
void RPSportsLytBackButton::Press() {
    if (mState != Idle && mState != Focused)
        return;
    mNextState = Pressed;
}

void RPSportsLytBackButton::GetPanePosition(nw4r::math::VEC2* pos,
                                            const nw4r::lyt::Pane* pane) {
    const nw4r::math::MTX34& m = pane->GetGlobalMtx();
    pos->y = m._13;
    pos->x = m._03;
}

void RPSportsLytBackButton::BeginFocus() {
    mState = Focused;
    mpLayout->unbindAllAnmObj();
    Play(ActiveBack, "P_captionDown_00");
    Play(ActiveBack, "P_captionDown_01");
    Play(ActiveBack, "T_caption_01");
    Play(ActiveBack, "P_backButton_01");
    Play(ActiveBack, "P_backButton_00");
    Play(ActiveBack, "P_backMark_00");
    RPSndAudioMgr* audio = RPSndAudioMgr::GetInstance();
    nw4r::math::VEC2 pos;
    GetPanePosition(&pos, mpLayout->findPane(sCursorPane));
    pos.x /= static_cast<u16>(EGG::Screen::GetSizeXMax() / 2);
    pos.y /= static_cast<u16>(EGG::Screen::GetSizeYMax() / 2);
    audio->startPointCursorSe("RP_COMMON_SE_KEY_CURSOR_01", pos, 0.5f, 0);
    RP_GET_CORE_CTRL(mChannel)->rumble(
        RPSysCoreController::cRumblePattern_Cursor);
}

void RPSportsLytBackButton::BeginUnfocus() {
    mState = Unfocusing;
    mpLayout->unbindAllAnmObj();
    Play(ActiveBack, "P_captionDown_00", true);
    Play(ActiveBack, "P_captionDown_01", true);
    Play(ActiveBack, "T_caption_01", true);
    Play(ActiveBack, "P_backButton_01", true);
    Play(ActiveBack, "P_backButton_00", true);
    Play(ActiveBack, "P_backMark_00", true);
}

void RPSportsLytBackButton::BeginPress() {
    mState = Pressed;
    mpLayout->unbindAllAnmObj();
    Play(PushBack, "P_captionDown_00");
    Play(PushBack, "P_captionDown_01");
    Play(PushBack, "T_caption_01");
    Play(PushBack, "P_backButton_01");
    Play(PushBack, "P_backButton_00");
    Play(PushBack, "P_backMark_00");
    RPSndAudioMgr* audio = RPSndAudioMgr::GetInstance();
    audio->startSystemSeWithRemote("RP_COMMON_SE_KEY_BACK_01_TVSP", 1);
    audio->startSystemSeWithRemote("RP_COMMON_SE_KEY_BACK_01_CTSP", 1);
}

const f32 RPSportsLytBackButton::sStartFrame = 0.0f;
const f32 RPSportsLytBackButton::sFrameStep = 1.0f;
const f32 RPSportsLytBackButton::sReverseRate = -1.0f;
