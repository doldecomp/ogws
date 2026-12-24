#ifndef RP_KERNEL_PAIRING_MGR_H
#define RP_KERNEL_PAIRING_MGR_H
#include <Pack/types_pack.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief Controller pairing manager
 */
class RPSysPairingMgr {
public:
    /**
     * @brief Constructor
     */
    RPSysPairingMgr();

    /**
     * @brief Updates the this manager's state
     */
    void calc();

    /**
     * @brief Sets whether pairing is enabled
     *
     * @param enabled Whether to enable pairing
     */
    void setEnabled(bool enabled) {
        mIsEnabled = enabled;
    }

private:
    /**
     * @brief Pairing state
     */
    enum EState {
        cState_SyncStart, //!< Begin sync search
        cState_SyncStop,  //!< End sync search
        cState_SyncWait,  //!< Wait for results
    };

private:
    /**
     * @brief WPAD simple sync callback
     *
     * @param result WPAD sync result
     * @param num Number of synced controllers
     */
    static void simpleSyncCallback(s32 result, s32 num);

private:
    //! Whether a sync attempt is in progress
    static bool sIsBusySync;

    //! Current pairing state
    EState mState; // at 0x0
    //! Whether pairing is enabled
    bool mIsEnabled; // at 0x4
};

//! @}

#endif
