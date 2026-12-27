#include <Pack/RPSports/RPSportsCommon/RPSportsMailMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsNwc24Manager.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPhysicalMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayer.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSystem/RPSysSystem.h>
#include <wchar.h>

extern "C" {
void fn_80213E14(RPSportsMailMgr*, RPSportsMailMgr::List*, RPSportsPlayer*,
                 int, RPSportsStaticMem*, bool);
void fn_80213B60(RPSportsMailMgr*, RPSportsMailMgr::List*, RPSportsPlayer*,
                 int, RPSportsStaticMem*, bool);
void fn_802131C8(RPSportsMailMgr*, RPSportsMailMgr::List*, RPSportsPlayer*,
                 int, int, int, RPSportsStaticMem*, FitnessResult*);
void fn_801833B4(RPSysSystem*, u32*, u32*, u32*, u32*, u32*, u32*);
}

RPSportsMailMgr* RPSportsMailMgr::spInstance;

void RPSportsMailMgr::RecordGame(RPSportsPlayer* const arg, int sport, int mode,
                                  int event, bool preview) {
    RPSportsPlayer* player = arg;
    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    RPSysKokeshiIcon* icon = player->GetIcon();
    list.count = 0;
    list.current = 0;
    u8 id = icon->GetGenInfo().GetPlayerNo();
    if (!manager->isFirstPlay(id) || preview) {
        list.Append(0, 0, 0);
        if (!preview)
            manager->setFirstPlay(id);
    }
    if (mode == 0)
        fn_80213E14(this, &list, player, sport, mem, preview);
    if (mode == 1)
        fn_80213B60(this, &list, player, sport, mem, preview);
    fn_802131C8(this, &list, player, sport, mode, event, mem, NULL);
}

void RPSportsMailMgr::RecordFitness(FitnessResult* result) {
    RPSysKokeshiIcon* icon = result->icon;
    list.count = 0;
    list.current = 0;
    int id = icon->GetGenInfo().GetPlayerNo();
    if (!manager->isFirstPlay(id)) {
        list.Append(0, 0, 0);
        manager->setFirstPlay(id);
    }
    int delta = result->age - result->previousAge;
    if (delta < -9)
        list.Append(30, -1, 42);
    else if (delta < 0)
        list.Append(30, -1, 43);
    else if (delta > 9)
        list.Append(30, -1, 45);
    else if (delta > 0)
        list.Append(30, -1, 44);
    else
        list.Append(30, -1, 46);
    fn_802131C8(this, &list, NULL, 0, 2, 0, NULL, result);
}

void RPSportsMailMgr::FormatDateTime(wchar_t* out, int, u16 date, u32 time) {
    wchar_t buffer[128];
    out[0] = 0;
    RPSysSystem* system = RPSysSystem::GetInstance();
    OSCalendarTime calendar = RPSportsPhysicalMgr::DecodeDate(date);
    ++calendar.month;
    RPSysStringUtility::GetStringHalfSizeDate(calendar.year, calendar.month,
                                              calendar.mday, buffer, 128, 4);
    wcscat(out, buffer);
    wcscat(out, L" ");
    wcscat(out, message->GetMsg(0x698D, calendar.wday));
    wcscat(out, L" ");
    u32 stamp = time;
    u32 year, month, day, hour, minute;
    fn_801833B4(system, &stamp, &year, &month, &day, &hour, &minute);
    RPSysStringUtility::GetStringHalfSizeTime(hour, minute, buffer, 128);
    wcscat(out, buffer);
}

void RPSportsMailMgr::Begin() {}
void RPSportsMailMgr::End() {}

void RPSportsMailMgr::Configure(RPSysMessage* msg, EGG::Heap* heap) {
    manager = new (heap, 4) RPSportsNwc24Manager(heap);
    message = msg;
    active = false;
}

RPSportsMailMgr::~RPSportsMailMgr() {}

void RPSportsMailMgr::DestroyInstance() {
    delete spInstance;
    spInstance = NULL;
}

void RPSportsMailMgr::CreateInstance() {
    spInstance = new RPSportsMailMgr;
}
