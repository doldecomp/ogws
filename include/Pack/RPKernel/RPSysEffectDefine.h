#ifndef RP_KERNEL_EFFECT_DEFINE_H
#define RP_KERNEL_EFFECT_DEFINE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPKernel/RPSysEffectMgr.h>

//! @addtogroup rp_kernel
//! @{

namespace RPSysEffectDefine {

/**
 * @brief System effect draw scene IDs (< RPSysEffectMgr::cDrawSceneID_Max)
 */
enum EDrawScene {
    cDrawSceneID_Cursor = 15, //!< Cursor manager effects
};

/**
 * @brief Effect userdata flags
 */
enum EUserDataFlag {
    cUserDataFlag_Capture = 1 << 0, //!< Effect requires a framebuffer capture
    cUserDataFlag_Slow = 1 << 14,   //!< Effect renders in slow motion
    cUserDataFlag_2D = 1 << 15,     //!< Effect renders in 2D views
};

/**
 * @brief Maximum effect group ID
 */
static const u32 cGroupIDMax =
    RPSysEffectMgr::cCreatorType_Max
    << (4 /* bits for draw scene ID */ + 3 /* bits for draw group */);

} // namespace RPSysEffectDefine

//! @}

#endif
