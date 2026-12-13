#ifndef RP_SPORTS_TNS_GAME_CONFIG_H
#define RP_SPORTS_TNS_GAME_CONFIG_H
#include <Pack/types_pack.h>

#include <Pack/RPSingleton.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Sports Pack Tennis game mode & court configuration
 */
class RPTnsGameConfig {
    RP_SINGLETON_DECL(RPTnsGameConfig);

public:
    enum EGameMode {
        EGameMode_Match = 0,
        EGameMode_Training_ReturningBalls = 1,
        EGameMode_Training_TimingYourSwing = 2,
        EGameMode_Training_TargetPractice = 3,
    };

    enum ECourtType {
        ECourtType_Green = 0, //!< Standard grass court (tns_Field_a)
        ECourtType_Blue = 1,  //!< Training / Easter-egg blue court (tns_Field_b)
    };

public:
    void Reset();

    s32 GetGameMode() const {
        return mGameMode;
    }

    s32 GetCourtType() const {
        return mCourtType;
    }

    static s32 sPlayerSlots[5];

private:
    s32 unk4;
    s32 mGameMode;   // at 0x8
    s32 unkC;        // at 0xC
    s32 unk10;       // at 0x10
    s32 unk14;       // at 0x14
    s32 mPlayMode;   // at 0x18
    s32 mMatchType;  // at 0x1C
    s32 mCourtType;  // at 0x20
    s32 mPlayerNum;  // at 0x24
    s32 unk28;       // at 0x28
};

//! @}

#endif
