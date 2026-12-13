#ifndef RP_SPORTS_TNS_RULE_BASE_H
#define RP_SPORTS_TNS_RULE_BASE_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Base class for Tennis match & training rules
 */
class RPTnsRuleBase : public RP_DEBUG_STUB_2 {
public:
    struct BallEvent {
        u8 unk0[0x8];
        nw4r::math::VEC3 pos; // at 0x8

        nw4r::math::VEC3 getPos() const {
            return pos;
        }
    };

public:
    RPTnsRuleBase();
    virtual ~RPTnsRuleBase(); // at 0x8

    virtual void OnReset();                  // at 0xC
    virtual void OnStart();                  // at 0x10
    virtual void OnCalculate();              // at 0x14
    virtual void OnPointEnd();               // at 0x18
    virtual void OnEvent(s32 arg, s32 type); // at 0x1C

    void Reset();
    void Start();
    void Calculate();
    bool IsServer(s32 player);
    s32 GetServer();
    void UpdateSeatMap();
    void PointEnd();
    void NotifyEvent(s32 arg, s32 type);
    void PlaySystemSe(u32 soundId);
    s32 GetPartner(s32 player);
    void ShowCallout(const BallEvent* pEvent, s32, s32);

protected:
    s32 unk4;             // at 0x4
    s32 mServerSlot;      // at 0x8
    s32 unkC;             // at 0xC
    s32 unk10;            // at 0x10
    s32 unk14;            // at 0x14
    s32 mSeatOrder[4];    // at 0x18
    s32 mPlayerToSeat[4]; // at 0x28
};

//! @}

#endif
