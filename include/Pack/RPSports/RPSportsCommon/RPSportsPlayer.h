#ifndef RP_SPORTS_COMMON_PLAYER_H
#define RP_SPORTS_COMMON_PLAYER_H
#include <Pack/RPSystem/RPSportsPlayerData.h>

class RPSysPlayer;

class RPSportsPlayer {
public:
    RPSportsPlayer();
    virtual ~RPSportsPlayer();
    virtual void CreateKokeshi();
    virtual void LoadResource();

    void Init(const RPSysPlayer* pPlayer, s32 index);

    void SetSport(RPSportsPlayerData::ESport sport) {
        mSport = sport;
    }

private:
    RPSportsPlayerData::ESport mSport; // at 0x4
    char unk08[0x3C - 0x8];
};

#endif
