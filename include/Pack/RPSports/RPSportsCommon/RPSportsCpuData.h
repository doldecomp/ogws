#ifndef RP_SPORTS_COMMON_CPU_DATA_H
#define RP_SPORTS_COMMON_CPU_DATA_H
#include <Pack/types_pack.h>
#include <egg/core.h>

class RPSysMiddleDB;

class RPSportsCpuData {
public:
    enum { Count = 60 };

    struct Record {
        s32 baseballHand;
        s32 baseballPitch;
        s32 baseballRank;
        s32 boxingHand;
        s32 boxingRank;
        s32 unk14[3];
        s32 tennisHand;
        s32 tennisRank;
    };

    class Player {
    public:
        Player();

        s32 GetIndex() const;
        s32 GetTennisHand() const;
        s32 GetBaseballHand() const;
        s32 GetPitchHand() const;
        s32 GetPitchStyle() const;
        s32 GetBoxingHand() const;
        s32 GetTennisRank() const DECOMP_DONT_INLINE;
        s32 GetBaseballRank() const DECOMP_DONT_INLINE;
        s32 GetBoxingRank() const DECOMP_DONT_INLINE;
        const wchar_t* GetName() const;

    private:
        friend class RPSportsCpuData;
        const Record* mpRecord;
        s32 mIndex;
    };

    RPSportsCpuData();
    void LoadResource(EGG::Archive* pArchive);
    Player* GetPlayer(s32 index);
    Player* FindTennisPlayer(s32 rank);
    Player* FindBaseballPlayer(s32 rank);
    Player* FindBoxingPlayer(s32 rank);
    s32 GetCount() const;
    RPSysMiddleDB* GetMiddleDB() const { return mpMiddleDB; }

private:
    const Record* mpRecords;
    Player* mpPlayers;
    RPSysMiddleDB* mpMiddleDB;
};

#endif
