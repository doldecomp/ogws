#ifndef RP_SPORTS_COMMON_PLAYER_LIST_H
#define RP_SPORTS_COMMON_PLAYER_LIST_H
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayer.h>

class RPSportsPlayerList {
public:
    enum { MaxPlayers = 4 };

    RPSportsPlayerList();
    virtual ~RPSportsPlayerList();
    virtual void CreateKokeshis();
    virtual void LoadResource();

    RPSportsPlayer* GetPlayer(s32 index);
    RPSportsPlayer* GetSubPlayer(s32 index);
    void SetSport(RPSportsPlayerData::ESport sport);
    void SaveAllData();
    bool SaveAsync();
    bool IsAsyncFinish() const;

private:
    RPSportsPlayerData::ESport mSport; // at 0x4
    RPSportsPlayer* mpPlayers;         // at 0x8
    RPSportsPlayer* mpSubPlayers;      // at 0xC
};

#endif
