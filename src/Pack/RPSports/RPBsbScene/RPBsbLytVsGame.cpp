#include <Pack/RPSports/RPBsbScene/RPBsbGameText2D.h>
#include <egg/gfxe/eggDrawGX.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBsbScene/RPBsbLytVsGame.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsCpuData.h>

// The layout utility is linked from the original object until its interface
// is recovered. Keep the external declarations local to this translation unit.
typedef RPUtlLayoutObjBase::Animation LayoutAnm;
extern "C" {
void fn_801BFD20(RPUtlObjBase*);
void fn_801C41F0(LayoutAnm*);
void fn_801C42A4(LayoutAnm*, void*);
void fn_801C42B0(LayoutAnm*, const char*);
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


inline void LayoutAnm::Play() { mpAnimation->play(); }
inline void LayoutAnm::Stop() { mpAnimation->stop(); }
inline void LayoutAnm::SetRate(f32 rate) { mpAnimation->setRate(rate); }
inline void LayoutAnm::SetFrame(f32 frame) { mpAnimation->setFrame(frame); }

extern "C" {
void fn_801C40D4(LayoutAnm*);
void fn_801C413C(LayoutAnm*);
int fn_801C4384(RPUtlLayoutObjBase*, int);
void fn_801C43B0(RPUtlLayoutObjBase*, int, bool);
extern u8 lbl_804A4830[0x18];
}

namespace {
const EGG::Vector3f sLeftPosition(-290.0f, 150.0f, 0.0f);
const EGG::Vector3f sRightPosition(130.0f, 147.0f, 0.0f);

struct LayoutNames {
    char material[sizeof("vsBaseball_00.brlmc")];
    char palette[sizeof("vsBaseball_00.brlpa")];
    char archive[sizeof("baseball.arc")];
    char layout[sizeof("bblVsGame_00.brlyt")];
    char mainAnm[sizeof("bblVsGame_00.brlan")];
    char runner[sizeof("bblVsGame_00_onRunner_00.brlan")];
    char score[sizeof("bblVsGame_00_changeScore_00.brlan")];
    char lamp[sizeof("bblVsGame_00_offOnLamp_00.brlan")];
    char position[sizeof("bblVsGame_00_posSBO_00.brlan")];
    char onLamp[sizeof("bblVsGame_00_onLamp_00.brlan")];
    char N_score_00[sizeof("N_score_00")];
    char N_bso_00[sizeof("N_bso_00")];
    char P_ballOn_00[sizeof("P_ballOn_00")];
    char P_ballOn_01[sizeof("P_ballOn_01")];
    char P_ballOn_02[sizeof("P_ballOn_02")];
    char P_ballOn_03[sizeof("P_ballOn_03")];
    char P_ballOn_04[sizeof("P_ballOn_04")];
    char P_ballOn_05[sizeof("P_ballOn_05")];
    char P_ballOn_06[sizeof("P_ballOn_06")];
    char P_strikeOn_00[sizeof("P_strikeOn_00")];
    char P_strikeOn_01[sizeof("P_strikeOn_01")];
    char P_outOn_00[sizeof("P_outOn_00")];
    char P_outOn_01[sizeof("P_outOn_01")];
    char P_runnerOn_01[sizeof("P_runnerOn_01")];
    char P_runnerOn_02[sizeof("P_runnerOn_02")];
    char P_runnerOn_03[sizeof("P_runnerOn_03")];
    char T_playerL_00[sizeof("T_playerL_00")];
    char T_playerR_00[sizeof("T_playerR_00")];
    char T_scoreL_00[sizeof("T_scoreL_00")];
    char T_scoreR_00[sizeof("T_scoreR_00")];
    char P_arrow_00[sizeof("P_arrow_00")];
    char P_arrow_01[sizeof("P_arrow_01")];
    char N_3DL_00[sizeof("N_3DL_00")];
    char N_3DR_00[sizeof("N_3DR_00")];
    char T_L_00[sizeof("T_L_00")];
    char T_R_00[sizeof("T_R_00")];
    char T_game_00[sizeof("T_game_00")];
    char T_sbo_00[sizeof("T_sbo_00")];
    char T_sbo_01[sizeof("T_sbo_01")];
    char T_sbo_02[sizeof("T_sbo_02")];
    char N_b_00[sizeof("N_b_00")];
    char N_S_00[sizeof("N_S_00")];
};
const LayoutNames sNames = {
    "vsBaseball_00.brlmc",
    "vsBaseball_00.brlpa",
    "baseball.arc",
    "bblVsGame_00.brlyt",
    "bblVsGame_00.brlan",
    "bblVsGame_00_onRunner_00.brlan",
    "bblVsGame_00_changeScore_00.brlan",
    "bblVsGame_00_offOnLamp_00.brlan",
    "bblVsGame_00_posSBO_00.brlan",
    "bblVsGame_00_onLamp_00.brlan",
    "N_score_00",
    "N_bso_00",
    "P_ballOn_00",
    "P_ballOn_01",
    "P_ballOn_02",
    "P_ballOn_03",
    "P_ballOn_04",
    "P_ballOn_05",
    "P_ballOn_06",
    "P_strikeOn_00",
    "P_strikeOn_01",
    "P_outOn_00",
    "P_outOn_01",
    "P_runnerOn_01",
    "P_runnerOn_02",
    "P_runnerOn_03",
    "T_playerL_00",
    "T_playerR_00",
    "T_scoreL_00",
    "T_scoreR_00",
    "P_arrow_00",
    "P_arrow_01",
    "N_3DL_00",
    "N_3DR_00",
    "T_L_00",
    "T_R_00",
    "T_game_00",
    "T_sbo_00",
    "T_sbo_01",
    "T_sbo_02",
    "N_b_00",
    "N_S_00",
};
const char* sArchive = sNames.archive;
const char* sLayout = sNames.layout;
const char* sRunner = sNames.runner;
const char* sScore = sNames.score;
const char* sLamp = sNames.lamp;
const char* sPosition = sNames.position;
const char* sOnLamp = sNames.onLamp;

bool sOverrideOrder;
bool sReverseOrder;
bool sFreeze;
bool sStop;
bool sForceFrame;
} // namespace

RPBsbLytVsGame::RPBsbLytVsGame()
    : mTime(0.0f), mBalls(0), mStrikes(0), mOuts(0) {
    for (int i = 0; i < 2; ++i) {
        mCpuIndex[i] = 0;
        mCpu[i] = 0;
    }
}

RPBsbLytVsGame::~RPBsbLytVsGame() {}

void RPBsbLytVsGame::VF_0xC() {
    Allocate(16, 21);
    CreateIcons();
}

void RPBsbLytVsGame::VF_0x10() {
    Load(sArchive, sLayout);
    CreateAnimation(0, sRunner, -1);
    CreateAnimation(1, sRunner, -1);
    CreateAnimation(2, sRunner, -1);
    for (int i = 0; i < 7; ++i) {
        CreateAnimation(i + 3, sOnLamp, -1);
    }
    CreateAnimation(12, sScore, -1);
    CreateAnimation(13, sScore, -1);
    CreateAnimation(10, sLamp, -1);
    CreateAnimation(11, sLamp, -1);
    CreateAnimation(15, sPosition, -1);
    BindTextBoxes();
    for (int i = 0; i < 2; ++i) {
        mpIcons[i]->LoadResource(NULL);
    }
}

int RPBsbLytVsGame::Update() {
    fn_801C45A0(this);
    return 0;
}

static inline void DrawIcons(RPUtlLayoutObjBase* obj, RPSysKokeshiIcon** mpIcons) {
    GXColor color = {255, 255, 255, 255};
    RPGrpScreen* screen = RPGrpRenderer::GetCurrentScreen();
    RPSysLayout::drawKokeshiIcon(screen, obj->GetTextBox(10),
                                mpIcons[0], color);
    screen = RPGrpRenderer::GetCurrentScreen();
    RPSysLayout::drawKokeshiIcon(screen, obj->GetTextBox(11),
                                mpIcons[1], color);
}

int RPBsbLytVsGame::VF_0x1C() {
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


void RPBsbLytVsGame::Stop() { fn_801BFD20(this); }
void RPBsbLytVsGame::SetCpuIndex(int team, int index) { mCpuIndex[team] = index; }
void RPBsbLytVsGame::SetCpu(int team, int cpu) { mCpu[team] = cpu; }
void RPBsbLytVsGame::Show() { mpLayout->startDynAnmIn(0); }
void RPBsbLytVsGame::Hide() { mpLayout->startDynAnmOut(0); }

void RPBsbLytVsGame::PlayScore(int team) {
    GetAnimation(team + 12)->PlayForward();
}

int RPBsbLytVsGame::IsScoreReady(int team) {
    return fn_801C4384(this, team + 12);
}

void RPBsbLytVsGame::SetInning(int inning) {
    RPSysMessage* msg = RPBsbGameText2D::spInstance->GetMessage();
    RPSysLytTextBox* box = GetTextBox(18);
    switch (inning) {
    case 1:
        box->setMessage(msg, 0x5690, 0, 0);
        break;
    case 2:
        box->setMessage(msg, 0x5690, 1, 0);
        break;
    case 3:
        box->setMessage(msg, 0x5690, 2, 0);
        break;
    default:
        box->setMessage(msg, 0x5690, 2, 0);
        break;
    }
}

void RPBsbLytVsGame::SetScore(int team, int score) {
    RPBsbGameText2D::spInstance->GetMessage();
    wchar_t text[32];
    RPSysStringUtility::GetStringHalfSizeNumber(score, text, 32, false);
    RPSysLytTextBox* box = team == 0 ? GetTextBox(12) : GetTextBox(13);
    box->setText(text, 0);
}

void RPBsbLytVsGame::SetBattingTeam(int team) {
    if (team == 0) {
        fn_801C40D4(GetAnimation(10));
        fn_801C413C(GetAnimation(11));
    } else {
        fn_801C40D4(GetAnimation(11));
        fn_801C413C(GetAnimation(10));
    }
}

void RPBsbLytVsGame::SetBalls(int count) {
    if (count > 0 && count < 3 && mBalls < count) {
        GetAnimation(count + 5)->PlayForward();
    }
    for (int i = 0; i < 2; ++i) {
        if (i < count) {
            fn_801C43B0(this, i + 3, true);
        } else {
            fn_801C43B0(this, i + 3, false);
        }
    }
    mBalls = count;
}

void RPBsbLytVsGame::SetStrikes(int count) {
    if (count > 0 && count < 4 && mStrikes < count) {
        GetAnimation(count + 2)->PlayForward();
    }
    for (int i = 0; i < 3; ++i) {
        if (i < count) {
            fn_801C43B0(this, i, true);
        } else {
            fn_801C43B0(this, i, false);
        }
    }
    mStrikes = count;
}

void RPBsbLytVsGame::SetOuts(int count) {
    if (count > 0 && count < 3 && mOuts < count) {
        GetAnimation(count + 7)->PlayForward();
    }
    for (int i = 0; i < 2; ++i) {
        if (i < count) {
            fn_801C43B0(this, i + 5, true);
        } else {
            fn_801C43B0(this, i + 5, false);
        }
    }
    mOuts = count;
}

void RPBsbLytVsGame::ShowRunner(int base) {
    if (!mRunner[base]) {
        GetAnimation(base)->PlayForward();
        mRunner[base] = true;
    }
}

void RPBsbLytVsGame::HideRunner(int base) {
    GetAnimation(base)->Play();
    GetAnimation(base)->Stop();
    mRunner[base] = false;
}

void RPBsbLytVsGame::VF_0x2C() {}

void RPBsbLytVsGame::BindTextBoxes() {
    fn_801C43D0(this, 7, mpLayout->findPane(sNames.P_runnerOn_01));
    fn_801C43D0(this, 8, mpLayout->findPane(sNames.P_runnerOn_02));
    fn_801C43D0(this, 9, mpLayout->findPane(sNames.P_runnerOn_03));
    fn_801C43D0(this, 0, mpLayout->findPane(sNames.P_ballOn_00));
    fn_801C43D0(this, 1, mpLayout->findPane(sNames.P_ballOn_01));
    fn_801C43D0(this, 2, mpLayout->findPane(sNames.P_ballOn_02));
    fn_801C43D0(this, 3, mpLayout->findPane(sNames.P_ballOn_03));
    fn_801C43D0(this, 4, mpLayout->findPane(sNames.P_ballOn_04));
    fn_801C43D0(this, 5, mpLayout->findPane(sNames.P_ballOn_05));
    fn_801C43D0(this, 6, mpLayout->findPane(sNames.P_ballOn_06));
    fn_801C43D0(this, 16, mpLayout->findPane(sNames.P_arrow_00));
    fn_801C43D0(this, 17, mpLayout->findPane(sNames.P_arrow_01));
    fn_801C43D0(this, 10, mpLayout->findPane(sNames.N_3DL_00));
    fn_801C43D0(this, 11, mpLayout->findPane(sNames.N_3DR_00));
    fn_801C43D0(this, 12, mpLayout->findTextBox(sNames.T_L_00));
    fn_801C43D0(this, 13, mpLayout->findTextBox(sNames.T_R_00));
    fn_801C43D0(this, 14, mpLayout->findPane(sNames.N_3DL_00));
    fn_801C43D0(this, 15, mpLayout->findPane(sNames.N_3DR_00));
    fn_801C43D0(this, 18, mpLayout->findTextBox(sNames.T_game_00));
}

void RPBsbLytVsGame::CreateIcons() {
    RPSysMiddleDB* db = RPSportsBaseScene::GetInstance()->GetCpuData()->GetMiddleDB();
    RPSysKokeshiGenInfo info;
    info.SetWidth(128);
    info.SetHeight(128);
    info.SetOverSampling(true);
    info.SetIconBGType(RFLIconBG_Direct);
    const GXColor black = EGG::DrawGX::BLACK;
    info.SetIconBGColor(black);
    info.SetEdgeWidth(3);
    info.SetIconView(RPSysKokeshiManager::cIconView_Front);
    info.SetEdge(true);

    for (int i = 0; i < 2; ++i) {
        if (mCpu[i] == 0) {
            info.SetPlayerNo(i);
            info.SetGenType(RPSysKokeshiManager::cGenType_Player);
            info.SetEdgeColor(black);
        } else {
            db->SetCurrentIndex(mCpuIndex[i]);
            RPSysKokeshiLocation location;
            location.SetDataSource(RFLDataSource_Middle);
            location.SetMiddleDB(db);
            info.SetGenType(RPSysKokeshiManager::cGenType_Friend);
            info.SetLocation(location);
            info.SetEdgeColor(black);
        }
        mpIcons[i] = new RPSysKokeshiIcon(&info);
    }
}

void RPBsbLytVsGame::Reset() {
    mBalls = 0;
    mStrikes = 0;
    mOuts = 0;
    mpLayout->unbindAllAnmObj();
    fn_801C42A4(GetAnimation(0), GetTextBox(7));
    fn_801C42A4(GetAnimation(1), GetTextBox(8));
    fn_801C42A4(GetAnimation(2), GetTextBox(9));
    fn_801C42B0(GetAnimation(15), sNames.N_b_00);
    fn_801C42B0(GetAnimation(15), sNames.N_S_00);
    if (sOverrideOrder) {
        if (sReverseOrder) {
            fn_801C413C(GetAnimation(15));
        } else {
            fn_801C40D4(GetAnimation(15));
        }
    } else if (RPSysProjectLocal::GetInstance()->getRegion() == RPSysProjectLocal::ERegion_NTSC_J) {
        fn_801C40D4(GetAnimation(15));
    } else {
        fn_801C413C(GetAnimation(15));
    }
    if (sFreeze) {
        GetAnimation(15)->SetRate(0.0f);
    }
    if (sStop) {
        GetAnimation(15)->Stop();
    }
    if (sForceFrame) {
        GetAnimation(15)->SetFrame(20.0f);
    }
    for (int i = 0; i < 7; ++i) {
        fn_801C42A4(GetAnimation(i + 3), GetTextBox(i));
    }
    fn_801C42A4(GetAnimation(10), GetTextBox(16));
    fn_801C42A4(GetAnimation(11), GetTextBox(17));
    fn_801C42A4(GetAnimation(12), GetTextBox(14));
    fn_801C42A4(GetAnimation(13), GetTextBox(15));
    fn_801C42A4(GetAnimation(12), GetTextBox(12));
    fn_801C42A4(GetAnimation(13), GetTextBox(13));
    for (int i = 0; i < 7; ++i) {
        fn_801C43B0(this, i, false);
    }
    SetScore(0, 0);
    SetScore(1, 0);
    SetInning(1);
    RPSysMessage* msg = RPBsbGameText2D::spInstance->GetMessage();
    mpLayout->findTextBox(sNames.T_sbo_00)->setMessage(msg, 0x56B0, 0, 0);
    mpLayout->findTextBox(sNames.T_sbo_01)->setMessage(msg, 0x56B0, 1, 0);
    mpLayout->findTextBox(sNames.T_sbo_02)->setMessage(msg, 0x56B1, 2, 0);
    for (int i = 0; i < 3; ++i) {
        mRunner[i] = false;
    }
    fn_801C45A0(this);
}
