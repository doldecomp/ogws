#include <Pack/RPAssert.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <RVLFaceLib/RVLFaceLibInternal.h>

/**
 * @brief Constructor
 *
 * @param pGenInfo Middle DB generation parameters
 */
RPSysMiddleDB::RPSysMiddleDB(const RPSysMiddleDBGenInfo* pGenInfo) {
    RP_ASSERT(pGenInfo != NULL);
    RP_ASSERT(pGenInfo->GetNum() > 0);

    mNum = pGenInfo->GetNum();
    mStoredNum = 0;
    mCurrentIndex = 0;

    u32 middleBufSize = RFLGetMiddleDBBufferSize(pGenInfo->GetNum());

    switch (pGenInfo->GetType()) {
    case RFLMiddleDBType_HiddenRandom:
    case RFLMiddleDBType_HiddenNewer:
    case RFLMiddleDBType_HiddenOlder: {
        u8* pHiddenBuf = new u8[middleBufSize];
        RP_ASSERT(pHiddenBuf != NULL);

        mpHiddenDB = new RFLMiddleDB();
        RP_ASSERT(mpHiddenDB != NULL);

        RFLInitMiddleDB(mpHiddenDB, pGenInfo->GetType(), pHiddenBuf,
                        pGenInfo->GetNum());

        RFLSetMiddleDBHiddenMask(mpHiddenDB, pGenInfo->GetGenderMask());

        switch (RFLUpdateMiddleDBAsync(mpHiddenDB)) {
        case RFLErrcode_DBNodata: {
            mStoredNum = 0;
            break;
        }

        case RFLErrcode_Busy: {
            break;
        }

        default: {
            mStoredNum = 0;
            break;
        }
        }

        switch (RFLWaitAsync()) {
        case RFLErrcode_Success:
        case RFLErrcode_DBNodata: {
            mStoredNum = RFLGetMiddleDBStoredSize(mpHiddenDB);
            break;
        }

        case RFLErrcode_NANDCommandfail:
        case RFLErrcode_Fatal:
        case RFLErrcode_Broken: {
            mStoredNum = 0;
            break;
        }

        default: {
            mStoredNum = 0;
            break;
        }
        }

        break;
    }

    case RFLMiddleDBType_UserSet: {
        RPSysAppMiiManager* pMiiManager = pGenInfo->GetMiiManager();
        RP_ASSERT(pMiiManager != NULL);

        u8* pUserSetBuf = new u8[middleBufSize];
        mpHiddenDB = new RFLMiddleDB();

        RFLInitMiddleDB(mpHiddenDB, pGenInfo->GetType(), pUserSetBuf,
                        pGenInfo->GetNum());

        u16 userSetSize = pGenInfo->GetNum();
        if (userSetSize >= pMiiManager->GetNumData()) {
            userSetSize = pMiiManager->GetNumData();
        }

        for (u16 i = 0; i < userSetSize; i++) {
            RPSysProjectLocal* pProjectLocal =
                RP_GET_INSTANCE(RPSysProjectLocal);

            RP_ASSERT(pProjectLocal != NULL);

            // Only Wii Sports uses character data (no checksum)
            if (pProjectLocal->getPackType() ==
                RPSysSceneCreator::cPackType_SportsPack) {

                const RFLCharData* pCharData = pMiiManager->GetCharData(i);
                RP_ASSERT(pCharData != NULL);

                RFLErrcode err = RFLiAddMiddleDBUserData(mpHiddenDB, pCharData);
                RP_ASSERT(err == RFLErrcode_Success);
            } else {
                const RFLStoreData* pStoreData = pMiiManager->GetStoreData(i);
                RP_ASSERT(pStoreData != NULL);

                RFLErrcode err =
                    RFLAddMiddleDBStoreData(mpHiddenDB, pStoreData);
                RP_ASSERT(err == RFLErrcode_Success);
            }
        }

        mStoredNum = RFLGetMiddleDBStoredSize(mpHiddenDB);
        break;
    }

    default: {
        mpHiddenDB = NULL;
        break;
    }
    }

    u32 randomBufSize = RFLGetMiddleDBBufferSize(mNum);

    u8* pRandomBuf = new u8[randomBufSize];
    RP_ASSERT(pRandomBuf != NULL);

    mpRandomDB = new RFLMiddleDB();
    RP_ASSERT(mpRandomDB != NULL);

    u16 randomSize = pGenInfo->GetNum();
    if (randomSize > RFL_DATABASE_SIZE) {
        randomSize = RFL_DATABASE_SIZE;
    }

    RFLInitMiddleDB(mpRandomDB, RFLMiddleDBType_Random, pRandomBuf, randomSize);

    RFLSetMiddleDBRandomMask(mpRandomDB, pGenInfo->GetGenderMask(),
                             pGenInfo->GetAgeMask(), pGenInfo->GetRaceMask());

    RFLUpdateMiddleDBAsync(mpRandomDB);
}

/**
 * @brief Destructor
 */
RPSysMiddleDB::~RPSysMiddleDB() {}

/**
 * @brief Increments the current database index
 * @details The index will wrap around the highest value.
 */
void RPSysMiddleDB::IncrementCurrentIndex() {
    mCurrentIndex++;

    if (mNum <= mCurrentIndex) {
        mCurrentIndex = 0;
    }
}

/**
 * @brief Gets the RFL parameters necessary to access the specified Mii
 * @details This function uses the random DB when given invalid input.
 *
 * @param index Database index
 * @param ppRFLMiddleDB Middle DB to use with RFL
 * @param pRFLIndex Database index to use with RFL
 */
void RPSysMiddleDB::GetRFLMiddleDB(u16 index, RFLMiddleDB** ppRFLMiddleDB,
                                   u16* pRFLIndex) {
    RP_ASSERT(index < mNum);
    RP_ASSERT(ppRFLMiddleDB != NULL);
    RP_ASSERT(pRFLIndex != NULL);

    if (mStoredNum > index) {
        *ppRFLMiddleDB = mpHiddenDB;
        *pRFLIndex = index;
    } else {
        *ppRFLMiddleDB = mpRandomDB;
        *pRFLIndex =
            (index - mStoredNum) % RFLGetMiddleDBStoredSize(mpRandomDB);
    }
}
