#ifndef RP_SPORTS_TNS_PLAYER_MGR_H
#define RP_SPORTS_TNS_PLAYER_MGR_H
#include <Pack/types_pack.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Tennis player manager
 */
class RPTnsPlayerMgr {
public:
    RPTnsPlayerMgr();

    void Create();
    void Reset();
    void PreCalculate();
    void SubCalculate();
    void PostCalculate();
    void CalcView();

    void fn_80220D34();

private:
    char unk0[0x304 - 0x0];
};

//! @}

#endif
