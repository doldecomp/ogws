#ifndef RP_SPORTS_COMMON_PLAYER_H
#define RP_SPORTS_COMMON_PLAYER_H
#include <Pack/RPSystem/RPSportsPlayerData.h>

class RPSportsScore;
class RPSysPlayer;
class RPSysKokeshiIcon;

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

    const wchar_t* GetName() const;
    RPSysKokeshiIcon* GetIcon() const;
    RPSportsPlayerData::EHand GetHandPrimary() const;
    RPSportsPlayerData::EHand GetHandSecondary() const;
    bool IsPro() const;
    f32 GetSkillLevel(int index) const;
    void SetSkillLevel(f32 skill);
    RPTime16 GetStandardFirstDate() const;
    RPTime16 GetTrainingFirstDate() const;
    u16 GetStandardPlayCount() const;
    u16 GetTrainingPlayCount() const;
    u8 GetTrainingMedal() const;
    bool IsDefeatChampion() const;
    void AddStandardPlayCount(int amount);
    void IncrementTrainingPlayCount();
    void SetDefeatChampion();
    f32 GetTnsDifficulty() const;
    void SetTnsDifficulty(f32 value);
    f32 GetTnsSuccess() const;
    void SetTnsSuccess(f32 value);
    u8 GetBsbHomerunRunsBest() const;
    u8 GetBsbUchiwakeBest() const;
    u8 GetBsbRenzokuBest() const;
    u16 GetBowStandardBest() const;
    void SetBowStandardBest(u16 value);
    u8 GetBowPerfectCount() const;
    void SetBowPerfectCount(u8 value);
    s8 GetGolStandardBest(RPSportsPlayerData::ECourse course) const;
    void SetGolStandardBest(int value, RPSportsPlayerData::ECourse course);
    u8 GetGolAceCount() const;
    void SetGolAceCount(u8 value);
    bool GetFlag(int index) const;
    void SetFlag(int index, bool value);
    bool WasPro() const;
    u16 GetOriginalBowBest() const;
    s8 GetOriginalGolBest(RPSportsPlayerData::ECourse course) const;
    static const wchar_t* GetProLabel(f32 skill);
    const wchar_t* GetProLabel() const;
    void SetNewMedal(bool value) { mNewMedal = value; }
    bool HasNewMedal() const { return mNewMedal; }
    void SetNewBest(bool value) { mNewBest = value; }
    bool HasNewBest() const { return mNewBest; }
    void SetTrainingMedal(u8 medal);
    void SetTrainingMedal(u8 medal, RPSportsPlayerData::ESport sport,
                          RPSportsPlayerData::EGame game);
    void SetTrainingValue(u16 value) DECOMP_DONT_INLINE;
    void SetTrainingBest(const RPSportsScore& rScore);
    RPSportsScore GetTrainingBest() const;
    RPSportsScore GetOriginalTrainingBest() const;
    RPSportsScore GetTrainingBest(RPSportsPlayerData* pData) const;

private:
    void SetBsbHomerunRunsBest(u8 value) {
        GetData()->setBsbHomerunRunsBest(value);
    }
    void SetBsbHomerunDistBest(u16 value) {
        GetData()->setBsbHomerunDistBest(value);
    }
    void SetBsbUchiwakeBest(u8 value) {
        GetData()->setBsbUchiwakeBest(value);
    }
    void SetBsbRenzokuBest(u8 value) {
        GetData()->setBsbRenzokuBest(value);
    }
    u8 GetBsbHomerunRunsBest(RPSportsPlayerData* pData) const {
        return pData->getBsbHomerunRunsBest();
    }
    u16 GetBsbHomerunDistBest(RPSportsPlayerData* pData) const {
        return pData->getBsbHomerunDistBest();
    }
    u8 GetBsbUchiwakeBest(RPSportsPlayerData* pData) const {
        return pData->getBsbUchiwakeBest();
    }
    u8 GetBsbRenzokuBest(RPSportsPlayerData* pData) const {
        return pData->getBsbRenzokuBest();
    }
    bool HasAllMedals(int medal) const;
    u16 GetTrainingValue(RPSportsPlayerData* pData) const;

    RPSportsPlayerData* GetData() const;
    RPSportsPlayerData::EGame GetEvent() const;

    RPSportsPlayerData::ESport mSport; // at 0x4
    const RPSysPlayer* mpPlayer;       // at 0x8
    RPSysKokeshiIcon* mpIcon;          // at 0xC
    s32 mIndex;                        // at 0x10
    u32 mUnk14;
    RPSportsPlayerData* mpOriginal; // at 0x18
    RPSportsPlayerData* mpGuest;    // at 0x1C
    u32 mUnk20;
    u32 mUnk24;
    bool mNewMedal;
    bool mNewBest;
    bool mFlags[10];       // at 0x2A
    bool mNewAllMedals[5]; // at 0x34
    bool mNewChampion;     // at 0x39
    bool mUnk3A;
};

#endif
