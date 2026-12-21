#ifndef RP_KERNEL_CON_KOKE_STORE_MANAGER_H
#define RP_KERNEL_CON_KOKE_STORE_MANAGER_H
#include <Pack/types_pack.h>

#include <Pack/RPAssert.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>

#include <egg/core.h>

#include <revolution/WPAD.h>

//! @addtogroup rp_kernel
//! @{

// Forward declarations
class IRPSysCoreconDBLoader;
class RPSysConKokeStore;

/**
 * @brief Controller memory Mii data store manager
 */
class RPSysConKokeStoreManager {
private:
    /**
     * @brief Manager disposer
     */
    class Disposer : public EGG::Disposer {
        friend class RPSysConKokeStoreManager;

    public:
        /**
         * @brief Constructor
         */
        Disposer() : mpManager(NULL) {}

        /**
         * @brief Destructor
         */
        virtual ~Disposer() override { // at 0x8
            RP_GET_INSTANCE(RPSysKokeshiManager)->ClearStoreManager();
        }

    private:
        //! Manager to be disposed
        RPSysConKokeStoreManager* mpManager; // at 0x10
    };

private:
    //! Disposer for this manager
    Disposer mDisposer; // at 0x0

    //! Data store for each controller
    RPSysConKokeStore* mpConKokeStoreSet[RP_MAX_CONTROLLERS]; // at 0x14

public:
    /**
     * @brief Constructor
     *
     * @param pCoreconDBLoader Controller Mii resource loader
     * @param pSceneHeap Scene heap
     * @param heapSize Size of the controller data heap
     */
    RPSysConKokeStoreManager(IRPSysCoreconDBLoader* pCallback,
                             EGG::Heap* pSceneHeap, u32 heapSize);

    /**
     * @brief Destructor
     */
    virtual ~RPSysConKokeStoreManager(); // at 0x8

    /**
     * @brief Requests that controller Mii data should be loaded
     *
     * @param chan Remote channel of the target data store
     */
    void requestLoad(s32 chan);

    /**
     * @brief Requests that controller Mii resources should be created
     *
     * @param chan Remote channel of the target data store
     */
    void requestCreate(s32 chan);

    /**
     * @brief Tests whether all controller data operations have completed
     *
     * @param chan Remote channel of the target data store
     */
    BOOL isFinish(s32 chan) const;

    /**
     * @brief Tests whether an error occured while loading controller data
     *
     * @param chan Remote channel of the target data store
     */
    BOOL isErrorOccured(s32 chan) const;

    /**
     * @brief Creates resources for the next controller Mii
     */
    void updateCreate();

    /**
     * @brief Gets the heap used by the specified data store
     *
     * @param chan Remote channel of the target data store
     */
    EGG::Heap* getHeap(s32 chan);

    /**
     * @brief Registers a new resource with the specified data store
     *
     * @param chan Remote channel of the target data store
     * @param handle Resource handle
     */
    void addResource(s32 chan, RPGrpHandle handle);

    /**
     * @brief Registers a new model with the specified data store
     *
     * @param chan Remote channel of the target data store
     * @param pModel Model
     */
    void addModel(s32 chan, RPGrpModel* pModel);

    /**
     * @brief Updates this manager's state
     */
    void calc();
};

//! @}

#endif
