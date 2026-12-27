#include <Pack/RPSports/RPSportsCommon/RPSportsLytPlayerIntro.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsScore.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsSkipAButton.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>

extern "C" {
bool fn_802068A4(RPSportsScore*, int, wchar_t*, int, bool);
void fn_801D19DC(RPSportsLytABPress*, s32);
bool fn_801D1948(RPSportsLytABPress*);
void fn_801EE518(RPSportsBaseScene*, bool);
void fn_801EE3C8(RPSportsBaseScene*);
}

namespace {
struct ScoreFormat {
    int sport;
    int event;
    int count;
    u32 group;
    u32 index;

    ScoreFormat(int s, int e, int n, u32 g, u32 i)
        : sport(s), event(e), count(n), group(g), index(i) {}
};

ScoreFormat sFormats[] = {
    ScoreFormat(1, 0, 1, 0x73aa, 0),
    ScoreFormat(1, 1, 1, 0x73ab, 0),
    ScoreFormat(1, 2, 1, 0x73ac, 0),
    ScoreFormat(0, 0, 2, 0x73b4, 0),
    ScoreFormat(0, 1, 1, 0x73b5, 0),
    ScoreFormat(0, 2, 1, 0x73b6, 0),
    ScoreFormat(2, 0, 1, 0x73be, 0),
    ScoreFormat(2, 1, 1, 0x73bf, 0),
    ScoreFormat(2, 2, 1, 0x73c0, 0),
    ScoreFormat(4, 0, 1, 0x73d2, 0),
    ScoreFormat(4, 1, 1, 0x73d4, 0),
    ScoreFormat(4, 2, 1, 0x73d3, 0),
    ScoreFormat(3, 0, 1, 0x73ca, 0),
    ScoreFormat(3, 1, 1, 0x73c9, 0),
    ScoreFormat(3, 2, 1, 0x73c8, 0),
    ScoreFormat(5, 3, 0, 0, 0)
};
wchar_t sValue[32];
wchar_t sSecondValue[32];
int sFormatCount;
f32 sNotifyFrame = 10.0f;
struct LayoutNames {
    char Scm_intro_medal01[18];
    char Scm_intro_medal02[18];
    char Scm_intro_medal03[18];
    char T_pName_00[11];
    char T_bestRecord_00[16];
    char P_playerColor_00[17];
    char N_ABuPosition_00[17];
    char playerIntroduction_arc[23];
    char playerIntroduction_00_brlyt[28];
    char playerIntroduction_00_in_00_brlan[34];
    char playerIntroduction_00_out_00_brlan[35];
    char playerIntroduction_00_onLED_00_brlan[37];
    char playerIntroduction_00_offLED_00_brlan[38];
    char P_P1LED_00[11];
    char P_P2LED_00[11];
    char P_P3LED_00[11];
    char P_P4LED_00[11];
    char N_medal_00[11];
    char P_medalC_00[12];
    char P_medalS_00[12];
    char P_medalG_00[12];
    char P_medalP_00[12];
    char N_strap_00[11];
};
const LayoutNames sNames = {
    "Scm_intro_medal01",
    "Scm_intro_medal02",
    "Scm_intro_medal03",
    "T_pName_00",
    "T_bestRecord_00",
    "P_playerColor_00",
    "N_ABuPosition_00",
    "playerIntroduction.arc",
    "playerIntroduction_00.brlyt",
    "playerIntroduction_00_in_00.brlan",
    "playerIntroduction_00_out_00.brlan",
    "playerIntroduction_00_onLED_00.brlan",
    "playerIntroduction_00_offLED_00.brlan",
    "P_P1LED_00",
    "P_P2LED_00",
    "P_P3LED_00",
    "P_P4LED_00",
    "N_medal_00",
    "P_medalC_00",
    "P_medalS_00",
    "P_medalG_00",
    "P_medalP_00",
    "N_strap_00",
};
const char* sEffectNames[] = {sNames.Scm_intro_medal01, sNames.Scm_intro_medal02, sNames.Scm_intro_medal03};
}

RPSportsLytPlayerIntro::RPSportsLytPlayerIntro()
    : mpMessage(NULL), mpLayout(NULL), mState(Idle), mFrame(-1.0f),
      mVisible(false), mNotified(false) {
    int count = 0;
    ScoreFormat* format = sFormats;
    for (;;) {
        if (format->sport == 5) {
            break;
        }
        ++format;
        ++count;
    }
    sFormatCount = count;
    for (int i = 0; i < 3; ++i) {
        mpEffects[i] = NULL;
        mpEffects[i] = new RPSysEffect(sEffectNames[i], 0, 0);
    }
}

