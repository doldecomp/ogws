#ifndef RP_SPORTS_TNS_SEQ_MGR_H
#define RP_SPORTS_TNS_SEQ_MGR_H
#include <Pack/types_pack.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Tennis game sequence manager
 */
class RPTnsSeqMgr {
public:
    RPTnsSeqMgr();

    void Reset();
    void PreCalculate();
    void PostCalculate();

private:
    char unk0[0x1B8 - 0x0];
};

//! @}

#endif
