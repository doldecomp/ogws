#include <Pack/RPAssert.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility.h>

/**
 * @brief Constructor
 */
RPUtlLayoutSimpleBase::RPUtlLayoutSimpleBase() {
    mpAccessor = RPSysLytResAccessor::create();
    RP_ASSERT(mpAccessor != NULL);
}

/**
 * @brief Mounts the specified archive to a resource accessor
 *
 * @param pArchive Parent resource archive
 * @param pName Layout archive name
 * @param pAccessor Layout resource accessor
 */
void RPUtlLayoutSimpleBase::mountArchive(EGG::Archive* pArchive,
                                         const char* pName,
                                         RPSysLytResAccessor* pAccessor) {
    void* pLayoutArchive =
        RPSysResourceManager::GetFileFromArchive(pArchive, pName);

    RP_ASSERT(pLayoutArchive != NULL);
    pAccessor->mountArchive(pLayoutArchive);
}
