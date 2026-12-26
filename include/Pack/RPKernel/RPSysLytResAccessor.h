#ifndef RP_KERNEL_LYT_RES_ACCESSOR_H
#define RP_KERNEL_LYT_RES_ACCESSOR_H
#include <Pack/types_pack.h>

#include <egg/core.h>

#include <nw4r/lyt.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief NW4R layout resource accessor extension
 * @details Supports fonts from the engine's font manager
 */
class RPSysLytResAccessor {
    friend class RPSysLayout;

public:
    /**
     * @brief Creates a resource accessor from the specified heap
     *
     * @param pHeap Heap to use for allocations
     */
    static RPSysLytResAccessor* create(EGG::Heap* pHeap = NULL);

    /**
     * @brief Attempts to mount an archive
     *
     * @param pBinary Archive binary data
     * @param pRootDir Root directory to open
     * @return Success
     */
    bool mountArchive(void* pBinary, const char* pRootDir = NULL);

    /**
     * @brief Gets the specified resource from the open archive
     *
     * @param type Resource type (fourcc)
     * @param pName Resource name
     * @param[out] pSize Resource data size
     */
    void* getResource(u32 type, const char* pName, u32* pSize = NULL) {
        return mpNWAccessor->GetResource(type, pName, pSize);
    }

private:
    /**
     * @brief Internal implementation
     */
    class InternalAccessor : public nw4r::lyt::ArcResourceAccessor {
    public:
        /**
         * @brief Constructor
         */
        InternalAccessor();

        /**
         * @brief Gets the specified resource from the open archive
         *
         * @param type Resource type (fourcc)
         * @param pName Resource name
         * @param[out] pSize Resource data size
         */
        virtual void* GetResource(u32 type, const char* pName,
                                  u32* pSize) override; // at 0xC
    };

private:
    /**
     * @brief Constructor
     */
    RPSysLytResAccessor();

private:
    //! NW4R accessor
    InternalAccessor* mpNWAccessor; // at 0x0
};

//! @}

#endif
