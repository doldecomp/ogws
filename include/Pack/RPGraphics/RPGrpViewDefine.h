#ifndef RP_GRAPHICS_VIEW_DEFINE_H
#define RP_GRAPHICS_VIEW_DEFINE_H
#include <Pack/types_pack.h>

//! @addtogroup rp_graphics
//! @{

namespace RPGrpViewDefine {

/**
 * @brief System renderer view IDs (< RPGrpRenderer::cViewID_Max)
 */
enum EViewID {
    cViewID_System2D = 29,
    cViewID_System3D = 30,
    cViewID_HomeMenu = 31,
};

} // namespace RPGrpViewDefine

//! @}

#endif
