#ifndef RP_SPORTS_TNS_UI_MGR_H
#define RP_SPORTS_TNS_UI_MGR_H
#include <Pack/types_pack.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Tennis user interface manager
 */
class RPTnsUiMgr {
public:
    RPTnsUiMgr();

    void Create();
    void Reset();
    void PreCalculate();
    void CalcView();
    void PauseCallBack(bool enter);

    UNKTYPE* GetUnkC() const {
        return unkC;
    }

private:
    char unk0[0xC - 0x0];
    UNKTYPE* unkC; // at 0xC
    char unk10[0x30 - 0x10];
};

//! @}

#endif
