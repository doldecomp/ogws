#ifndef RP_UTILITY_GAME_RESOURCE_MGR_H
#define RP_UTILITY_GAME_RESOURCE_MGR_H
#include <Pack/types_pack.h>

#include <Pack/RPSingleton.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

//! @addtogroup rp_utility
//! @{

/**
 * @brief Manages the archives loaded by a game scene
 */
class RPUtlGameResourceMgr : public RP_DEBUG_STUB_2 {
    RP_SINGLETON_DECL(RPUtlGameResourceMgr);

public:
    /**
     * @brief Loads an archive from the scene's resource directory
     *
     * @param pName Archive file name
     */
    void LoadArchive(const char* pName);

    /**
     * @brief Gets a file from one of the loaded archives
     *
     * @param pName File name
     * @param idx Archive index
     */
    void* GetFile(const char* pName, s32 idx);
};

//! @}

#endif
