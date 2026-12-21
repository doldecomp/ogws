#include <Pack/RPAssert.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <RVLFaceLib.h>

#include <egg/core.h>

#include <nw4r/ut.h>

/**
 * @brief Constructor
 *
 * @param pCoreconDBLoader Controller Mii resource loader
 * @param pParentHeap Parent heap for the controller data heap
 * @param heapSize Size of the controller data heap
 * @param chan Remote channel from which to read
 */
RPSysConKokeStore::RPSysConKokeStore(IRPSysCoreconDBLoader* pCoreconDBLoader,
                                     EGG::Heap* pParentHeap, u32 heapSize,
                                     s32 chan) {
    RP_ASSERT(pCoreconDBLoader != NULL);
    RP_ASSERT(pParentHeap != NULL);
    RP_ASSERT(heapSize > 0);
    RP_ASSERT(chan < RP_MAX_CONTROLLERS);

    mHeapSize = heapSize;

    RPSysKokeshiManager* pKokeshiManager = RP_GET_INSTANCE(RPSysKokeshiManager);
    RP_ASSERT(pKokeshiManager != NULL);

    mpCoreconDB = pKokeshiManager->GetCoreconDB(chan);
    RP_ASSERT(mpCoreconDB != NULL);

    mpIterator = new RPSysKokeshiIterater(
        static_cast<RFLDataSource>(RFLDataSource_Controller1 + chan));
    RP_ASSERT(mpIterator != NULL);

    mpCoreconDBLoader = pCoreconDBLoader;
    mpParentHeap = pParentHeap;

    mpHeap = EGG::ExpHeap::create(mHeapSize, mpParentHeap);
    RP_ASSERT(mpHeap != NULL);

    mpModelAllocator = new (mpHeap) EGG::Allocator(mpHeap);
    RP_ASSERT(mpModelAllocator != NULL);

    NW4R_UT_LIST_INIT(mResInfoList, ResInfo);
    NW4R_UT_LIST_INIT(mModelInfoList, ModelInfo);

    mState = cState_Finish;
}

/**
 * @brief Destructor
 */
RPSysConKokeStore::~RPSysConKokeStore() {}

/**
 * @brief Requests that controller Mii data should be loaded
 * @note Use @ref isFinish to check whether this function can do anything
 */
void RPSysConKokeStore::requestLoad() {
    if (mState != cState_Finish) {
        return;
    }

    mState = cState_Release;

    for (u8 i = 0; i < RFL_CONTROLLERDB_SIZE; i++) {
        mpCoreconDBLoader->releaseKokeshi(mpCoreconDB->getChannel(), i);
    }
}

/**
 * @brief Requests that controller Mii resources should be created
 * @note Use @ref isFinish to check whether this function can do anything
 */
void RPSysConKokeStore::requestCreate() {
    if (mState != cState_Finish) {
        return;
    }

    if (mpCoreconDB->isErrorOccured() == TRUE) {
        mState = cState_Finish;

        // @bug Bad control flow ignores errors
#if defined(BUG_FIX)
        return;
#endif
    }

    mState = cState_Create;
    mpIterator->Reset();
}

/**
 * @brief Tests whether all controller data operations have completed
 */
BOOL RPSysConKokeStore::isFinish() const {
    return mState == cState_Finish ? TRUE : FALSE;
}

/**
 * @brief Tests whether an error occured while loading controller data
 */
BOOL RPSysConKokeStore::isErrorOccured() const {
    return mpCoreconDB->isErrorOccured();
}

/**
 * @brief Creates resources for the next controller Mii
 */
