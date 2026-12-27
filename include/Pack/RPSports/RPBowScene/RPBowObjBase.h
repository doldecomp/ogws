#ifndef RP_SPORTS_BOW_OBJ_BASE_H
#define RP_SPORTS_BOW_OBJ_BASE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

//! @addtogroup rp_bow
//! @{

/**
 * @brief Common callbacks for objects registered with the bowling scene.
 */
class RPBowObjBase : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPBowObjBase() {}      // at 0x8
    virtual void resetScene();      // at 0xC
    virtual void draw(void* pCtx);  // at 0x10
    virtual void update();          // at 0x14
    virtual void VF_0x18();         // at 0x18
    virtual void VF_0x1C(int flag); // at 0x1C
    virtual void VF_0x20(int flag); // at 0x20
};

//! @}

#endif
