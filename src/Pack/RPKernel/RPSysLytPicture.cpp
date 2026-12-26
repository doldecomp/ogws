#include <Pack/RPKernel.h>

#include <revolution/GX.h>

/**
 * @brief Applies the color used to represent the specified player
 * @note The color is applied to TEV color register 1
 *
 * @param playerNo Player index
 */
void RPSysLytPicture::applyPlayerColor(int playerNo) {
    nw4r::lyt::Material* pMaterial = GetMaterial();

    const GXColor& color = RPSysLayout::getPlayerColor(playerNo);
    GXColorS10 tevColor = {color.r, color.g, color.b, color.a};

    pMaterial->SetTevColor(nw4r::lyt::TEVCOLOR_REG1, tevColor);
}

/**
 * @brief Applies the color used to represent CPU players
 * @note The color is applied to TEV color register 1
 */
void RPSysLytPicture::applyCpuColor() {
    nw4r::lyt::Material* pMaterial = GetMaterial();

    const GXColor& color = RPSysLayout::getCpuColor();
    GXColorS10 tevColor = {color.r, color.g, color.b, color.a};

    pMaterial->SetTevColor(nw4r::lyt::TEVCOLOR_REG1, tevColor);
}
