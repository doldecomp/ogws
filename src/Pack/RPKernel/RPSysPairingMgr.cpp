#include <Pack/RPKernel.h>

#include <revolution/WPAD.h>

/**
 * @brief Whether a sync attempt is in progress
 */
bool RPSysPairingMgr::sIsBusySync = false;

/**
 * @brief WPAD simple sync callback
 *
 * @param result WPAD sync result
 * @param num Number of synced controllers
 */
void RPSysPairingMgr::simpleSyncCallback(s32 result, s32 /* num*/) {
    switch (result) {
    case WPAD_SYNC_WAITING: {
        break;
    }

    case WPAD_SYNC_BUSY: {
        sIsBusySync = false;
        break;
    }

    case WPAD_SYNC_DONE: {
        sIsBusySync = false;
        break;
    }

    default: {
        break;
    }
    }
}

/**
 * @brief Constructor
 */
RPSysPairingMgr::RPSysPairingMgr()
    : mState(cState_SyncStart), mIsEnabled(false) {

    WPADSetSimpleSyncCallback(simpleSyncCallback);
}

/**
 * @brief Updates the this manager's state
 */
void RPSysPairingMgr::calc() {
    switch (mState) {
    case cState_SyncStart: {
        if (!mIsEnabled) {
            break;
        }

        if (WPADStartSimpleSync()) {
            mState = cState_SyncStop;
            sIsBusySync = true;
        }
        break;
    }

    case cState_SyncStop: {
        if (mIsEnabled) {
            break;
        }

        if (WPADStopSimpleSync()) {
            mState = cState_SyncWait;
        }
        break;
    }

    case cState_SyncWait: {
        if (!sIsBusySync) {
            mState = cState_SyncStart;
        }
        break;
    }
    }
}
