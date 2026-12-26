#ifndef RP_UTILITY_LAYOUT_SIMPLE_BASE_H
#define RP_UTILITY_LAYOUT_SIMPLE_BASE_H
#include <Pack/types_pack.h>

#include <egg/core.h>

//! @addtogroup rp_utility
//! @{

// Forward declarations
class RPSysLytResAccessor;

/**
 * @brief Base class for simple layout objects
 */
class RPUtlLayoutSimpleBase {
public:
    /**
     * @brief Constructor
     */
    RPUtlLayoutSimpleBase();

    /**
     * @brief Loads the assets required by this layout
     *
     * @param pArchive Resource archive
     */
    virtual void LoadResource(EGG::Archive* pArchive) = 0; // at 0x8

    /**
     * @brief Resets this layout's state
     */
    virtual void Reset() {} // at 0xC

    /**
     * @brief Updates this layout's state
     */
    virtual void Calculate() {} // at 0x10

    /**
     * @brief Renders this layout's state
     */
    virtual void Draw() {} // at 0x14

    /**
     * @brief Finalizes this layout
     */
    virtual void Exit() {} // at 0x18

    /**
     * @brief Mounts the specified archive to a resource accessor
     *
     * @param pArchive Parent resource archive
     * @param pName Layout archive name
     * @param pAccessor Layout resource accessor
     */
    static void mountArchive(EGG::Archive* pArchive, const char* pName,
                             RPSysLytResAccessor* pAccessor);

protected:
    //! Layout resource accessor
    RPSysLytResAccessor* mpAccessor; // at 0x4
};

//! @}

#endif
