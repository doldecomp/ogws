#ifndef RP_KERNEL_CORECON_DB_H
#define RP_KERNEL_CORECON_DB_H
#include <Pack/types_pack.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief Controller memory Mii database
 */
class RPSysCoreconDB {
private:
    /**
     * @brief Database state
     */
    enum EState {
        cState_NotLoaded,   //!< No Mii data is available
        cState_LoadWaiting, //!< Data is being loaded
        cState_LoadFinish,  //!< Mii data is available
    };

private:
    //! Selected WPAD channel
    s32 mChannel; // at 0x0
    //! Database state
    EState mState; // at 0x4

public:
    /**
     * @brief Constructor
     *
     * @param chan Remote channel
     */
    explicit RPSysCoreconDB(s32 chan);

    /**
     * @brief Destructor
     */
    virtual ~RPSysCoreconDB(); // at 0x8

    /**
     * @brief Tests whether an error occurred while loading Mii data
     */
    BOOL isErrorOccured() const;

    /**
     * @brief Begins loading Mii data from the controller
     */
    void loadAsync();

    /**
     * @brief Tests whether the asynchronous loading has completed
     * @note Use @ref isErrorOccured to check for success.
     */
    BOOL isAsyncFinish() const;

    /**
     * @brief Updates this database's state
     */
    void calc();

    /**
     * @brief Gets the remote channel from which this database reads
     */
    s32 getChannel() const {
        return mChannel;
    }
};

//! @}

#endif
