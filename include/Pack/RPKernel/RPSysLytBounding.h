#ifndef RP_KERNEL_LYT_BOUNDING_H
#define RP_KERNEL_LYT_BOUNDING_H
#include <Pack/types_pack.h>

#include <egg/math.h>

#include <nw4r/lyt.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief NW4R layout bounding extension
 */
class RPSysLytBounding : public nw4r::lyt::Bounding {
public:
    /**
     * @brief Tests whether the specified point falls within this bounding pane
     *
     * @param drawInfo Pane draw info
     * @param point Point to test
     */
    bool isInsideBounding(const nw4r::lyt::DrawInfo& drawInfo,
                          const EGG::Vector2f& point);
};

//! @}

#endif
