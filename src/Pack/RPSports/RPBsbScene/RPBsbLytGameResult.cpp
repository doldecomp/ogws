#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBsbScene/RPBsbLytGameResult.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsSkipAButton.h>

// The layout utility is linked from the original object until its interface
// is recovered. Keep the external declarations local to this translation unit.
typedef RPUtlLayoutObjBase::Animation LayoutAnm;
extern "C" {
void fn_801BFD20(RPUtlObjBase*);
void fn_801C41F0(LayoutAnm*);
void fn_801C42F0(LayoutAnm*, void*);
void fn_801C42FC(LayoutAnm*, void*);
void fn_801C43D0(RPUtlLayoutObjBase*, int, nw4r::lyt::Pane*);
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
void fn_801C4188(LayoutAnm*);
void fn_801C4308(LayoutAnm*, const char*);
void fn_801C40D4(LayoutAnm*);
void fn_801C413C(LayoutAnm*);
void fn_801F4D34(RPSportsWipeText3D*);
void fn_801F4D44(RPSportsWipeText3D*, int, int*, int*, int, f32, f32);
extern u8 lbl_804A4830[0x18];
}

struct GameScore {
    u8 unk0[0x60];
    int inning;
};

// Partial sequence view used by the result layout.
class RPBsbSequenceVs {
public:
    u8 unk0[0x180];
    GameScore* score;
    u32 unk184;
    u32 flags;
};

extern "C" {
int fn_802656BC(GameScore*, int);
int fn_802656A4(GameScore*, int, int);
int fn_80265828(GameScore*);
}

namespace {
struct LayoutNames {
    char archive[sizeof("baseball.arc")];
    char layout[sizeof("bblGameResult_00.brlyt")];
    char sceneAnm[sizeof("bblGameResult_00_inoutScene_00.brlan")];
    char coldAnm[sizeof("bblGameResult_00_coldGame_00.brlan")];
    char score0[sizeof("T_score_00")];
    char score1[sizeof("T_score_01")];
    char score2[sizeof("T_score_02")];
    char score3[sizeof("T_score_03")];
    char score4[sizeof("T_score_04")];
    char score5[sizeof("T_score_05")];
    char score6[sizeof("T_score_06")];
    char score7[sizeof("T_score_07")];
    char scene[sizeof("N_scene_00")];
    char face0[sizeof("N_face_00")];
    char face1[sizeof("N_face_01")];
    char cold0[sizeof("P_cold_00")];
    char cold1[sizeof("P_cold_01")];
    char button[sizeof("N_AButton_00")];
    char total[sizeof("T_total_00")];
};
const LayoutNames sNames = {
    "baseball.arc",
    "bblGameResult_00.brlyt",
    "bblGameResult_00_inoutScene_00.brlan",
    "bblGameResult_00_coldGame_00.brlan",
    "T_score_00",
    "T_score_01",
    "T_score_02",
    "T_score_03",
    "T_score_04",
    "T_score_05",
    "T_score_06",
    "T_score_07",
    "N_scene_00",
    "N_face_00",
    "N_face_01",
    "P_cold_00",
    "P_cold_01",
    "N_AButton_00",
    "T_total_00",
};
const char* sArchive = sNames.archive;
const char* sLayout = sNames.layout;
const char* sSceneAnm = sNames.sceneAnm;
const char* sColdAnm = sNames.coldAnm;
f32 sDelay = 30.0f;
f32 sDuration = 100.0f;
} // namespace

RPBsbLytGameResult::RPBsbLytGameResult() : mTime(0.0f), mState(0) {}

RPBsbLytGameResult::~RPBsbLytGameResult() {}

void RPBsbLytGameResult::VF_0xC() {
    Allocate(2, 5);
}

void RPBsbLytGameResult::VF_0x10() {
    Load(sArchive, sLayout);
    CreateAnimation(0, sSceneAnm, -1);
    CreateAnimation(1, sColdAnm, -1);
    BindTextBoxes();
}

inline void RPBsbLytGameResult::SetScore(int team, int column, s32 value,
                                       bool visible) {
    wchar_t text[32];
    RPSysStringUtility::GetStringHalfSizeNumber(value, text, 32, false);
    const char* panes[2][4] = {
        {sNames.score0, sNames.score1, sNames.score2, sNames.score3},
        {sNames.score4, sNames.score5, sNames.score6, sNames.score7},
    };
    RPSysLytTextBox* box = mpLayout->findTextBox(panes[team][column]);
    box->SetVisible(visible);
    box->setText(text, 0);
}

void RPBsbLytGameResult::Reset() {
    mState = 0;
    mpLayout->unbindAllAnmObj();
    fn_801C4308(GetAnimation(0), sNames.scene);
    fn_801C4308(GetAnimation(1), sNames.cold1);
    GetTextBox(3)->SetVisible(false);
    GetTextBox(4)->SetVisible(false);
    for (int team = 0; team < 2; ++team) {
        for (int col = 0; col < 4; ++col) {
            SetScore(team, col, 0, false);
        }
    }
    mpLayout->findTextBox(sNames.total)->setMessage(
        RPSportsBaseScene::GetInstance()->GetMessage(), 0x56E0, 0, 0);
    fn_801C45A0(this);
}

