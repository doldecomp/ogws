#include <Pack/RPAssert.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <RVLFaceLib.h>

#include <egg/core.h>

/**
 * @brief Constructor
 *
 * @param num Mii buffer capacity
 * @param pHeap Heap to use for allocations
 */
RPSysAppMiiManager::RPSysAppMiiManager(u16 num, EGG::Heap* pHeap)
    : mNumData(num) {

    RPSysProjectLocal* pProjectLocal = RP_GET_INSTANCE(RPSysProjectLocal);
    RP_ASSERT(pProjectLocal != NULL);

    mppStoreData = NULL;
    mppCharData = NULL;

    // Only Wii Sports uses character data (no checksum)
    if (pProjectLocal->getPackType() ==
        RPSysSceneCreator::cPackType_SportsPack) {

        mppCharData = new (pHeap) RFLCharData*[num];
        RP_ASSERT(mppCharData != NULL);
    } else {
        mppStoreData = new (pHeap) RFLStoreData*[num];
        RP_ASSERT(mppStoreData != NULL);
    }
}

/**
 * @brief Destructor
 */
RPSysAppMiiManager::~RPSysAppMiiManager() {}
