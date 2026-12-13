#ifndef RP_SPORTS_TNS_EVENT_BASE_H
#define RP_SPORTS_TNS_EVENT_BASE_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Base class for Tennis training/game event handlers
 */
class RPTnsEventBase : public RP_DEBUG_STUB_2 {
public:
    RPTnsEventBase();
    virtual ~RPTnsEventBase() {} // at 0x8

    virtual void OnUpdate() {} // at 0xC
};

//! @}

#endif
