#ifndef RP_SPORTS_PHYSICAL_MGR_H
#define RP_SPORTS_PHYSICAL_MGR_H
#include <Pack/types_pack.h>

#include <revolution/OS/OSTime.h>

class RPSportsPhysicalMgr {
public:
    struct Event {
        s32 sport, game, weight;
    };
    struct MonthHistory {
        u16 count;
        struct Entry {
            u16 date, sum;
        } entries[31];
    };
    static void SelectEvents(s32* sports, s32* games, bool allowBowling);
    static bool HasBowling(const s32* sports);
    static void GetMonthHistory(u16 date, int monthsBack, MonthHistory* out);
    static OSCalendarTime DecodeDate(u16 date) DECOMP_DONT_INLINE;
    static void BeginAsync(s32* sports, s32* games);
    static void FinishAsync(int result);
    static bool IsSaveComplete();
    static u8 CalcAge(u32 sum);
    static bool CanPlay(u16 date);
    static u16 Today();
    static u16 LastEndDate();
    static u16 LastBeginDate();
    static u8 DaysInMonth(int year, int month);
    static u16 GetCurrentStat(int stat);
    static u16 GetLastStat(int stat);
    static bool IsFirstPlay();
    static void FormatDate(u32 year, u32 month, u32 day, wchar_t* text,
                           int size, int digits);
    static Event PickEvent(u32 count, u16 fallback, const Event* list,
                           bool allowBowling);
    static void Begin(s32* sports, s32* games, bool async);
    static void Finish(int result, bool async);
    static int GetStatIndex(int sport, int game);
};
#endif
