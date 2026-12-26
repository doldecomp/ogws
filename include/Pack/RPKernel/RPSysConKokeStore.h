#ifndef RP_KERNEL_CON_KOKE_STORE_H
#define RP_KERNEL_CON_KOKE_STORE_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics.h>

#include <egg/core.h>

#include <nw4r/ut.h>

//! @addtogroup rp_kernel
//! @{

// Forward declarations
class IRPSysCoreconDBLoader;
class RPSysCoreconDB;
class RPSysKokeshiIterater;

/**
 * @brief Controller memory Mii data store
 */
class RPSysConKokeStore {
private:
    /**
     * @brief State machine state
     */
    enum EState {
        cState_Finish,   //!< Ready to handle requests
        cState_Release,  //!< Wait for the loader to release resources
        cState_Finalize, //!< Release all data store resources
        cState_Load,     //!< Controller data is loading
        cState_Create,   //!< Ready to create resources
    };

    /**
     * @brief Mii resource information
     */
    struct ResInfo {
        //! Linked-list node
        NW4R_UT_LIST_LINK_DECL(); // at 0x0
        //! Resource file descriptor
        RPGrpHandle handle; // at 0x8
    };

    /**
     * @brief Mii model information
     */
    struct ModelInfo {
        //! Linked-list node
        NW4R_UT_LIST_LINK_DECL(); // at 0x0
        //! Model data
        RPGrpModel* pModel; // at 0x8
    };

private:
    //! Current state
    EState mState; // at 0x0
    //! Size of the controller data heap
    u32 mHeapSize; // at 0x4

    //! Controller Mii database
    RPSysCoreconDB* mpCoreconDB; // at 0x8
    //! Controller Mii iterator
    RPSysKokeshiIterater* mpIterator; // at 0xC
    //! Controller Mii resource loader
    IRPSysCoreconDBLoader* mpCoreconDBLoader; // at 0x10

    //! Parent of the controller data heap
    EGG::Heap* mpParentHeap; // at 0x14
    //! Controller data heap
    EGG::Heap* mpHeap; // at 0x18
    //! Mii model allocator
    EGG::Allocator* mpModelAllocator; // at 0x1C

    //! Owned resource information
    nw4r::ut::List mResInfoList; // at 0x20
    //! Owned model information
    nw4r::ut::List mModelInfoList; // at 0x2C

public:
    /**
     * @brief Constructor
     *
     * @param pCoreconDBLoader Controller Mii resource loader
     * @param pParentHeap Parent heap for the controller data heap
     * @param heapSize Size of the controller data heap
     * @param chan Remote channel from which to read
     */
    RPSysConKokeStore(IRPSysCoreconDBLoader* pCoreconDBLoader,
                      EGG::Heap* pParentHeap, u32 heapSize, s32 chan);

    /**
     * @brief Destructor
     */
    virtual ~RPSysConKokeStore(); // at 0x8

    /**
     * @brief Requests that controller Mii data should be loaded
     * @note Use @ref isFinish to check whether this function can do anything
     */
    void requestLoad();

    /**
     * @brief Requests that controller Mii resources should be created
     * @note Use @ref isFinish to check whether this function can do anything
     */
    void requestCreate();

    /**
     * @brief Tests whether all controller data operations have completed
     */
    BOOL isFinish() const;

    /**
     * @brief Tests whether an error occured while loading controller data
     */
    BOOL isErrorOccured() const;

    /**
     * @brief Creates resources for the next controller Mii
     */
    void updateCreate();

    /**
     * @brief Registers a new resource with this data store
     *
     * @param handle Resource handle
     */
    void addResource(RPGrpHandle handle);

    /**
     * @brief Registers a new model with this data store
     *
     * @param pModel Model
     */
    void addModel(RPGrpModel* pModel);

    /**
     * @brief Updates this data store's state
     */
    void calc();

    /**
     * @brief Gets the heap used by this data store
     */
    EGG::Heap* getHeap() const {
        return mpHeap;
    }

private:
    /**
     * @brief Releases all resources owned by this data store
     */
    void finalizeData();
};

//! @}

#endif
