#ifndef RP_KERNEL_OFFICIAL_DB_H
#define RP_KERNEL_OFFICIAL_DB_H
#include <Pack/types_pack.h>

#include <Pack/RPAssert.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>

#include <RVLFaceLib.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief Official Mii database
 */
class RPSysOfficialDB {
private:
    //! Mii states by database index
    RPSysKokeshiManager::OfficialDBState mStates[RFL_DATABASE_SIZE]; // at 0x0

public:
    /**
     * @brief Constructor
     */
    RPSysOfficialDB();

    /**
     * @brief Destructor
     */
    virtual ~RPSysOfficialDB(); // at 0x8

    /**
     * @brief Finds the index holding the Mii with the specified create ID
     *
     * @param pCreateID Mii create ID
     * @return Database index, or -1 if not found
     */
    s16 GetIndexFromCreateID(const RFLCreateID* pCreateID);

    /**
     * @brief Resets this database to the latest states
     */
    void Reset();

    /**
     * @brief Gets the number of valid Miis in this database
     */
    u16 GetValidNum();

    /**
     * @brief Gets the state of the specified database index
     *
     * @param index Database index
     */
    RPSysKokeshiManager::OfficialDBState GetState(u16 index) {
        RP_ASSERT(index < RFL_DATABASE_SIZE);
        return mStates[index];
    }

    /**
     * @brief Sets the state of the specified database index
     *
     * @param index Database index
     * @param state New state
     */
    void SetState(u16 index, RPSysKokeshiManager::OfficialDBState state) {
        RP_ASSERT(index < RFL_DATABASE_SIZE);
        mStates[index] = state;
    }
};

//! @}

#endif
