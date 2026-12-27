#ifndef RP_KERNEL_MIDDLE_DB_H
#define RP_KERNEL_MIDDLE_DB_H
#include <Pack/types_pack.h>

#include <RVLFaceLib.h>

//! @addtogroup rp_kernel
//! @{

// Forward declarations
class RPSysMiddleDBGenInfo;

/**
 * @brief In-memory Mii database
 */
class RPSysMiddleDB {
private:
    //! Middle/hidden database
    RFLMiddleDB* mpHiddenDB; // at 0x0
    //! Random database for bad queries
    RFLMiddleDB* mpRandomDB; // at 0x4

    //! Database capacity
    u16 mNum; // at 0x8
    //! Number of Miis stored in the middle database
    u16 mStoredNum; // at 0xA
    //! Current database index (only for RFLMiddleDBType_UserSet)
    u16 mCurrentIndex; // at 0xC

public:
    /**
     * @brief Constructor
     *
     * @param pGenInfo Middle DB generation parameters
     */
    RPSysMiddleDB(const RPSysMiddleDBGenInfo* pGenInfo);

    /**
     * @brief Destructor
     */
    virtual ~RPSysMiddleDB(); // at 0x8

    /**
     * @brief Increments the current database index
     * @details The index will wrap around the highest value.
     */
    void IncrementCurrentIndex();

    /**
     * @brief Gets the RFL parameters necessary to access the specified Mii
     * @details This function uses the random DB when given invalid input.
     *
     * @param index Database index
     * @param ppRFLMiddleDB Middle DB to use with RFL
     * @param pRFLIndex Database index to use with RFL
     */
    void GetRFLMiddleDB(u16 index, RFLMiddleDB** ppRFLMiddleDB, u16* pRFLIndex);

    /**
     * @brief Gets the number of Miis stored in the middle database
     */
    u16 GetStoredNum() const {
        return mStoredNum;
    }

    void SetCurrentIndex(u16 index) { mCurrentIndex = index; }

    /**
     * @brief Gets the current database index
     */
    u16 GetCurrentIndex() const {
        return mCurrentIndex;
    }
};

//! @}

#endif
