#include <Pack/RPSports/RPGolScene.h>
#include <Pack/RPSystem.h>

RP_SINGLETON_IMPL(RPGolResourceManager);

RPGolResourceManager::RPGolResourceManager()
    : mppArchives(NULL), unk8(NULL), unkC(NULL), unk10(NULL), unk14(NULL) {}

RPGolResourceManager::~RPGolResourceManager() {}

void RPGolResourceManager::getGameArchive(const char* pName) {
    RP_GET_INSTANCE(RPGolResourceManager)->mppArchives[EArchive_GameCommon] =
        RPSysResourceManager::LoadGameCommonArchive();
    RPSysResourceManager::LoadGameStageArchive(pName);
}

void* RPGolResourceManager::hasFile(const char* pName, EArchive archive) {
    return RPSysResourceManager::GetFileFromArchive(
        RP_GET_INSTANCE(RPGolResourceManager)->mppArchives[archive], pName);
}

bool RPGolResourceManager::checkFile(const char* pName, EArchive archive) {
    return (RP_GET_INSTANCE(RPGolResourceManager)->mppArchives[archive])
               ->getFile(pName, NULL) != NULL;
}

RPGrpHandle RPGolResourceManager::createModel(const char* pName,
                                              EArchive archive) {
    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();

    void* pFileData = RPSysResourceManager::GetFileFromArchive(
        (RP_GET_INSTANCE(RPGolResourceManager)->mppArchives[archive]), pName);
    return pResMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFileData);
}
