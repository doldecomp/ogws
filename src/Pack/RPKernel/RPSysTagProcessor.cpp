#include <Pack/RPKernel.h>
#include <Pack/RPSingleton.h>

#include <egg/util.h>

#include <nw4r/ut.h>

#include <cstring>
#include <cwchar>

/**
 * @brief Colors for the font color tag
 */
nw4r::ut::Color RPSysTagProcessor::sFontColorTable[cFontColor_Max] = {
    nw4r::ut::Color::BLACK, // cFontColor_Black
    nw4r::ut::Color::RED,   // cFontColor_Red
    nw4r::ut::Color::GREEN, // cFontColor_Green
    nw4r::ut::Color::BLUE,  // cFontColor_Blue
};

RP_SINGLETON_IMPL(RPSysTagProcessor);

/**
 * @brief Constructor
 */
RPSysTagProcessor::RPSysTagProcessor() {}

/**
 * @brief Destructor
 */
RPSysTagProcessor::~RPSysTagProcessor() {}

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
void RPSysTagProcessor::PreProcessEx(const wchar_t* pStr, wchar_t* pBuffer,
                                     u32 size, int* pWritten, int argc, ...) {
    std::va_list list;
    va_start(list, argc);
    PreProcessEx(pStr, pBuffer, size, pWritten, argc, list);
    va_end(list);
}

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
void RPSysTagProcessor::PreProcessEx(const wchar_t* pStr, wchar_t* pBuffer,
                                     u32 size, int* pWritten, int argc,
                                     std::va_list argv) {
    RP_ASSERT(pStr != NULL);
    RP_ASSERT(pBuffer != NULL);

    const wchar_t* pSrc = pStr;
    wchar_t* pDst = pBuffer;
    int arg = 0;

    while (true) {
        if (*pSrc == L'\0') {
            *pDst = L'\0';
            break;
        }

        if (*pSrc == RPSysMessage::cTagMark) {
            u8 length = 0;
            u32 tag = 0;
            void* pParam = NULL;
            RPSysMessage::analyzeTag(*pSrc, pSrc + 1, &length, &tag, &pParam);

            if ((tag & cTagGroupMask) == cTagGroup_Variable) {
                if (argc > arg) {
                    const wchar_t* pVar = va_arg(argv, const wchar_t*);
                    RP_ASSERT(pVar != NULL);

                    std::memcpy(pDst, pVar,
                                std::wcslen(pVar) * sizeof(wchar_t));

                    arg++;
                    pDst += std::wcslen(pVar);
                }

            } else if (tag == cTag_WindowWait) {
                RPSysSystemWinMgr* pSystemWinMgr =
                    RP_GET_INSTANCE(RPSysSystemWinMgr);

                RP_ASSERT(pSystemWinMgr != NULL);

                u16 wait = *static_cast<u16*>(pParam);

                pSystemWinMgr->setWaitFrame(wait);

            } else if (tag == cTag_WindowDefaultCursor) {
                RPSysSystemWinMgr* pSystemWinMgr =
                    RP_GET_INSTANCE(RPSysSystemWinMgr);

                RP_ASSERT(pSystemWinMgr != NULL);

                RPSysSystemWinMgr::E_BUTTON button =
                    static_cast<RPSysSystemWinMgr::E_BUTTON>(
                        *static_cast<u8*>(pParam));

                pSystemWinMgr->setDefaultCursor(button);

            } else if (tag == cTag_WindowButtonBackSE) {
                RPSysSystemWinMgr* pSystemWinMgr =
                    RP_GET_INSTANCE(RPSysSystemWinMgr);

                RP_ASSERT(pSystemWinMgr != NULL);

                RPSysSystemWinMgr::E_BUTTON button =
                    static_cast<RPSysSystemWinMgr::E_BUTTON>(
                        *static_cast<u8*>(pParam));

                pSystemWinMgr->setButtonSE(button,
                                           RPSysSystemWinMgr::cSound_Back);

            } else if (tag == cTag_WindowAlign) {
                RPSysSystemWinMgr* pSystemWinMgr =
                    RP_GET_INSTANCE(RPSysSystemWinMgr);

                RP_ASSERT(pSystemWinMgr != NULL);

                RPSysSystemWinMgr::E_ALIGN align =
                    static_cast<RPSysSystemWinMgr::E_ALIGN>(
                        *static_cast<u8*>(pParam));

                pSystemWinMgr->setAlign(align);

            } else {
                // Other tags are processed later while drawing
                std::memcpy(pDst, pSrc, length + sizeof(wchar_t));
                pDst += length / sizeof(wchar_t) + 1;
            }

            pSrc += length / sizeof(wchar_t) + 1;

        } else {
            *pDst = *pSrc;
            pSrc++;
            pDst++;
        }

        if (size <= pDst - pBuffer) {
            pBuffer[size - 1] = L'\0';
            break;
        }
    }

    if (pWritten != NULL) {
        *pWritten = pDst - pBuffer;
    }
}