void RPSysConKokeStore::updateCreate() {
    if (mState != cState_Create) {
        return;
    }

    RP_ASSERT(mpHeap != NULL);
    RP_ASSERT(mpModelAllocator != NULL);

    RPSysSystem* pSystem = RP_GET_INSTANCE(RPSysSystem);
    RP_ASSERT(pSystem != NULL);

    EGG::Heap* pCurrentHeap = EGG::Heap::getCurrentHeap();
    RP_ASSERT(pCurrentHeap != NULL);

    EGG::Allocator* pCurrentModelAllocator = RPGrpModel::GetAllocator();
    RP_ASSERT(pCurrentModelAllocator != NULL);

    // Take ownership of any graphics allocations in the callback
    mpHeap->becomeCurrentHeap();
    RPGrpModel::SetAllocator(mpModelAllocator);

    if (mpIterator->Update()) {
        mpCoreconDBLoader->createKokeshi(mpCoreconDB->getChannel(),
                                         mpIterator->GetIndex());
    } else {
        mState = cState_Finish;
    }

    // Restore original management
    RPGrpModel::SetAllocator(pCurrentModelAllocator);
    pCurrentHeap->becomeCurrentHeap();
}

/**
 * @brief Registers a new resource with this data store
 *
 * @param handle Resource handle
 */
void RPSysConKokeStore::addResource(RPGrpHandle handle) {
    RP_ASSERT(mpHeap != NULL);

    ResInfo* pResInfo = new (mpHeap) ResInfo();
    RP_ASSERT(pResInfo != NULL);

    pResInfo->handle = handle;
    nw4r::ut::List_Append(&mResInfoList, pResInfo);
}

/**
 * @brief Registers a new model with this data store
 *
 * @param pModel Model
 */
void RPSysConKokeStore::addModel(RPGrpModel* pModel) {
    RP_ASSERT(mpHeap != NULL);
    RP_ASSERT(pModel != NULL);

    ModelInfo* pModelInfo = new (mpHeap) ModelInfo();
    RP_ASSERT(pModelInfo != NULL);

    pModelInfo->pModel = pModel;
    nw4r::ut::List_Append(&mModelInfoList, pModelInfo);
}

/**
 * @brief Updates this data store's state
 */
void RPSysConKokeStore::calc() {
    mpCoreconDB->calc();

    switch (mState) {
    case cState_Finish: {
        break;
    }

    case cState_Release: {
        mState = cState_Finalize;
        break;
    }

    case cState_Finalize: {
        finalizeData();
        break;
    }

    case cState_Load: {
        if (!mpCoreconDB->isAsyncFinish()) {
            break;
        }

        if (mpCoreconDB->isErrorOccured() == TRUE) {
            mState = cState_Finish;

            // @bug Bad control flow ignores errors
#if defined(BUG_FIX)
            break;
#endif
        }

        mState = cState_Create;
        mpIterator->Reset();
        break;
    }

    case cState_Create: {
        break;
    }
    }
}

/**
 * @brief Releases all resources owned by this data store
 */
void RPSysConKokeStore::finalizeData() {
    RPGrpModelResManager* pModelResManager = RPGrpModelResManager::GetCurrent();
    RP_ASSERT(pModelResManager != NULL);

    NW4R_UT_LIST_FOREACH_SAFE (ResInfo, it, mResInfoList, {
        pModelResManager->Terminate(it->handle);
        nw4r::ut::List_Remove(&mResInfoList, it);
    })

    NW4R_UT_LIST_FOREACH_SAFE (ModelInfo, it, mModelInfoList, {
        RP_ASSERT(it->pModel != NULL);

        it->pModel->RemoveGenList();
        nw4r::ut::List_Remove(&mModelInfoList, it);
    })

    if (mpHeap != NULL) {
        mpHeap->destroy();
    }

    mpHeap = NULL;
    mpModelAllocator = NULL;

    mpHeap = EGG::ExpHeap::create(mHeapSize, mpParentHeap);
    RP_ASSERT(mpHeap != NULL);

    mpModelAllocator = new (mpHeap) EGG::Allocator(mpHeap);
    RP_ASSERT(mpModelAllocator != NULL);

    mState = cState_Load;
    mpCoreconDB->loadAsync();
}
