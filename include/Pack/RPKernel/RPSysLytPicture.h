#ifndef RP_KERNEL_LYT_PICTURE_H
#define RP_KERNEL_LYT_PICTURE_H
#include <Pack/types_pack.h>

#include <nw4r/lyt.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief NW4R layout picture extension
 */
class RPSysLytPicture : public nw4r::lyt::Picture {
public:
    /**
     * @brief Applies the color used to represent the specified player
     * @note The color is applied to TEV color register 1
     *
     * @param playerNo Player index
     */
    void applyPlayerColor(int playerNo);

    /**
     * @brief Applies the color used to represent CPU players
     * @note The color is applied to TEV color register 1
     */
    void applyCpuColor();
};

//! @}

#endif