/**
 * @brief Processes a control character
 *
 * @param ch Control character
 * @param pContext Print context
 * @return Operation to perform
 */
RPSysTagProcessor::Operation RPSysTagProcessor::Process(u16 ch,
                                                        ContextType* pContext) {
    return RuntimeProcess(NULL, ch, pContext);
}

/**
 * @brief Processes a control character while calculating the text size
 *
 * @param[out] pRect Text bounding box
 * @param ch Control character
 * @param pContext Print context
 * @return Operation to perform
 */
RPSysTagProcessor::Operation
RPSysTagProcessor::CalcRect(nw4r::ut::Rect* pRect, u16 ch,
                            ContextType* pContext) {
    return RuntimeProcess(pRect, ch, pContext);
}

/**
 * @brief Processes a string tag
 *
 * @param[out] pRect Text bounding box
 * @param ch Control character
 * @param pContext Print context
 * @return Operation to perform
 */
RPSysTagProcessor::Operation
RPSysTagProcessor::RuntimeProcess(nw4r::ut::Rect* pRect, u16 ch,
                                  ContextType* pContext) {
    RP_ASSERT(pContext != NULL);

    if (ch != EGG::MsgRes::cTagMark) {
        if (pRect != NULL) {
            return nw4r::ut::WideTagProcessor::CalcRect(pRect, ch, pContext);
        }

        return nw4r::ut::WideTagProcessor::Process(ch, pContext);
    }

    u8 length = 0;
    u32 tag = 0;
    void* pParam = NULL;
    EGG::MsgRes::analyzeTag(ch, pContext->str, &length, &tag, &pParam);

    switch (static_cast<ETag>(tag)) {
    case cTag_BeginSentence: {
        ProcessTagBeginSentence(pRect, pContext, length, pParam);
        break;
    }

    case cTag_FontColor: {
        ProcessTagFontColor(pRect, pContext, length, pParam);
        break;
    }

    case cTag_FontSize: {
        ProcessTagFontSize(pRect, pContext, length, pParam);
        break;
    }

    case cTag_Ruby: {
        ProcessTagRuby(pRect, pContext, length, pParam);
        break;
    }

    default: {
        break;
    }
    }

    u32 tagChars = length / sizeof(wchar_t);
    pContext->str += tagChars;

    return OPERATION_DEFAULT;
}

/**
 * @brief Capitalizes the first letter after the tag
 *
 * @param[out] pRect Text bounding box
 * @param pContext Print context
 * @param length Tag length, in bytes
 * @param pParam Tag parameters
 */
void RPSysTagProcessor::ProcessTagBeginSentence(nw4r::ut::Rect* /* pRect */,
                                                ContextType* pContext,
                                                u8 length, void* /* pParam */) {
    RP_ASSERT(pContext != NULL);
    RP_ASSERT(pContext->str != NULL);

    u16* pStr = reinterpret_cast<u16*>((u8*)pContext->str + length);

    if (*pStr >= L'a' && *pStr <= L'z') {
        *pStr -= L'a' - L'A';
    }
}

/**
 * @brief Changes the font color
 *
 * @param[out] pRect Text bounding box
 * @param pContext Print context
 * @param length Tag length, in bytes
 * @param pParam Tag parameters
 */
void RPSysTagProcessor::ProcessTagFontColor(nw4r::ut::Rect* /* pRect */,
                                            ContextType* pContext,
                                            u8 /* length */, void* pParam) {
    RP_ASSERT(pContext != NULL);
    RP_ASSERT(pParam != NULL);

    u8 idx = *static_cast<u8*>(pParam);
    RP_ASSERT(idx < cFontColor_Max);

    const nw4r::ut::Color& fontColor = sFontColorTable[idx];

    // Keep the font's transparency
    GXColor color;
    color.r = fontColor.r;
    color.g = fontColor.g;
    color.b = fontColor.b;
    color.a = pContext->writer->GetTextColor().a;

    pContext->writer->SetTextColor(color);
}

/**
 * @brief Changes the font scale
 *
 * @param[out] pRect Text bounding box
 * @param pContext Print context
 * @param length Tag length, in bytes
 * @param pParam Tag parameters
 */
