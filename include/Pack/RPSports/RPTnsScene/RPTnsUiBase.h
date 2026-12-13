#ifndef RP_SPORTS_TNS_UI_BASE_H
#define RP_SPORTS_TNS_UI_BASE_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Base class for Tennis UI layout elements
 */
class RPTnsUiBase : public RP_DEBUG_STUB_2 {
public:
    RPTnsUiBase();
    virtual ~RPTnsUiBase() {} // at 0x8

    virtual void OnCreate();           // at 0xC
    virtual void OnReset();            // at 0x10
    virtual void OnCalculate();        // at 0x14
    virtual void OnDraw();             // at 0x18
    virtual void OnPause();            // at 0x1C
    virtual void VF_0x20(bool) {}      // at 0x20

    void Create();
    void Reset();
    void Calculate();
    void Draw();
    void Pause();

protected:
    BOOL mIsVisible; // at 0x4
};

//! @}

#endif
