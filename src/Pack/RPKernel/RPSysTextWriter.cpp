#include <Pack/RPAssert.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <nw4r/math.h>

#include <revolution/GX.h>

#include <cstdarg>

RP_SINGLETON_IMPL(RPSysTextWriter);

/**
 * @brief Constructor
 */
RPSysTextWriter::RPSysTextWriter() {
    RPSysFontManager* pFontManager = RP_GET_INSTANCE(RPSysFontManager);
    RP_ASSERT(pFontManager != NULL);

    nw4r::ut::RomFont* pRomFont = pFontManager->GetRomFont();
    RP_ASSERT(pRomFont != NULL);

    SetFont(*pRomFont);
    mIsStarted = false;
}

/**
 * @brief Destructor
 */
RPSysTextWriter::~RPSysTextWriter() {}

/**
 * @brief Resets this writer's configuration
 */
void RPSysTextWriter::Reset() {
    SetAlpha(255);

    EnableFixedWidth(false);
    SetFixedWidth(0.0f);

    ResetColorMapping();
    SetGradationMode(GRADMODE_NONE);
    SetTextColor(nw4r::ut::Color::ELEMENT_MAX);

    SetScale(1.0f, 1.0f);
    SetCursor(0.0f, 0.0f, 0.0f);

    EnableLinearFilter(true, true);
    SetTabWidth(4);
    SetCharSpace(0.0f);
    SetLineSpace(0.0f);
    SetDrawFlag(0);
}

/**
 * @brief Prints formatted text to the screen
 * @details Coordinates use a left-upper origin
 *
 * @param x Text x-position
 * @param y Text y-position
 * @param pFmt Format string
 * @param ... Format arguments
 */
void RPSysTextWriter::Printf(f32 x, f32 y, const char* pFmt, ...) {
    RP_ASSERT(pFmt != NULL);

    std::va_list list;
    va_start(list, pFmt);

    RPGrpScreen* pScreen = RPGrpRenderer::GetCurrentScreen();
    RP_ASSERT(pScreen != NULL);

    if (pScreen->GetCanvasMode() == RPGrpScreen::CANVAS_CC) {
        y = -y;
    }

    SetCursor(x, y);
    VPrintf(pFmt, list);

    va_end(list);
}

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
void RPSysTextWriter::PrintfZeroCenter(f32 x, f32 y, const char* pFmt, ...) {
    RP_ASSERT(pFmt != NULL);

    std::va_list list;
    va_start(list, pFmt);

    RPGrpScreen* pScreen = RPGrpRenderer::GetCurrentScreen();
    RP_ASSERT(pScreen != NULL);

    if (pScreen->GetCanvasMode() == RPGrpScreen::CANVAS_CC) {
        y = -y;
    }

    switch (pScreen->GetCanvasMode()) {
    case RPGrpScreen::CANVAS_CC: {
        x = x * pScreen->GetWidth() / 2;
        y = y * pScreen->GetHeight() / 2;
        break;
    }

    case RPGrpScreen::CANVAS_LU: {
        x = (x + 1.0f) * pScreen->GetWidth() / 2;
        y = (-y + 1.0f) * pScreen->GetHeight() / 2;
        break;
    }

    default: {
        break;
    }
    }

    SetCursor(x, y);
    VPrintf(pFmt, list);

    va_end(list);
}

/**
 * @brief Enters a new rendering context
 */
void RPSysTextWriter::Begin() {
    RP_ASSERT(!mIsStarted);

    mIsStarted = true;
    SetupGX();

    // Always pass the Z test (draw over everything)
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);

    nw4r::math::MTX34 pos;
    nw4r::math::MTX34Identity(&pos);

    RPGrpScreen* pScreen = RPGrpRenderer::GetCurrentScreen();
    RP_ASSERT(pScreen != NULL);

    // Correct for centered canvas mode
    if (pScreen->GetCanvasMode() == RPGrpScreen::CANVAS_CC) {
        pos._01 = -pos._01;
        pos._11 = -pos._11;
        pos._21 = -pos._21;
    }

    GXLoadPosMtxImm(pos, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
}

/**
 * @brief Exits the current rendering context
 */
void RPSysTextWriter::End() {
    RP_ASSERT(mIsStarted);
    mIsStarted = false;
}
