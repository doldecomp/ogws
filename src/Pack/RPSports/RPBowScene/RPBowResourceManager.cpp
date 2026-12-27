#include <Pack/RPSports/RPBowScene/RPBowResourceManager.h>

RPBowResourceManager* RPBowResourceManager::spInstance = NULL;

void RPBowResourceManager::CreateInstance() {
    spInstance = new RPBowResourceManager();
}

void RPBowResourceManager::DestroyInstance() {
    delete spInstance;
    spInstance = NULL;
}

void RPBowResourceManager::Load() {
    mpCommonArchive = RPSysResourceManager::LoadGameCommonArchive();
    mpLocalArchive = RPSysResourceManager::LoadGameLocalArchive();
    mpExcelGlobal = GetCommonFile("BowExcelGlobal.bin");
}

RPBowResourceManager::~RPBowResourceManager() {}

void* RPBowResourceManager::GetCommonFile(const char* pName) {
    return RPSysResourceManager::GetFileFromArchive(mpCommonArchive, pName);
}
