#ifndef RP_KERNEL_TEXT_WRITER_H
#define RP_KERNEL_TEXT_WRITER_H
#include <Pack/types_pack.h>

#include <Pack/RPSingleton.h>

#include <nw4r/ut.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief ASCII screen text writer
 */
class RPSysTextWriter : public nw4r::ut::TextWriter {
    RP_SINGLETON_DECL(RPSysTextWriter);

public:
    /**
     * @brief Resets this writer's configuration
     */
    void Reset();

    /**
     * @brief Prints formatted text to the screen
     * @details Coordinates use a left-upper origin
     *
     * @param x Text x-position
     * @param y Text y-position
     * @param pFmt Format string
     * @param ... Format arguments
     */
    void Printf(f32 x, f32 y, const char* pFmt, ...);

    /**
     * @brief Prints formatted text to the screen
     * @details Coordinates use a center-canvas origin, and are normalized to
     * the range [-1, 1]
     *
     * @param x Text x-position
     * @param y Text y-position
     * @param pFmt Format string
     * @param ... Format arguments
     */
    void PrintfZeroCenter(f32 x, f32 y, const char* pFmt, ...);

    /**
     * @brief Enters a new rendering context
     */
    void Begin();

    /**
     * @brief Exits the current rendering context
     */
    void End();

private:
    //! Whether a rendering context was entered
    BOOL mIsStarted; // at 0x68
};

//! @}

#endif
