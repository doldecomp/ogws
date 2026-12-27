#ifndef RP_SPORTS_COMMON_PLAYER_MGR_H
#define RP_SPORTS_COMMON_PLAYER_MGR_H
#include <Pack/RPSingleton.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerList.h>

class RPSportsPlayerMgr {
    RP_SINGLETON_DECL(RPSportsPlayerMgr);

public:
    void CreateKokeshis();
    void LoadResource();
    s32 GetPlayerNum() const;
    s32 GetRemoteNum() const;
    s32 GetCurrentPlayer() const;
    s32 GetChannel(s32 player) const;
    RPSportsPlayer* GetPlayer(s32 player);
    const wchar_t* GetProLabel(f32 skill) const;
    void IncrementTrainingPlayCount();
    void UpdateTrainingScore(const RPSportsScore& rScore, s32 player);
    RPSportsScore GetTrainingScore(s32 player);
    void SetSport(RPSportsPlayerData::ESport sport);
    void SetCurrentPlayer(s32 player);
    bool SaveAsync();
    bool IsAsyncFinish() const;

private:
    RPSportsPlayer* GetSubPlayer(s32 player);

    RPSportsPlayerList* mpPlayerList; // at 0x4
    s32 mCurrentPlayer;               // at 0x8
};

#endif
