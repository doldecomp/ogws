#ifndef RP_SPORTS_BOW_MODEL_PAIR_H
#define RP_SPORTS_BOW_MODEL_PAIR_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

//! @addtogroup rp_bow
//! @{

struct RPGrpModelPair {
    // total size: 0x8
    RPGrpModel* pRealModel;        // offset 0x0, size 0x4
    RPGrpModel* pReflectionModel;  // offset 0x4, size 0x4
};

//! @}

#endif