void RPSportsLytPlayerIntro::LoadResource(EGG::Archive* archive, RPSysMessage* message) {
    mpMessage = message;
    RPSysLytResAccessor* accessor = RPSysLytResAccessor::create(NULL);
    accessor->mountArchive(RPSysResourceManager::GetFileFromArchive(archive, sNames.playerIntroduction_arc));
    mpLayout = RPSysLayout::create(NULL, accessor, sNames.playerIntroduction_00_brlyt);
    mpIn = mpLayout->createAnmObj(NULL, accessor, sNames.playerIntroduction_00_in_00_brlan);
    mpOut = mpLayout->createAnmObj(NULL, accessor, sNames.playerIntroduction_00_out_00_brlan);
    mpOn = mpLayout->createAnmObj(NULL, accessor, sNames.playerIntroduction_00_onLED_00_brlan);
    mpOff = mpLayout->createAnmObj(NULL, accessor, sNames.playerIntroduction_00_offLED_00_brlan);
    mpPanes[1] = mpLayout->findPane(sNames.P_P1LED_00);
    mpPanes[2] = mpLayout->findPane(sNames.P_P2LED_00);
    mpPanes[3] = mpLayout->findPane(sNames.P_P3LED_00);
    mpPanes[4] = mpLayout->findPane(sNames.P_P4LED_00);
    mpPanes[5] = mpLayout->findPane(sNames.N_medal_00);
    mpPanes[6] = mpLayout->findPane(sNames.P_medalC_00);
    mpPanes[7] = mpLayout->findPane(sNames.P_medalS_00);
    mpPanes[8] = mpLayout->findPane(sNames.P_medalG_00);
    mpPanes[9] = mpLayout->findPane(sNames.P_medalP_00);
    mpPanes[10] = mpLayout->findPane(sNames.N_strap_00);
}

void RPSportsLytPlayerIntro::Reset() {
    mpLayout->unbindAllAnmObj();
    mState = Idle;
    mFrame = -1.0f;
    mVisible = false;
    mNotified = false;
    for (int i = 0; i < 3; ++i) {
        mpEffects[i]->forceKill();
    }
}

void RPSportsLytPlayerIntro::Calculate() {
    s32 player = RPSportsPlayerMgr::GetInstance()->GetCurrentPlayer();
    switch (mState) {
    case Idle:
        mVisible = false;
        break;
    case Start: {
        mpLayout->unbindAllAnmObj();
        mpLayout->bindAnmObj(mpIn);
        mpIn->play();
        RPSportsSkipAButton* skip = RPSportsBaseScene::GetInstance()->GetSkipAButton();
        s32 current = RPSportsPlayerMgr::GetInstance()->GetCurrentPlayer();
        skip->Reset();
        skip->DisableAllPlayers();
        skip->EnablePlayer(current);
        skip->Start(mpLayout->findPane(sNames.N_ABuPosition_00), 0.0f, 0.0f,
                    RPSportsSkipAButton::AllEnabledRemotes);
        int color = RPSportsPlayerMgr::GetInstance()->GetCurrentPlayer();
        mpLayout->findPicture(sNames.P_playerColor_00)->applyPlayerColor(color);
        RPSysMessage* message = RPSportsBaseScene::GetInstance()->GetMessage();
        RPSportsPlayer* p = RPSportsPlayerMgr::GetInstance()->GetPlayer(-1);
        const wchar_t* pro = p->GetProLabel();
        const wchar_t* name = p->GetName();
        mpLayout->findTextBox(sNames.T_pName_00)->setMessage(message, 0x73a0, 0, 2, name, pro);
        SetBestScore();
        SetMedal();
        RPSportsPlayerMgr* mgr = RPSportsPlayerMgr::GetInstance();
        if (mgr->GetRemoteNum() < mgr->GetPlayerNum()) {
            mpPanes[10]->SetVisible(true);
        } else {
            mpPanes[10]->SetVisible(false);
        }
        mState = Entering;
        mFrame = 0.0f;
    }
    case Entering:
        UpdateLEDs();
        mpLayout->calc();
        if (mpIn->isFinished()) {
            if (int(RPSportsPlayerMgr::GetInstance()->GetPlayer(-1)->GetTrainingMedal()) == 4) {
                for (int i = 0; i < 3; ++i) {
                    mpEffects[i]->create();
                }
            }
            fn_801D19DC(RPSportsBaseScene::GetInstance()->GetABPress(), player);
            mState = Waiting;
        }
        mVisible = true;
        break;
    case Waiting:
        RPSportsBaseScene::GetInstance()->GetSkipAButton()->DisableAllPlayers();
        UpdateLEDs();
        mpLayout->calc();
        if (!fn_801D1948(RPSportsBaseScene::GetInstance()->GetABPress())) {
            RPSportsBaseScene::GetInstance()->GetSkipAButton()->SetVisible(false);
            fn_801EE518(RPSportsBaseScene::GetInstance(), false);
        } else {
            RPSportsBaseScene::GetInstance()->GetSkipAButton()->SetVisible(true);
            fn_801EE518(RPSportsBaseScene::GetInstance(), true);
            RPSportsBaseScene::GetInstance()->GetSkipAButton()->EnablePlayer(player);
            if (RPSportsBaseScene::GetInstance()->GetSkipAButton()->IsFinished()) {
                mpLayout->unbindAllAnmObj();
                mpLayout->bindAnmObj(mpOut);
                mpOut->play();
                for (int i = 0; i < 3; ++i) {
                    mpEffects[i]->forceKill();
                }
                mState = Closing;
            }
        }
        mVisible = true;
        break;
    case Closing:
        mpLayout->calc();
        if (mpOut->isFinished()) {
            mState = Finished;
        }
        mVisible = true;
        break;
    case Finished:
        mVisible = false;
        break;
    }
    if (!mNotified) {
        if (mFrame > sNotifyFrame) {
            fn_801EE3C8(RPSportsBaseScene::GetInstance());
            mNotified = true;
        }
        if (mFrame >= 0.0f) {
            mFrame += 1.0f;
        }
    }
    if (mpPanes[5]) {
        const nw4r::math::MTX34& m = mpPanes[5]->GetGlobalMtx();
        nw4r::math::VEC3 pos(m._03, m._13, m._23);
        for (int i = 0; i < 3; ++i) {
            mpEffects[i]->setPos(pos);
            mpEffects[i]->update();
        }
    }
}

