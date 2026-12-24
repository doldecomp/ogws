#include <Pack/RPAssert.h>
#include <Pack/RPKernel.h>

#include <revolution/GX.h>

/**
 * @brief Work buffer for string formatting
 */
wchar_t RPSysLytTextBox::sStrExpBuffer[cStrExpBufferSize] = {};

/**
 * @brief Writes a formatted string to this textbox
 *
 * @param pFmt Format string
 * @param argc Number of format arguments
 * @param ... Format arguments
 */
void RPSysLytTextBox::setText(const wchar_t* pFmt, int argc, ...) {
    RP_ASSERT(pFmt != NULL);

    std::va_list list;
    va_start(list, pFmt);
    setText(pFmt, argc, list);
    va_end(list);
}

/**
 * @brief Writes a formatted string to this textbox
 *
 * @param pFmt Format string
 * @param argc Number of format arguments
 * @param argv Format arguments
 */
void RPSysLytTextBox::setText(const wchar_t* pFmt, int argc,
                              std::va_list argv) {
    RP_ASSERT(pFmt != NULL);

    int written = 0;

    RP_GET_INSTANCE(RPSysTagProcessor)
        ->PreProcessEx(pFmt, sStrExpBuffer, cStrExpBufferSize, &written, argc,
                       argv);

    SetString(sStrExpBuffer, 0, written);
}

/**
 * @brief Writes a formatted message to this textbox
 *
 * @param pMessage Message holder
 * @param group Message group ID
 * @param idx Message index
 * @param argc Number of format arguments
 * @param ... Format arguments
 */
void RPSysLytTextBox::setMessage(RPSysMessage* pMessage, u32 group, u32 idx,
                                 int argc, ...) {
    std::va_list list;
    va_start(list, argc);
    setMessage(pMessage, group, idx, argc, list);
    va_end(list);
}

/**
 * @brief Writes a formatted message to this textbox
 *
 * @param pMessage Message holder
 * @param group Message group ID
 * @param idx Message index
 * @param argc Number of format arguments
 * @param argv Format arguments
 */
void RPSysLytTextBox::setMessage(RPSysMessage* pMessage, u32 group, u32 idx,
                                 int argc, std::va_list argv) {
    RP_ASSERT(pMessage != NULL);

    setText(pMessage->GetMsg(group, idx), argc, argv);

    s8 charSpace = pMessage->GetCharSpace(group, idx);
    SetCharSpace(charSpace);

    f32 scale = pMessage->GetScale(group, idx) * (1.0f / 100.0f);
    setScaleX(scale);
}

/**
 * @brief Sets the horizontal scale of this textbox's font
 *
 * @param scale New horizontal scale
 */
void RPSysLytTextBox::setScaleX(f32 scale) {
    nw4r::lyt::Size fontSize;

    fontSize = GetFontSize();
    fontSize.width = GetFont()->GetWidth() * scale;

    SetFontSize(fontSize);
}

/**
 * @brief Writes a string to this textbox, and applies the specified
 * message's attributes
 *
 * @param pMessage Message holder
 * @param group Message group ID
 * @param idx Message index
 * @param pText New text
 */
void RPSysLytTextBox::setMessage(RPSysMessage* pMessage, u32 group, u32 idx,
                                 const wchar_t* pText) {
    RP_ASSERT(pMessage != NULL);
    RP_ASSERT(pText != NULL);

    setText(pText);

    s8 charSpace = pMessage->GetCharSpace(group, idx);
    SetCharSpace(charSpace);

    f32 scale = pMessage->GetScale(group, idx) * (1.0f / 100.0f);

    nw4r::lyt::Size fontSize = GetFontSize();
    fontSize.width = GetFont()->GetWidth() * scale;
    SetFontSize(fontSize);
}

/**
 * @brief Copies the font color from the specified textbox
 *
 * @param other Textbox to copy from
 */
void RPSysLytTextBox::copyFontColor(const RPSysLytTextBox& other) {
    nw4r::lyt::Material* pDst = mpMaterial;

    for (int i = 0; i < nw4r::lyt::TEVCOLOR_MAX; i++) {
        pDst->SetTevColor(i, other.mpMaterial->GetTevColor(i));
    }

    for (int i = 0; i < nw4r::lyt::TEXTCOLOR_MAX; i++) {
        mTextColors[i] = other.mTextColors[i];
    }
}
