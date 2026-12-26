#include <Pack/RPAssert.h>
#include <Pack/RPKernel.h>
#include <Pack/RPUtility.h>

#include <RVLFaceLib.h>

#include <cwchar>

/**
 * @brief Constructor
 *
 * @param pGenInfo Mii generation parameters
 */
RPSysAvatar::RPSysAvatar(const RPSysKokeshiGenInfo* pGenInfo) {
    RP_ASSERT(pGenInfo != NULL);
    RP_ASSERT(pGenInfo->GetGenType() < RPSysKokeshiManager::cGenType_Invalid);

    mGenInfo = *pGenInfo;
}

/**
 * @brief Destructor
 */
RPSysAvatar::~RPSysAvatar() {}

/**
 * @brief Loads the assets necessary for this avatar
 *
 * @param pOverloadInfo Overload parameters
 */
void RPSysAvatar::LoadResource(const RPSysKokeshiOverloadInfo* pOverloadInfo) {
    if (pOverloadInfo != NULL) {
        mOverloadInfo = *pOverloadInfo;
    }
}

/**
 * @brief Gets the favorite color of this avatar
 */
GXColor RPSysAvatar::GetFavoriteColor() const {
    return RFLGetFavoriteColor(
        static_cast<RFLFavoriteColor>(mAdditionalInfo.color));
}

/**
 * @brief Performs post-constructor initialization
 */
void RPSysAvatar::Construct() {}

/**
 * @brief Registers this avatar with the kokeshi manager
 */
void RPSysAvatar::Setup() {
    RPSysKokeshiManager* pKokeshiManager = RP_GET_INSTANCE(RPSysKokeshiManager);
    RP_ASSERT(pKokeshiManager != NULL);

    RPSysKokeshiLocation location = mGenInfo.GetLocation();
    pKokeshiManager->GetAdditionalInfo(location, &mAdditionalInfo);

    // Guest names are not part of the character data
    if (location.GetDataSource() == RFLDataSource_Default) {
        RP_ASSERT(std::wcslen(pKokeshiManager->GetGuestName(location.GetIndex())) <= RFL_NAME_LEN);

        std::wcscpy(mAdditionalInfo.name,
                    pKokeshiManager->GetGuestName(location.GetIndex()));
    }

    // Middle database Miis have their physical appearance randomized
    if (location.GetDataSource() == RFLDataSource_Middle) {
        RPSysMiddleDB* pMiddleDB = location.GetMiddleDB();
        RP_ASSERT(pMiddleDB != NULL);

        if (pMiddleDB->GetStoredNum() <= location.GetIndex()) {
            mAdditionalInfo.height = RPUtlRandom::getU32(RFL_MAX_BODY_HEIGHT);
            mAdditionalInfo.build = RPUtlRandom::getU32(RFL_MAX_BODY_BUILD);
        }
    }

    pKokeshiManager->RegistLocation(location);
}
