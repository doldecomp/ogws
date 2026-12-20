#ifndef RP_KERNEL_TAG_PROCESSOR_H
#define RP_KERNEL_TAG_PROCESSOR_H
#include <Pack/types_pack.h>

#include <Pack/RPSingleton.h>

#include <nw4r/ut.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief String tag processor
 */
class RPSysTagProcessor : public nw4r::ut::WideTagProcessor {
    RP_SINGLETON_DECL(RPSysTagProcessor);

public:
    /**
     * @brief Expands the tags in the specified string
     *
     * @param pStr String containing tags
     * @param[out] pBuffer Destination buffer
     * @param size Destination buffer size, in characters
     * @param[out] pWritten Number of characters written (optional)
     * @param argc Tag format argument count
     * @param ... Tag format arguments
     */
    void PreProcessEx(const wchar_t* pStr, wchar_t* pBuffer, u32 size,
                      int* pWritten, int argc = 0, ...);

    /**
     * @brief Expands the tags in the specified string
     *
     * @param pStr String containing tags
     * @param[out] pBuffer Destination buffer
     * @param size Destination buffer size, in characters
     * @param[out] pWritten Number of characters written (optional)
     * @param argc Tag format argument count
     * @param argv Tag format arguments
     */
    void PreProcessEx(const wchar_t* pStr, wchar_t* pBuffer, u32 size,
                      int* pWritten, int argc, std::va_list argv);

    /**
     * @brief Processes a control character
     *
     * @param ch Control character
     * @param pContext Print context
     * @return Operation to perform
     */
    virtual Operation Process(u16 ch, ContextType* pContext); // at 0xC

    /**
     * @brief Processes a control character while calculating the text size
     *
     * @param[out] pRect Text bounding box
     * @param ch Control character
     * @param pContext Print context
     * @return Operation to perform
     */
    virtual Operation CalcRect(nw4r::ut::Rect* pRect, u16 ch,
                               ContextType* pContext); // at 0x10

private:
    /**
     * @brief String tag ID
     */
    enum ETag {
        // Grammar tags
        cTag_BeginSentence = 0x010000,

        // Window tags
        cTag_WindowDelay = 0x020000,
        cTag_WindowDefaultCursor = 0x020001,
        cTag_WindowButtonSE = 0x020002,
        cTag_WindowAlign = 0x020003,

        // Common tags
        cTag_FontColor = 0xFF0000,
        cTag_FontSize = 0xFF0001,
        cTag_Ruby = 0xFF0007,
    };

    //! Mask for the group portion of the tag ID
    static const u32 cTagGroupMask = 0xFF0000;

private:
    /**
     * @brief Processes a string tag
     *
     * @param[out] pRect Text bounding box
     * @param ch Control character
     * @param pContext Print context
     * @return Operation to perform
     */
    Operation RuntimeProcess(nw4r::ut::Rect* pRect, u16 ch,
                             ContextType* pContext);

    /**
     * @brief Capitalizes the first letter after the tag
     */
    void ProcessTagBeginSentence(nw4r::ut::Rect* pRect, ContextType* pContext,
                                 u8 length, void* pParam);

    /**
     * @brief Changes the text color
     */
    void ProcessTagFontColor(nw4r::ut::Rect* pRect, ContextType* pContext,
                             u8 length, void* pParam);

    /**
     * @brief Changes the text scale
     */
    void ProcessTagFontSize(nw4r::ut::Rect* pRect, ContextType* pContext,
                            u8 length, void* pParam);

    /**
     * @brief Draws text with its reading (furigana) above it
     */
    void ProcessTagRuby(nw4r::ut::Rect* pRect, ContextType* pContext, u8 length,
                        void* pParam);
};

//! @}

#endif
