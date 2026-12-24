#ifndef RP_KERNEL_WIDE_TEXT_WRITER_H
#define RP_KERNEL_WIDE_TEXT_WRITER_H
#include <Pack/types_pack.h>

#include <Pack/RPSingleton.h>

#include <nw4r/ut.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief Wide-character (UTF-16) screen text writer
 */
class RPSysWideTextWriter : public nw4r::ut::WideTextWriter {
    RP_SINGLETON_DECL(RPSysWideTextWriter);

public:
    /**
     * @brief Creates the text formatting buffer
     */
    static void Initialize();

private:
    //! Size of the text work buffer
    static const int cStrExpBufferSize = 256;

private:
    //! Work buffer for string formatting
    static wchar_t* spStrExpBuffer;
};

//! @}

#endif
