#include <Pack/RPSports/RPSportsCommon/RPSportsCpuData.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPKernel/RPSysMiddleDBGenInfo.h>

RPSportsCpuData::RPSportsCpuData() {
    mpRecords = NULL;
    mpPlayers = new Player[Count];

    RPSportsAppMiiManager* pManager =
        RPSysResourceManager::GetInstance()->GetAppMiiManager();
    RPSysMiddleDBGenInfo info;
    info.SetType(RFLMiddleDBType_UserSet);
    info.SetNum(Count);
    info.SetMiiManager(pManager);
    mpMiddleDB = new RPSysMiddleDB(&info);
}

void RPSportsCpuData::LoadResource(EGG::Archive* pArchive) {
    mpRecords = static_cast<const Record*>(
        RPSysResourceManager::GetFileFromArchive(pArchive, "cpuData.bin"));
    int i = Count - 1;
    do {
        mpPlayers[i].mpRecord = &mpRecords[i];
        mpPlayers[i].mIndex = i;
    } while (--i >= 0);
}

RPSportsCpuData::Player* RPSportsCpuData::GetPlayer(s32 index) {
    return &mpPlayers[index];
}

RPSportsCpuData::Player* RPSportsCpuData::FindTennisPlayer(s32 rank) {
    Player* pPlayer = &mpPlayers[Count - 1];
    do {
        if (rank == pPlayer->GetTennisRank()) {
            return pPlayer;
        }
    } while (--pPlayer >= mpPlayers);
    return NULL;
}

RPSportsCpuData::Player* RPSportsCpuData::FindBaseballPlayer(s32 rank) {
    Player* pPlayer = &mpPlayers[Count - 1];
    do {
        if (rank == pPlayer->GetBaseballRank()) {
            return pPlayer;
        }
    } while (--pPlayer >= mpPlayers);
    return NULL;
}

RPSportsCpuData::Player* RPSportsCpuData::FindBoxingPlayer(s32 rank) {
    Player* pPlayer = &mpPlayers[Count - 1];
    do {
        if (rank == pPlayer->GetBoxingRank()) {
            return pPlayer;
        }
    } while (--pPlayer >= mpPlayers);
    return NULL;
}

s32 RPSportsCpuData::GetCount() const {
    return Count;
}

RPSportsCpuData::Player::Player() : mpRecord(NULL), mIndex(0) {}

s32 RPSportsCpuData::Player::GetIndex() const {
    return mIndex;
}

s32 RPSportsCpuData::Player::GetTennisHand() const {
    return mpRecord->tennisHand;
}

s32 RPSportsCpuData::Player::GetBaseballHand() const {
    return mpRecord->baseballHand;
}

s32 RPSportsCpuData::Player::GetPitchHand() const {
    return mpRecord->baseballPitch & 1;
}

s32 RPSportsCpuData::Player::GetPitchStyle() const {
    return mpRecord->baseballPitch >> 1;
}

s32 RPSportsCpuData::Player::GetBoxingHand() const {
    return mpRecord->boxingHand;
}

s32 RPSportsCpuData::Player::GetTennisRank() const {
    return mpRecord->tennisRank;
}

s32 RPSportsCpuData::Player::GetBaseballRank() const {
    return mpRecord->baseballRank;
}

s32 RPSportsCpuData::Player::GetBoxingRank() const {
    return mpRecord->boxingRank;
}

const wchar_t* RPSportsCpuData::Player::GetName() const {
    return RPSportsBaseScene::GetInstance()->GetMessage()->GetMsg(19000, mIndex);
}
