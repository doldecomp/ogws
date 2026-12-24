#ifndef RP_KERNEL_LYT_TEXT_BOX_H
#define RP_KERNEL_LYT_TEXT_BOX_H
#include <Pack/types_pack.h>

#include <nw4r/lyt.h>

#include <cstdarg>

//! @addtogroup rp_kernel
//! @{

// Forward declarations
class RPSysMessage;

/**
 * @brief NW4R layout textbox extension
 */
class RPSysLytTextBox : public nw4r::lyt::TextBox {
public:
    /**
     * @brief Writes a formatted string to this textbox
     *
     * @param pFmt Format string
     * @param argc Number of format arguments
     * @param ... Format arguments
     */
    void setText(const wchar_t* pFmt, int argc = 0, ...);

    /**
     * @brief Writes a formatted string to this textbox
     *
     * @param pFmt Format string
     * @param argc Number of format arguments
     * @param argv Format arguments
     */
    void setText(const wchar_t* pFmt, int argc, std::va_list argv);

    /**
     * @brief Writes a formatted message to this textbox
     *
     * @param pMessage Message holder
     * @param group Message group ID
     * @param idx Message index
     * @param argc Number of format arguments
     * @param ... Format arguments
     */
    void setMessage(RPSysMessage* pMessage, u32 group, u32 idx, int argc = 0,
                    ...);

    /**
     * @brief Writes a formatted message to this textbox
     *
     * @param pMessage Message holder
     * @param group Message group ID
     * @param idx Message index
     * @param argc Number of format arguments
     * @param argv Format arguments
     */
    void setMessage(RPSysMessage* pMessage, u32 group, u32 idx, int argc,
                    std::va_list argv);

    /**
     * @brief Sets the horizontal scale of this textbox's font
     *
     * @param scale New horizontal scale
     */
    void setScaleX(f32 scale);

    /**
     * @brief Writes a string to this textbox, and applies the specified
     * message's attributes
     *
     * @param pMessage Message holder
     * @param group Message group ID
     * @param idx Message index
     * @param pText New text
     */
    void setMessage(RPSysMessage* pMessage, u32 group, u32 idx,
                    const wchar_t* pText);

    /**
     * @brief Copies the font color from the specified textbox
     *
     * @param other Textbox to copy from
     */
    void copyFontColor(const RPSysLytTextBox& other);

    /**
     * @brief Gets the alpha value of the font color
     */
    u8 getFontAlpha() const {
        return mTextColors[nw4r::lyt::TEXTCOLOR_TOP].a;
    }

    /**
     * @brief Sets the alpha value of the font color
     *
     * @param alpha New alpha value
     */
    void setFontAlpha(u8 alpha) {
        mTextColors[nw4r::lyt::TEXTCOLOR_TOP].a = alpha;
        mTextColors[nw4r::lyt::TEXTCOLOR_BOTTOM].a = alpha;
    }

private:
    //! Size of the text work buffer
    static const int cStrExpBufferSize = 512;

private:
    //! Work buffer for string formatting
    static wchar_t sStrExpBuffer[cStrExpBufferSize];
};

//! @}

#endif
