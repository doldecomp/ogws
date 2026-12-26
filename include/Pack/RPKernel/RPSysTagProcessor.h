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
     * @brief String tag group
     */
    enum ETagGroup {
        //! Variable substitution
        cTagGroup_Variable = 0x00 << 16,

        //! Grammar-related behavior
        cTagGroup_Grammar = 0x01 << 16,

        //! System window behavior
        cTagGroup_Window = 0x02 << 16,

        //! Miscellaneous behavior
        cTagGroup_Common = 0xFF << 16,
    };

    /**
     * @brief String tag ID
     */
    enum ETag {
        // Grammar tags
        cTag_BeginSentence = cTagGroup_Grammar | 0x0000,

        // Window tags
        cTag_WindowWait = cTagGroup_Window | 0x0000,
        cTag_WindowDefaultCursor = cTagGroup_Window | 0x0001,
        cTag_WindowButtonBackSE = cTagGroup_Window | 0x0002,
        cTag_WindowAlign = cTagGroup_Window | 0x0003,

        // Common tags
        cTag_FontColor = cTagGroup_Common | 0x0000,
        cTag_FontSize = cTagGroup_Common | 0x0001,
        cTag_Ruby = cTagGroup_Common | 0x0007,
    };

    /**
     * @brief Font color tag presets
     */
    enum EFontColor {
        cFontColor_Black, //!< Black text color, until otherwise
        cFontColor_Red,   //!< Red text color, until otherwise
        cFontColor_Green, //!< Green text color, until otherwise
        cFontColor_Blue,  //!< Blue text color, until otherwise

        cFontColor_Max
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
     *
     * @param[out] pRect Text bounding box
     * @param pContext Print context
     * @param length Tag length, in bytes
     * @param pParam Tag parameters
     */
    void ProcessTagBeginSentence(nw4r::ut::Rect* pRect, ContextType* pContext,
                                 u8 length, void* pParam);

    /**
     * @brief Changes the font color
     *
     * @param[out] pRect Text bounding box
     * @param pContext Print context
     * @param length Tag length, in bytes
     * @param pParam Tag parameters
     */
    void ProcessTagFontColor(nw4r::ut::Rect* pRect, ContextType* pContext,
                             u8 length, void* pParam);

    /**
     * @brief Changes the font scale
     *
     * @param[out] pRect Text bounding box
     * @param pContext Print context
     * @param length Tag length, in bytes
     * @param pParam Tag parameters
     */
    void ProcessTagFontSize(nw4r::ut::Rect* pRect, ContextType* pContext,
                            u8 length, void* pParam);

    /**
     * @brief Draws text with its reading (furigana) above it
     *
     * @param[out] pRect Text bounding box
     * @param pContext Print context
     * @param length Tag length, in bytes
     * @param pParam Tag parameters
     */
    void ProcessTagRuby(nw4r::ut::Rect* pRect, ContextType* pContext, u8 length,
                        void* pParam);

private:
    //! Presets for the font color tag
    static nw4r::ut::Color sFontColorTable[cFontColor_Max];
};

//! @}

#endif
