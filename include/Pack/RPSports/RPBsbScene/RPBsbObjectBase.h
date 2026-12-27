#ifndef RP_BSB_OBJECT_BASE_H
#define RP_BSB_OBJECT_BASE_H
#include <Pack/types_pack.h>

// Provisional interface until RPUtlObjBase is available.
class RPUtlObjBase {
public:
    RPUtlObjBase();
    virtual ~RPUtlObjBase();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x1C();
    virtual int VF_0x20();
    virtual void Stop();
    bool IsActive() const;
    void Start(u32 flags, int value);
private:
    u8 unk_0x4[0x10];
};

#endif