void RPSportsLytPlayerIntro::Draw() {
    if (mVisible) {
        mpLayout->draw();
    }
}

extern "C" void fn_801FBEB4(RPSportsLytPlayerIntro* intro) {
    if (intro->mState == RPSportsLytPlayerIntro::Idle) {
        intro->mState = RPSportsLytPlayerIntro::Start;
    }
}

bool RPSportsLytPlayerIntro::IsClosing() const {
    return mState >= Closing;
}

extern "C" bool fn_801FBE84(RPSportsLytPlayerIntro* intro) {
    return intro->mState == RPSportsLytPlayerIntro::Finished;
}

void RPSportsLytPlayerIntro::SetBestScore() {
    int sport = RPSportsBaseScene::GetInstance()->GetSport();
    int event = RPSportsStaticMem::GetInstance()->GetCurrentEvent();
    RPSportsPlayer* player = RPSportsPlayerMgr::GetInstance()->GetPlayer(-1);
    RPSysMessage* message = RPSportsBaseScene::GetInstance()->GetMessage();
    RPSportsScore score;
    score = player->GetTrainingBest();
    ScoreFormat* format;
    RPSysLytTextBox* box = mpLayout->findTextBox(sNames.T_bestRecord_00);
    format = sFormats;
    for (int i = 0; i < sFormatCount; ++format, ++i) {
        if (sport == format->sport && event == format->event) {
            u32 group = format->group;
            u32 index = format->index;
            int count = format->count;
            if (!fn_802068A4(&score, 0, sValue, 32, true)) {
                ++index;
            }
            if (count == 1) {
                box->setMessage(message, group, index, 1, sValue);
            } else {
                fn_802068A4(&score, 1, sSecondValue, 32, true);
                box->setMessage(message, group, index, 2, sValue, sSecondValue);
            }
        }
    }
    if (player->GetTrainingPlayCount() == 0) {
        box->SetVisible(false);
    } else {
        box->SetVisible(true);
    }
}

void RPSportsLytPlayerIntro::UpdateLEDs() {
    RPSportsPlayerMgr* mgr = RPSportsPlayerMgr::GetInstance();
    int remote = mgr->GetChannel(mgr->GetCurrentPlayer());
    int channel = EGG::CoreControllerMgr::instance()
                      ->getNthController(remote)->getChannelID();
    for (int i = 1; i <= 4; ++i) {
        RPSysLayout::unbindAnmObjToPane(mpOn, mpPanes[i]);
        RPSysLayout::unbindAnmObjToPane(mpOff, mpPanes[i]);
    }
    int led = 0;
    for (int i = 1; i <= 4; ++led, ++i) {
        if (led == channel) {
            RPSysLayout::bindAnmObjToPane(mpOn, mpPanes[i]);
        } else {
            RPSysLayout::bindAnmObjToPane(mpOff, mpPanes[i]);
        }
    }
}

void RPSportsLytPlayerIntro::SetMedal() {
    int medal = RPSportsPlayerMgr::GetInstance()->GetPlayer(-1)->GetTrainingMedal();
    if (medal == 0) {
        mpPanes[5]->SetVisible(false);
    } else {
        mpPanes[5]->SetVisible(true);
        for (int i = 0; i < 4; ++i) {
            if (i == medal - 1) {
                mpPanes[6 + i]->SetVisible(true);
            } else {
                mpPanes[6 + i]->SetVisible(false);
            }
        }
    }
}
