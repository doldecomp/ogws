#include <Pack/RPAssert.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>

#include <egg/core.h>

/**
 * @brief Constructor
 *
 * @param pCoreconDBLoader Controller Mii resource loader
 * @param pSceneHeap Scene heap
 * @param heapSize Size of the controller data heap
 */
RPSysConKokeStoreManager::RPSysConKokeStoreManager(
    IRPSysCoreconDBLoader* pCoreconDBLoader, EGG::Heap* pSceneHeap,
    u32 heapSize) {

    RP_ASSERT(pCoreconDBLoader != NULL);
    RP_ASSERT(pSceneHeap != NULL);
    RP_ASSERT(heapSize > 0);

    for (u8 i = 0; i < RP_MAX_CONTROLLERS; i++) {
        mpConKokeStoreSet[i] =
            new RPSysConKokeStore(pCoreconDBLoader, pSceneHeap, heapSize, i);

        RP_ASSERT(mpConKokeStoreSet[i] != NULL);
    }

    mDisposer.mpManager = this;

    RPSysKokeshiManager* pKokeshiManager = RP_GET_INSTANCE(RPSysKokeshiManager);
    RP_ASSERT(pKokeshiManager != NULL);

    pKokeshiManager->SetStoreManager(this);
}

/**
 * @brief Destructor
 */
RPSysConKokeStoreManager::~RPSysConKokeStoreManager() {}

/**
 * @brief Requests that controller Mii data should be loaded
 *
 * @param chan Remote channel of the target data store
 */
void RPSysConKokeStoreManager::requestLoad(s32 chan) {
    RP_ASSERT(chan < RP_MAX_CONTROLLERS);
    mpConKokeStoreSet[chan]->requestLoad();
}

/**
 * @brief Requests that controller Mii resources should be created
 *
 * @param chan Remote channel of the target data store
 */
void RPSysConKokeStoreManager::requestCreate(s32 chan) {
    RP_ASSERT(chan < RP_MAX_CONTROLLERS);
    mpConKokeStoreSet[chan]->requestCreate();
}

/**
 * @brief Tests whether all controller data operations have completed
 *
 * @param chan Remote channel of the target data store
 */
BOOL RPSysConKokeStoreManager::isFinish(s32 chan) const {
    RP_ASSERT(chan < RP_MAX_CONTROLLERS);
    return mpConKokeStoreSet[chan]->isFinish();
}

/**
 * @brief Tests whether an error occured while loading controller data
 *
 * @param chan Remote channel of the target data store
 */
BOOL RPSysConKokeStoreManager::isErrorOccured(s32 chan) const {
    RP_ASSERT(chan < RP_MAX_CONTROLLERS);
    return mpConKokeStoreSet[chan]->isErrorOccured();
}

/**
 * @brief Creates resources for the next controller Mii
 */
void RPSysConKokeStoreManager::updateCreate() {
    for (u8 i = 0; i < RP_MAX_CONTROLLERS; i++) {
        mpConKokeStoreSet[i]->updateCreate();
    }
}

/**
 * @brief Gets the heap used by the specified data store
 *
 * @param chan Remote channel of the target data store
 */
EGG::Heap* RPSysConKokeStoreManager::getHeap(s32 chan) {
    RP_ASSERT(chan < RP_MAX_CONTROLLERS);
    return mpConKokeStoreSet[chan]->getHeap();
}

/**
 * @brief Registers a new resource with the specified data store
 *
 * @param chan Remote channel of the target data store
 * @param handle Resource handle
 */
void RPSysConKokeStoreManager::addResource(s32 chan, RPGrpHandle handle) {
    RP_ASSERT(chan < RP_MAX_CONTROLLERS);
    mpConKokeStoreSet[chan]->addResource(handle);
}

/**
 * @brief Registers a new model with the specified data store
 *
 * @param chan Remote channel of the target data store
 * @param pModel Model
 */
void RPSysConKokeStoreManager::addModel(s32 chan, RPGrpModel* pModel) {
    RP_ASSERT(chan < RP_MAX_CONTROLLERS);
    RP_ASSERT(pModel != NULL);
    mpConKokeStoreSet[chan]->addModel(pModel);
}

/**
 * @brief Updates this manager's state
 */
void RPSysConKokeStoreManager::calc() {
    for (u8 i = 0; i < RP_MAX_CONTROLLERS; i++) {
        mpConKokeStoreSet[i]->calc();
    }
}
