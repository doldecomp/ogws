#ifndef RP_SPORTS_TNS_EFFECT_MGR_H
#define RP_SPORTS_TNS_EFFECT_MGR_H
#include <Pack/types_pack.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Tennis effect manager
 */
class RPTnsEffectMgr {
public:
    RPTnsEffectMgr();

    void PostCalculate();

    // TODO(Sino) These belong to an unidentified base class, which is
    // implemented in Pack/RPUtility/RPUtl_801C67B8.cpp
    void fn_801C7E80(UNKWORD arg0, UNKWORD arg1, UNKWORD arg2);
    void fn_801C8138();

private:
    char unk0[0x34 - 0x0];
};

//! @}

#endif
