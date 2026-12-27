#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsScore.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>

extern "C" int fn_80206E1C(const RPSportsScore* pScore);

RPSportsPlayerMgr* RPSportsPlayerMgr::spInstance = NULL;

void RPSportsPlayerMgr::CreateInstance() {
    spInstance = new RPSportsPlayerMgr();
}

void RPSportsPlayerMgr::DestroyInstance() {
    delete spInstance;
    spInstance = NULL;
}

inline RPSportsPlayerMgr::RPSportsPlayerMgr()
    : mpPlayerList(NULL), mCurrentPlayer(0) {
    mpPlayerList = new RPSportsPlayerList();
}

RPSportsPlayerMgr::~RPSportsPlayerMgr() {}

void RPSportsPlayerMgr::CreateKokeshis() {
    mpPlayerList->CreateKokeshis();
}

void RPSportsPlayerMgr::LoadResource() {
    mpPlayerList->LoadResource();
}

s32 RPSportsPlayerMgr::GetPlayerNum() const {
    return RPSysPlayerMgr::GetInstance()->getPlayerNum();
}

s32 RPSportsPlayerMgr::GetRemoteNum() const {
    return RPSysPlayerMgr::GetInstance()->getRemoteNum();
}

s32 RPSportsPlayerMgr::GetCurrentPlayer() const {
    return mCurrentPlayer;
}

s32 RPSportsPlayerMgr::GetChannel(s32 player) const {
    RPSysPlayerMgr* pManager = RPSysPlayerMgr::GetInstance();
    if (pManager->getPlayerNum() <= player) {
        player = 0;
    }
    return pManager->getChannel(player);
}

RPSportsPlayer* RPSportsPlayerMgr::GetPlayer(s32 player) {
    if (player < 0) {
        return mpPlayerList->GetPlayer(mCurrentPlayer);
    }
    if (GetPlayerNum() <= player) {
        player = 0;
    }
    return mpPlayerList->GetPlayer(player);
}

inline RPSportsPlayer* RPSportsPlayerMgr::GetSubPlayer(s32 player) {
    if (player < 0) {
        return mpPlayerList->GetSubPlayer(mCurrentPlayer);
    }
    if (GetPlayerNum() <= player) {
        player = 0;
    }
    return mpPlayerList->GetSubPlayer(player);
}

const wchar_t* RPSportsPlayerMgr::GetProLabel(f32 skill) const {
    return RPSportsPlayer::GetProLabel(skill);
}

void RPSportsPlayerMgr::IncrementTrainingPlayCount() {
    GetPlayer(-1)->IncrementTrainingPlayCount();
}

void RPSportsPlayerMgr::UpdateTrainingScore(const RPSportsScore& rScore,
                                            s32 player) {
    RPSportsPlayer* pSub = GetSubPlayer(player);
    RPSportsPlayer* pPlayer = GetPlayer(player);
    RPSportsScore score(rScore);
    pSub->SetTrainingBest(score);

    RPSportsScore previous;
    previous = pPlayer->GetTrainingBest();
    RPSportsScore best;
    pPlayer->SetNewBest(previous.SelectBest(score, &best));
    pPlayer->SetTrainingBest(best);

    int medal = fn_80206E1C(&best);
    if (medal > pPlayer->GetTrainingMedal()) {
        pPlayer->SetNewMedal(true);
        pPlayer->SetTrainingMedal(medal);
    } else {
        pPlayer->SetNewMedal(false);
    }
}

RPSportsScore RPSportsPlayerMgr::GetTrainingScore(s32 player) {
    return GetSubPlayer(player)->GetTrainingBest();
}

void RPSportsPlayerMgr::SetSport(RPSportsPlayerData::ESport sport) {
    mpPlayerList->SetSport(sport);
}

void RPSportsPlayerMgr::SetCurrentPlayer(s32 player) {
    mCurrentPlayer = player;
}

bool RPSportsPlayerMgr::SaveAsync() {
    mpPlayerList->SaveAllData();
    return mpPlayerList->SaveAsync();
}

bool RPSportsPlayerMgr::IsAsyncFinish() const {
    return mpPlayerList->IsAsyncFinish();
}
