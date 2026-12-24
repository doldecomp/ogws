#include <Pack/RPAssert.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <cstring>

/**
 * @brief Constructor
 *
 * @param pPath File path
 * @param size File data size
 * @param pData File data
 */
RPSysFile::RPSysFile(const char* pPath, s32 size, const void* pData)
    : mSize(size) {

    RP_ASSERT(pPath != NULL);
    RP_ASSERT(pData != NULL);

    // @bug Unsafe string operations
#if defined(BUG_FIX)
    std::strncpy(mPath, pPath, cPathMax - 1);
    mPath[cPathMax - 1] = '\0';
#else
    std::strcpy(mPath, pPath);
#endif

    mpData = static_cast<const u8*>(pData);
}

/**
 * @brief Destructor
 * @details This file is automatically removed from the resource cache.
 */
RPSysFile::~RPSysFile() {
    RPSysResourceManager* pResourceManager =
        RP_GET_INSTANCE(RPSysResourceManager);

    RP_ASSERT(pResourceManager != NULL);
    pResourceManager->RemoveFromFileList(this);
}
