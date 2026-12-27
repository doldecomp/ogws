#ifndef RP_BOX_MII_MANAGER_H
#define RP_BOX_MII_MANAGER_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

class RPSysKokeshi;
class RPSysKokeshiIcon;
class RPSysMiddleDB;
class RPGrpModel;
class RPGrpModelRecord;

class RPUtlDohObjBase : public RP_DEBUG_STUB_1 {
public:
    RPUtlDohObjBase();
    virtual void Create();
    virtual void LoadResource();
    virtual void Reset();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
private:
    u8 pad[8];
public:
    u16 flags;
private:
    u16 reserved;
};

class RPBoxMiiManager : public RPUtlDohObjBase {
public:
    struct Models {
        RPGrpModel* head;
        RPGrpModel* body;
        u8 reserved[8];
        RPGrpModel* leftHand;
        RPGrpModel* rightHand;
    };

    RPBoxMiiManager();
    virtual ~RPBoxMiiManager();
    virtual void Create();
    virtual void LoadResource();
    virtual void Reset();

    void BindModels(u8 slot, Models& models);
    f32 GetSkill(int player) const;
    const wchar_t* GetName(u8 slot) const;
    s16 GetCpuIndex(u8 slot) const;
    s16 GetCpuRank(u8 slot) const;
    int GetHand(u8 slot) const;
    bool IsChampion(u8 slot) const;

private:
    struct Slot {
        RPSysKokeshi* avatar;
        RPSysKokeshiIcon* icon;
        u32 flags;
        s16 cpuIndex;
    };
    RPSysMiddleDB* mpDatabase;
    Slot mSlots[6];
    RPGrpModelRecord* mpRecords[2];
    u8 mRecord;
    f32 mDifficulty;
    u16 mRank;
};
#endif
