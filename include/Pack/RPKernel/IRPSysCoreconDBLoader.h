#ifndef RP_KERNEL_I_CORECON_DB_LOADER_H
#define RP_KERNEL_I_CORECON_DB_LOADER_H
#include <Pack/types_pack.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief Controller Mii resource loader
 * @details Creates Mii resources from controller database data
 */
class IRPSysCoreconDBLoader {
public:
    /**
     * @brief Creates resources for the specified controller Mii
     *
     * @param chan Remote channel used by the database
     * @param index Controller database index
     */
    virtual void createKokeshi(s32 chan, u8 index) = 0; // at 0x8

    /**
     * @brief Releases resources for the specified controller Mii
     *
     * @param chan Remote channel used by the database
     * @param index Controller database index
     */
    virtual void releaseKokeshi(s32 chan, u8 index) = 0; // at 0xC
};

//! @}

#endif
