#include <Pack/RPAssert.h>
#include <Pack/RPKernel.h>

#include <RVLFaceLib.h>

/**
 * @brief Constructor
 *
 * @param chan Remote channel
 */
RPSysCoreconDB::RPSysCoreconDB(s32 chan) : mChannel(chan) {
    RP_ASSERT(chan < RP_MAX_CONTROLLERS);
    mState = cState_NotLoaded;
}

/**
 * @brief Destructor
 */
RPSysCoreconDB::~RPSysCoreconDB() {}

/**
 * @brief Tests whether an error occurred while loading Mii data
 */
BOOL RPSysCoreconDB::isErrorOccured() const {
    return mState != cState_LoadFinish ? TRUE : FALSE;
}

/**
 * @brief Begins loading Mii data from the controller
 */
void RPSysCoreconDB::loadAsync() {
    if (mState == cState_LoadWaiting) {
        return;
    }

    mState = cState_LoadWaiting;

    switch (RFLLoadControllerAsync(mChannel)) {
    case RFLErrcode_Controllerfail: {
        mState = cState_NotLoaded;
        break;
    }

    case RFLErrcode_Busy: {
        break;
    }

    default: {
        RP_PANIC("RFLLoadControllerAsync : Unknown error code!\n");
        mState = cState_NotLoaded;
        break;
    }
    }
}

/**
 * @brief Tests whether the asynchronous loading has completed
 * @note Use @ref isErrorOccured to check for success.
 */
BOOL RPSysCoreconDB::isAsyncFinish() const {
    return mState != cState_LoadWaiting ? TRUE : FALSE;
}

/**
 * @brief Updates this database's state
 */
void RPSysCoreconDB::calc() {
    switch (mState) {
    case cState_NotLoaded: {
        break;
    }

    case cState_LoadWaiting: {
        RFLErrcode err = RFLGetAsyncStatus();

        switch (err) {
        case RFLErrcode_Success:
        case RFLErrcode_NANDCommandfail: {
            RP_ASSERT(err == RFLErrcode_Success);
            mState = cState_LoadFinish;
            break;
        }

        case RFLErrcode_Loadfail:
        case RFLErrcode_Controllerfail: {
            mState = cState_NotLoaded;
            break;
        }

        case RFLErrcode_Busy: {
            break;
        }

        default: {
            mState = cState_NotLoaded;
            break;
        }
        }

        break;
    }

    case cState_LoadFinish: {
        break;
    }
    }
}
