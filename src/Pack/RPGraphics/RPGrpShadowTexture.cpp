#include <Pack/RPGraphics.h>

#include <cstdio>

/**
 * @brief Replaces a texture on the specified model
 *
 * @param pModel Target model
 * @param pName Texture name (format string)
 * @param ... Format string arguments
 */
void RPGrpShadowTexture::Replace(RPGrpModel* pModel, const char* pName, ...) {
    struct {
        std::va_list list;
        char buffer[256];
    } format;
    va_start(format.list, pName);

    // @bug Unsafe string operations
#if defined(BUG_FIX)
    std::vsnprintf(format.buffer, sizeof(format.buffer), pName, format.list);
#else
    std::vsprintf(format.buffer, pName, format.list);
#endif

    EGG::ShadowTexture::Replace(pModel->GetModelEx(), format.buffer);

    va_end(format.list);
}

/**
 * @brief Adds a new model to the shadow texture
 *
 * @param pModel Model
 * @param density Model density
 */
void RPGrpShadowTexture::AddModel(RPGrpModel* pModel, f32 density) {
    AddModelEx(pModel->GetModelEx(), density);
}

/**
 * @brief Adds a new model with materials to the shadow texture
 *
 * @param pModel Model
 * @param density Model density
 */
void RPGrpShadowTexture::AddModelUseMaterial(RPGrpModel* pModel, f32 density) {
    AddModelEx(pModel->GetModelEx(), density);
    m_mdlList[m_mdlNum - 1].useMat = true;
}
