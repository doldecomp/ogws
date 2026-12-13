#include <Pack/RPSports/RPTnsScene/RPTnsGameConfig.h>

#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSystem.h>

#include <egg/core.h>

extern RPSportsBaseScene* lbl_804BF730;
extern void* lbl_804BF740;
extern "C" s32 fn_801F9410(void*);

s32 RPTnsGameConfig::sPlayerSlots[5];

RP_SINGLETON_IMPL(RPTnsGameConfig);

RPTnsGameConfig::RPTnsGameConfig()
    : unk4(4),
      mGameMode(0),
      unkC(1),
      unk10(0),
      unk14(0),
      mPlayMode(0),
      mMatchType(1),
      mPlayerNum(4),
      unk28(0) {
    s32 sceneMode = *reinterpret_cast<s32*>(
        reinterpret_cast<u8*>(lbl_804BF730) + 0x44);

    if (sceneMode == 2) {
        mGameMode = EGameMode_Match;
    } else {
        switch (sceneMode) {
        case 0:
            mMatchType = 0;
            break;
        case 1:
            mMatchType = 1;
            break;
        }

        s32 trainingType = *reinterpret_cast<s32*>(
            reinterpret_cast<u8*>(lbl_804BF730) + 0x48);
        switch (trainingType) {
        case 0:
            mGameMode = EGameMode_Training_ReturningBalls;
            break;
        case 1:
            mGameMode = EGameMode_Training_TimingYourSwing;
            break;
        case 2:
            mGameMode = EGameMode_Training_TargetPractice;
            break;
        }
    }

    switch (mGameMode) {
    case EGameMode_Training_ReturningBalls:
    case EGameMode_Training_TimingYourSwing:
    case EGameMode_Training_TargetPractice:
        mCourtType = ECourtType_Blue;
        break;
    case EGameMode_Match: {
        // Easter egg: holding button 2 on any Wii Remote loads the blue court
        if ((EGG::CoreControllerMgr::instance()
                 ->getNthController(0)
                 ->down(EGG::cCORE_BUTTON_2) |
             EGG::CoreControllerMgr::instance()
                 ->getNthController(1)
                 ->down(EGG::cCORE_BUTTON_2) |
             EGG::CoreControllerMgr::instance()
                 ->getNthController(2)
                 ->down(EGG::cCORE_BUTTON_2) |
             EGG::CoreControllerMgr::instance()
                 ->getNthController(3)
                 ->down(EGG::cCORE_BUTTON_2)) != 0) {
            mCourtType = ECourtType_Blue;
        } else {
            mCourtType = ECourtType_Green;
        }
        break;
    }
    }

    mPlayerNum = fn_801F9410(lbl_804BF740);

    if (lbl_804BF730->getCreatorSceneID() !=
        RPSysSceneCreator::ESceneID_RPTnsScene) {
        sPlayerSlots[0] = 0;
        sPlayerSlots[1] = 0;
        sPlayerSlots[2] = 0;
        sPlayerSlots[3] = 0;
        sPlayerSlots[4] = 0;

        switch (mPlayerNum) {
        case 1:
            sPlayerSlots[0] = 1;
            sPlayerSlots[2] = 1;
            break;
        case 2:
            sPlayerSlots[0] = 1;
            sPlayerSlots[1] = 2;
            sPlayerSlots[2] = 1;
            sPlayerSlots[3] = 2;
            break;
        case 3:
            sPlayerSlots[0] = 1;
            sPlayerSlots[1] = 2;
            sPlayerSlots[2] = 1;
            sPlayerSlots[3] = 3;
            break;
        case 4:
            sPlayerSlots[0] = 1;
            sPlayerSlots[1] = 2;
            sPlayerSlots[2] = 4;
            sPlayerSlots[3] = 3;
            break;
        }
    }
}

RPTnsGameConfig::~RPTnsGameConfig() {}

void RPTnsGameConfig::Reset() {
    switch (mGameMode) {
    case EGameMode_Match:
        mPlayMode = 0;
        break;
    case EGameMode_Training_ReturningBalls:
        mPlayMode = 2;
        break;
    case EGameMode_Training_TimingYourSwing:
        mPlayMode = 3;
        break;
    case EGameMode_Training_TargetPractice:
        mPlayMode = 4;
        break;
    }
}
