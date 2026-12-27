#include <RPSports/RPSportsCommon/RPSportsAppMiiManager.h>
#include <Pack/RPSystem.h>

#include <cstring>

/**
 * @brief Constructor
 *
 * @param pHeap Heap to use for allocations
 */
RPSportsAppMiiManager::RPSportsAppMiiManager(EGG::Heap *pHeap) : RPSysAppMiiManager(60, pHeap)
{
}

/**
 * @brief Destructor
 */
RPSportsAppMiiManager::~RPSportsAppMiiManager()
{
}

void RPSportsAppMiiManager::LoadResource() {
    EGG::Archive* archive =
        RP_GET_INSTANCE(RPSysResourceManager)->GetStaticCommonArchive();
    for (u16 i = 0; i < GetNumData(); ++i) {
        char path[64];
        char number[4];
        number[0] = '0';
        if (i / 10 == 0) {
            number[1] = '0';
        } else {
            number[1] = '0' + (i % 100) / 10;
        }
        number[2] = '0' + i % 10;
        number[3] = '\0';

        std::strcpy(path, "CPUMii/cpu_mii_");
        std::strcat(path, number);
        std::strcat(path, ".rcd");
        mppCharData[i] = static_cast<RFLCharData*>(
            RPSysResourceManager::GetFileFromArchive(archive, path));
    }
}
