#include <Pack/RPAssert.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <egg/core.h>

#include <nw4r/lyt.h>

/******************************************************************************
 *
 * InternalAccessor
 *
 ******************************************************************************/

/**
 * @brief Constructor
 */
RPSysLytResAccessor::InternalAccessor::InternalAccessor() {}

/**
 * @brief Gets the specified resource from the open archive
 *
 * @param type Resource type (fourcc)
 * @param pName Resource name
 * @param[out] pSize Resource data size
 */
void* RPSysLytResAccessor::InternalAccessor::GetResource(u32 type,
                                                         const char* pName,
                                                         u32* pSize) {
    void* pRes = NULL;

    switch (type) {
    case RES_TYPE_FONT: {
        pRes = RP_GET_INSTANCE(RPSysFontManager)->GetResFontData(pName);
        break;
    }

    default: {
        pRes = nw4r::lyt::ArcResourceAccessor::GetResource(type, pName, pSize);
        break;
    }
    }

    RP_ASSERT_MSG(pRes != NULL, "Can't Get Res:%s", pName);
    return pRes;
}

/******************************************************************************
 *
 * RPSysLytResAccessor
 *
 ******************************************************************************/

/**
 * @brief Constructor
 */
RPSysLytResAccessor::RPSysLytResAccessor() : mpNWAccessor(NULL) {}

/**
 * @brief Creates a resource accessor from the specified heap
 *
 * @param pHeap Heap to use for allocations
 */
RPSysLytResAccessor* RPSysLytResAccessor::create(EGG::Heap* pHeap) {
    if (pHeap == NULL) {
        pHeap = EGG::Heap::getCurrentHeap();
    }

    RPSysLytResAccessor* p = new (pHeap) RPSysLytResAccessor();
    RP_ASSERT(p != NULL);

    if (p != NULL) {
        p->mpNWAccessor = new (pHeap) InternalAccessor();
        RP_ASSERT(p->mpNWAccessor != NULL);
    }

    return p;
}

/**
 * @brief Attempts to mount an archive
 *
 * @param pBinary Archive binary data
 * @param pRootDir Root directory to open (optional)
 * @return Success
 */
bool RPSysLytResAccessor::mountArchive(void* pBinary, const char* pRootDir) {
    RP_ASSERT(pBinary != NULL);
    RP_ASSERT(mpNWAccessor != NULL);
    RP_ASSERT_MSG(!mpNWAccessor->IsAttached(), "This Archive is already mounted!!");

    bool success = false;

    if (!mpNWAccessor->IsAttached()) {
        if (pRootDir == NULL) {
            pRootDir = "";
        }

        success = mpNWAccessor->Attach(pBinary, pRootDir);
    }

    return success;
}
