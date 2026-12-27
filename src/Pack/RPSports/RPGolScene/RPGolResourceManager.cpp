#include <Pack/RPSports/RPGolScene.h>
#include <Pack/RPSystem.h>

RP_SINGLETON_IMPL(RPGolResourceManager);

RPGolResourceManager::RPGolResourceManager() {
    for (int i = 0; i < EArchive_Max; ++i) {
        mpArchives[i] = NULL;
    }
}

RPGolResourceManager::~RPGolResourceManager() {}

void RPGolResourceManager::getGameArchive(const char* pName) {
    RPGolResourceManager* mgr = RP_GET_INSTANCE(RPGolResourceManager);
    mgr->mpArchives[EArchive_GameCommon] =
        RPSysResourceManager::LoadGameCommonArchive();
    mgr->mpArchives[EArchive_GameStage] =
        RPSysResourceManager::LoadGameStageArchive(pName);
}

void* RPGolResourceManager::hasFile(const char* pName, EArchive archive) {
    return RPSysResourceManager::GetFileFromArchive(
        RP_GET_INSTANCE(RPGolResourceManager)->mpArchives[archive], pName);
}

bool RPGolResourceManager::checkFile(const char* pName, EArchive archive) {
    return (RP_GET_INSTANCE(RPGolResourceManager)->mpArchives[archive])
               ->getFile(pName, NULL) != NULL;
}

RPGrpHandle RPGolResourceManager::createModel(const char* pName,
                                              EArchive archive) {
    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();

    void* pFileData = RPSysResourceManager::GetFileFromArchive(
        (RP_GET_INSTANCE(RPGolResourceManager)->mpArchives[archive]), pName);
    return pResMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFileData);
}