inline void RPBsbLytGameResult::StartButton() {
    RPSportsBaseScene* scene = RPSportsBaseScene::GetInstance();
    RPSportsSkipAButton* button = scene->GetSkipAButton();
    s32 player = RPSportsPlayerMgr::GetInstance()->GetCurrentPlayer();
    button->Reset();
    button->DisableAllPlayers();
    button->EnablePlayer(player);
    button->Start(mpLayout->findPane(sNames.button), 0.0f, 0.0f,
                  RPSportsSkipAButton::AllEnabledRemotes);
}

int RPBsbLytGameResult::Update() {
    switch (mState) {
    case 0: {
        StartButton();
        mTime = 0.0f;
        ++mState;
        break;
    }
    case 1:
        if (mTime > sDelay &&
            RPSportsBaseScene::GetInstance()->GetSkipAButton()->IsFinished()) {
            fn_801C4188(GetAnimation(0));
            fn_801F4D34(RPSportsBaseScene::GetInstance()->GetWipeText());
            ++mState;
        }
        break;
    case 2:
        if (GetAnimation(0)->IsFinished()) {
            fn_801BFD20(this);
            ++mState;
        }
        break;
    case 3:
        break;
    }
    mTime += 1.0f;
    return fn_801C45A0(this);
}

static inline void DrawIcons(RPUtlLayoutObjBase* obj, RPSysKokeshiIcon** mpIcons) {
    nw4r::lyt::Pane* pane = obj->GetTextBox(0);
    GXColor color = {255, 255, 255, pane->GetGlbAlpha()};
    RPGrpScreen* screen = RPGrpRenderer::GetCurrentScreen();
    RPSysLayout::drawKokeshiIcon(screen, obj->GetTextBox(1),
                                mpIcons[0], color);
    screen = RPGrpRenderer::GetCurrentScreen();
    RPSysLayout::drawKokeshiIcon(screen, obj->GetTextBox(2),
                                mpIcons[1], color);
}

int RPBsbLytGameResult::VF_0x1C() {
    if (lbl_804A4830[0x14] == RPGrpRenderer::sCurrentViewNo &&
        RPGrpRenderer::sRenderPass == RPGrpRenderer::RENDERPASS_DRAW2D && mpLayout) {
        mpLayout->draw();
        RPSportsPlayerMgr* mgr = RPSportsPlayerMgr::GetInstance();
        mgr->GetPlayer(0);
        mgr->GetPlayer(1);
        DrawIcons(this, mpIcons);
        RPGrpRenderer::PrepareLayoutDraw();
    }
    return 0;
}

void RPBsbLytGameResult::Stop() {
    fn_801BFD20(this);
}

void RPBsbLytGameResult::Show(RPBsbSequenceVs* sequence) {
    Reset();
    if (!fn_801BFD0C(this)) {
        mState = 0;
        mTime = 0.0f;
        GameScore* score = sequence->score;
        int end[2], start[2];
        start[0] = fn_802656BC(score, 0);
        start[1] = fn_802656BC(score, 1);
        end[0] = fn_802656BC(score, 0);
        end[1] = fn_802656BC(score, 1);
        fn_801F4D44(RPSportsBaseScene::GetInstance()->GetWipeText(), 4, end, start,
                    -1, 0.0f, sDuration);
        SetScores(sequence);
        GetAnimation(0)->PlayForward();
        fn_801BFD48(this, 0x4000, 0);
    }
}

bool RPBsbLytGameResult::IsFinished() const {
    return mState == 3;
}

void RPBsbLytGameResult::SetScores(RPBsbSequenceVs* sequence) {
    GameScore* score = sequence->score;
    u32 flags = sequence->flags;
    int inning = score->inning;
    int last = fn_80265828(score);

    SetScore(0, 0, fn_802656A4(score, 0, 1), true);
    SetScore(1, 0, fn_802656A4(score, 1, 1), true);
    if (inning >= 2) {
        SetScore(0, 1, fn_802656A4(score, 0, 2), true);
        SetScore(1, 1, fn_802656A4(score, 1, 2), true);
    }
    if (inning >= 3) {
        SetScore(0, 2, fn_802656A4(score, 0, 3), true);
        if (!(flags & 0x100000)) {
            SetScore(1, 2, fn_802656A4(score, 1, 3), true);
        }
    }
    SetScore(0, last, fn_802656BC(score, 0), true);
    SetScore(1, last, fn_802656BC(score, 1), true);
    if (inning >= 3) {
        if (flags & 0x100000) {
            GetTextBox(3)->SetVisible(true);
        } else if (flags & 0x80000) {
            GetTextBox(4)->SetVisible(true);
            if (fn_802656A4(score, 1, last) > 9) {
                fn_801C40D4(GetAnimation(1));
            } else {
                fn_801C413C(GetAnimation(1));
            }
        }
    }
}

void RPBsbLytGameResult::BindTextBoxes() {
    fn_801C43D0(this, 0, mpLayout->findPane(sNames.scene));
    fn_801C43D0(this, 1, mpLayout->findPane(sNames.face0));
    fn_801C43D0(this, 2, mpLayout->findPane(sNames.face1));
    fn_801C43D0(this, 3, mpLayout->findPane(sNames.cold0));
    fn_801C43D0(this, 4, mpLayout->findPane(sNames.cold1));
}
