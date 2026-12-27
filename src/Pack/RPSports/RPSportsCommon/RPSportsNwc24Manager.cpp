#include <Pack/RPSports/RPSportsCommon/RPSportsNwc24Manager.h>

#include <Pack/RPSystem/RPSysPlayerMgr.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>

RPSportsNwc24Manager::RPSportsNwc24Manager(EGG::Heap* pHeap)
    : RPSysNwc24Manager(pHeap) {}

RPSportsNwc24Manager::~RPSportsNwc24Manager() {}

void RPSportsNwc24Manager::commitMail(const wchar_t* pAltName,
                                      const wchar_t* pMsg, RPTime16 date,
                                      const RPSysAvatar* pAvatar, int category,
                                      int argc, ...) {
    std::va_list argv;
    va_start(argv, argc);
    commitMailV(pAltName, pMsg, date, pAvatar, category, argc, argv);
    va_end(argv);
}

void RPSportsNwc24Manager::commitMailV(const wchar_t* pAltName,
                                       const wchar_t* pMsg, RPTime16 date,
                                       const RPSysAvatar* pAvatar, int category,
                                       int argc, std::va_list argv) {
    static const u16 limits[] = {20, 30, 0xFFFF};
    RPSysSaveDataMgr* pSave = RP_GET_INSTANCE(RPSysSaveDataMgr);
    RPSportsSystemData data = pSave->getSportsSystemData();
    u8 count;
    if (date == data.getPhysicalEndLastDate()) {
        count = data.getPhysicalEndCount();
    } else {
        count = 0;
    }

    bool sent = false;
    if (limits[category] > count || category == 2) {
        sent = RPSysNwc24Manager::commitMail(pAltName, pMsg, date, pAvatar,
                                             argc, argv);
    }

    if (count < 0xFF && sent) {
        data.setPhysicalEndLastDate(date);
        data.setPhysicalEndCount(count + 1);
        pSave->setSportsSystemData(data);
    }
}

bool RPSportsNwc24Manager::isFirstPlay(s32 player) const {
    const RPSysPlayer* pPlayer = RP_GET_INSTANCE(RPSysPlayerMgr)->getPlayer(player);
    return pPlayer->getSportsPlayerData()->isFirstPlay();
}

void RPSportsNwc24Manager::setFirstPlay(s32 player) {
    const RPSysPlayer* pPlayer = RP_GET_INSTANCE(RPSysPlayerMgr)->getPlayer(player);
    pPlayer->getSportsPlayerData()->setFirstPlay();
}
