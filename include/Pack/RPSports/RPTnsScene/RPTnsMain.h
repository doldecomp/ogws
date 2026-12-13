#ifndef RP_SPORTS_TNS_MAIN_H
#define RP_SPORTS_TNS_MAIN_H
#include <Pack/types_pack.h>

#include <Pack/RPSingleton.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Sports Pack Tennis main manager
 */
class RPTnsMain {
    RP_SINGLETON_DECL(RPTnsMain);

public:
    void Configure();
    void LoadResource();
    void Create();
    void Reset();
    void PreCalculate();
    void SubCalculate();
    void PostCalculate();
    void CalcView();
    void UserDraw();
    void pauseCallBack(bool enter);

    BOOL isPaused() const {
        return mIsPaused;
    }

private:
    char unk4[0x10 - 0x4];
    BOOL mIsPaused; // at 0x10
    char unk14[0x40 - 0x14];
};

//! @}

#endif
