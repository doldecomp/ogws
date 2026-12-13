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

    void* getCameraMgr() const {
        return mpCameraMgr;
    }

    void* getPlayerMgr() const {
        return mpPlayerMgr;
    }

    void* getCourtMgr() const {
        return mpCourtMgr;
    }

    void* getEffectMgr() const {
        return mpEffectMgr;
    }

    void* getUiMgr() const {
        return mpUiMgr;
    }

private:
    char unk4[0x10 - 0x4];
    BOOL mIsPaused;    // at 0x10
    void* mpCameraMgr; // at 0x14
    void* mpPlayerMgr; // at 0x18
    void* mpCourtMgr;  // at 0x1C
    void* mpConfig;    // at 0x20
    void* mpSeqMgr;    // at 0x24
    void* mpBallMgr;   // at 0x28
    void* mpEffectMgr; // at 0x2C
    void* mpUiMgr;     // at 0x30
    char unk34[0x40 - 0x34];
};

//! @}

#endif