void RPSysTagProcessor::ProcessTagFontSize(nw4r::ut::Rect* /* pRect */,
                                           ContextType* pContext,
                                           u8 /* length */, void* pParam) {
    RP_ASSERT(pContext != NULL);
    RP_ASSERT(pParam != NULL);

    u16 size = *static_cast<u16*>(pParam);
    if (size == 0) {
        size = 50;
    }

    f32 scaleH = size / 100.0f;
    f32 scaleV = size / 100.0f;
    pContext->writer->SetScale(scaleH, scaleV);
}

/**
 * @brief Draws text with its reading (furigana) above it
 *
 * @param[out] pRect Text bounding box (NULL when drawing)
 * @param pContext Print context
 * @param length Tag length, in bytes
 * @param pParam Tag parameters (scale percentage, text length, reading)
 */
void RPSysTagProcessor::ProcessTagRuby(nw4r::ut::Rect* pRect,
                                       ContextType* pContext, u8 length,
                                       void* pParam) {
    RP_ASSERT(pContext != NULL);
    RP_ASSERT(pParam != NULL);

    if (!(pContext->flags & ContextType::FLAGS_CHARSPACE)) {
        pContext->writer->MoveCursorX(pContext->writer->GetCharSpace());
    }

    const u8* pParams = static_cast<const u8*>(pParam);

    // TODO: Where does the 6 come from?
    const u8 rubyLength = (length - 6) / sizeof(wchar_t);
    const wchar_t* pRuby = reinterpret_cast<const wchar_t*>(pParams + 2);

    const wchar_t* pText = pRuby + rubyLength;
    const u8 textLength = pParams[1];

    nw4r::ut::WideTextWriter rubyWriter(*pContext->writer);
    rubyWriter.SetDrawFlag(nw4r::ut::WideTextWriter::DRAWFLAG_MASK_ALIGN_V);
    rubyWriter.SetCharSpace(0.0f);
    rubyWriter.SetLineSpace(0.0f);

    u8 rubyScale = pParams[0];
    if (rubyScale == 0) {
        rubyWriter.SetScale(0.5f * rubyWriter.GetScaleH(),
                            0.5f * rubyWriter.GetScaleV());
    } else {
        rubyWriter.SetScale(rubyScale * rubyWriter.GetScaleH() / 100.0f,
                            rubyScale * rubyWriter.GetScaleV() / 100.0f);
    }

    f32 rubyWidth = rubyWriter.CalcStringWidth(pRuby, rubyLength);
    f32 textWidth = pContext->writer->CalcStringWidth(pText, textLength);
    f32 remain = textWidth - rubyWidth;

    f32 rubyX = pContext->writer->GetCursorX();
    f32 rubyY = pContext->writer->GetCursorY();

    // Spread the reading out when it is shorter than the text
    if (0.0f < remain) {
        // @bug The length is already in characters, so char space is doubled.
#if defined(BUG_FIX)
        f32 charSpace = remain / rubyLength;
#else
        f32 charSpace = remain / (rubyLength / 2);
#endif

        rubyWriter.SetCharSpace(charSpace);
        rubyX += charSpace / 2.0f;
    }

    // TODO: What should we name this?
    f32 tmp = pContext->writer->GetFontAscent() + rubyWriter.GetFontDescent();
    rubyWriter.SetCursor(rubyX, rubyY - tmp);

    if (pRect == NULL) {
        rubyWriter.Print(pRuby, rubyLength);
    }

    u32 drawFlag = pContext->writer->GetDrawFlag();
    {
        pContext->writer->SetDrawFlag(
            nw4r::ut::WideTextWriter::DRAWFLAG_MASK_ALIGN_V);

        // Center the text when it is shorter than the reading
        if (0.0f > remain) {
            pContext->writer->MoveCursorX(-remain / 2.0f);
        }

        if (pRect == NULL) {
            pContext->writer->Print(pText, textLength);
        }

        if (0.0f > remain) {
            pContext->writer->MoveCursorX(-remain / 2.0f);
        }
    }
    pContext->writer->SetDrawFlag(drawFlag);

    if (pRect != NULL) {
        f32 width = nw4r::ut::Max(rubyWidth, textWidth);

        if (!(pContext->flags & ContextType::FLAGS_CHARSPACE)) {
            pRect->SetWidth(width + pContext->writer->GetCharSpace());
        } else {
            pRect->SetWidth(width);
        }

        pRect->SetHeight(pContext->writer->GetFontHeight());
    }

    pContext->str += textLength;
}
