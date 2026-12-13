#ifndef RP_SPORTS_TNS_COURT_MGR_H
#define RP_SPORTS_TNS_COURT_MGR_H
#include <Pack/types_pack.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Tennis court manager
 */
class RPTnsCourtMgr {
public:
    RPTnsCourtMgr();

    void Create();
    void Reset();
    void PreCalculate();
    void SubCalculate();
    void PostCalculate();
    void CalcView();

    void fn_8022CD70();

    f32 GetUnkC() const {
        return unkC;
    }

private:
    char unk0[0xC - 0x0];
    f32 unkC; // at 0xC
    char unk10[0x28 - 0x10];
};

//! @}

#endif
