#ifndef RP_SPORTS_BOW_RESOURCE_MANAGER_H
#define RP_SPORTS_BOW_RESOURCE_MANAGER_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

//! @addtogroup rp_bow
//! @{

class RPBowResourceManager : public IRPSysHostIOSocket {
public:
    static void CreateInstance();
    static void DestroyInstance();

    static RPBowResourceManager* GetInstance() {
        return spInstance;
    }

    void Load();
    void* GetCommonFile(const char* pName);

private:
    RPBowResourceManager() : mpExcelGlobal(NULL) {}
    virtual ~RPBowResourceManager();

    void* mpExcelGlobal;           // at 0x4
    EGG::Archive* mpCommonArchive; // at 0x8
    EGG::Archive* mpLocalArchive;  // at 0xC

    static RPBowResourceManager* spInstance;
};

//! @}
#endif
