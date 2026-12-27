#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerList.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>

RPSportsPlayerList::RPSportsPlayerList()
    : mSport(RPSportsPlayerData::ESport_Bsb), mpPlayers(NULL),
      mpSubPlayers(NULL) {
    mpPlayers = new RPSportsPlayer[MaxPlayers];
    mpSubPlayers = new RPSportsPlayer[MaxPlayers];

    RPSysPlayerMgr* pManager = RPSysPlayerMgr::GetInstance();
    s32 count = pManager->getPlayerNum();
    for (s32 i = 0; i < MaxPlayers; ++i) {
        if (i < count) {
            const RPSysPlayer* pPlayer = pManager->getPlayer(i);
            mpPlayers[i].Init(pPlayer, i);
        } else {
            mpPlayers[i].Init(NULL, i);
        }
        mpSubPlayers[i].Init(NULL, i);
    }
}

RPSportsPlayerList::~RPSportsPlayerList() {}

void RPSportsPlayerList::CreateKokeshis() {
    for (s32 i = 0; i < MaxPlayers; ++i) {
        mpPlayers[i].CreateKokeshi();
    }
}

void RPSportsPlayerList::LoadResource() {
    for (s32 i = 0; i < MaxPlayers; ++i) {
        mpPlayers[i].LoadResource();
    }
}

RPSportsPlayer* RPSportsPlayerList::GetPlayer(s32 index) {
    return &mpPlayers[index];
}

RPSportsPlayer* RPSportsPlayerList::GetSubPlayer(s32 index) {
    return &mpSubPlayers[index];
}

void RPSportsPlayerList::SetSport(RPSportsPlayerData::ESport sport) {
    mSport = sport;
    for (s32 i = 0; i < MaxPlayers; ++i) {
        mpPlayers[i].SetSport(sport);
        mpSubPlayers[i].SetSport(sport);
    }
}

void RPSportsPlayerList::SaveAllData() {
    RPSysPlayerMgr::GetInstance()->saveAllData();
}

bool RPSportsPlayerList::SaveAsync() {
    return RPSysSaveDataMgr::GetInstance()->saveAsync();
}

bool RPSportsPlayerList::IsAsyncFinish() const {
    return RPSysSaveDataMgr::GetInstance()->isAsyncFinish();
}
