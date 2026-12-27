#include <Pack/RPSports/RPSportsCommon/RPSportsPhysicalMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPSystem/RPSportsPlayerData.h>
#include <Pack/RPSystem/RPSysPlayer.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>
#include <Pack/RPSystem/RPSysSystem.h>
#include <Pack/RPUtility/RPUtlRandom.h>

typedef RPSportsPlayerData PlayerData;
typedef RPSportsPhysicalMgr::Event Event;
static const f32 sWeights[5][3] = {{1.356f, 1.970f, 1.157f},
                                   {1.147f, 1.076f, 1.0f},
                                   {1.977f, 1.386f, 2.246f},
                                   {1.656f, 1.566f, 2.601f},
                                   {1.989f, 1.605f, 1.762f}};
static const Event sStamina[] = {{0, 0, 1}, {1, 2, 1}, {4, 1, 1}, {3, 2, 1}};
static const Event sSpeed[] = {{0, 1, 1}, {1, 1, 1}, {2, 0, 1}, {2, 1, 1},
                               {2, 2, 1}, {4, 0, 1}, {4, 2, 1}, {3, 1, 1}};
static const Event sBalance[] = {{0, 2, 1}, {1, 0, 1}, {3, 0, 1}};
static const u16 sOrder[][3] = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2},
                                {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};
static const Event* sGroups[] = {sStamina, sSpeed, sBalance};
static const u16 sCounts[] = {4, 8, 3};
static const u16 sDefaults[] = {0, 5, 1};

void RPSportsPhysicalMgr::SelectEvents(s32* sports, s32* games,
                                       bool allowBowling) {
    u16 order = RPUtlRandom::getU32(6);
    Event event = PickEvent(sCounts[0], sDefaults[0], sGroups[0], allowBowling);
    sports[sOrder[order][0]] = event.sport;
    games[sOrder[order][0]] = event.game;

    event = PickEvent(sCounts[1], sDefaults[1], sGroups[1], allowBowling);
    const u16* indices = sOrder[order];
    u16 index1 = indices[1];
    sports[index1] = event.sport;
    games[index1] = event.game;

    event = PickEvent(sCounts[2], sDefaults[2], sGroups[2], allowBowling);
    u16 index2 = indices[2];
    sports[index2] = event.sport;
    games[index2] = event.game;
}

bool RPSportsPhysicalMgr::HasBowling(const s32* sports) {
    for (int i = 0; i < 3; ++i)
        if (sports[i] == PlayerData::ESport_Bow)
            return true;
    return false;
}

void RPSportsPhysicalMgr::GetMonthHistory(u16 date, int monthsBack,
                                          MonthHistory* out) {
    out->count = 0;
    PlayerData* data =
        RPSysPlayerMgr::GetInstance()->getPlayer(0)->getSportsPlayerData();
    OSCalendarTime current = DecodeDate(date);
    int year = current.year;
    int month = current.month - monthsBack;
    if (month < 0) {
        month += 12;
        --year;
    }
    u16 last = data->getPhysicalEndLastDate();
    if (last && date >= last) {
        OSCalendarTime t;
        t = DecodeDate(last);
        if (year == t.year && month == t.month) {
            u16 sum = 0;
            for (int i = 0; i < 3; ++i)
                sum += data->getPhysicalStat(PlayerData::EStat(i));
            MonthHistory::Entry& entry = out->entries[out->count];
            entry.date = last;
            entry.sum = sum;
            ++out->count;
        }
    }
    for (int i = 0; i < 91; ++i) {
        u16 d = data->getPhysicalDateHistory(i);
        if (d && date >= d) {
            OSCalendarTime t;
            t = DecodeDate(d);
            if (year == t.year && month == t.month) {
                u16 sum = data->getPhysicalStatSumHistory(i);
                MonthHistory::Entry& entry = out->entries[out->count];
                entry.date = d;
                entry.sum = sum;
                if (static_cast<int>(++out->count) >= 31)
                    break;
            }
        }
    }
}

OSCalendarTime RPSportsPhysicalMgr::DecodeDate(u16 date) {
    u32 year = 0, month = 0, day = 0;
    RPSysSystem::GetInstance()->getCalendarTime(&date, year, month, day);
    OSCalendarTime t;
    t.sec = 0;
    t.min = 0;
    t.hour = 0;
    t.mday = day;
    t.month = month - 1;
    t.year = year;
    t.wday = 0;
    t.yday = 0;
    t.msec = 0;
    t.usec = 0;
    OSTicksToCalendarTime(OSCalendarTimeToTicks(&t), &t);
    return t;
}

void RPSportsPhysicalMgr::BeginAsync(s32* sports, s32* games) {
    Begin(sports, games, true);
}
void RPSportsPhysicalMgr::FinishAsync(int result) {
    Finish(result, true);
}
bool RPSportsPhysicalMgr::IsSaveComplete() {
    return RPSysSaveDataMgr::GetInstance()->isAsyncFinish();
}

u8 RPSportsPhysicalMgr::CalcAge(u32 sum) {
    f32 weight = 0.0f;
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 3; ++j)
            weight += sWeights[i][j];
    weight /= 15.0f;
    u16 score = sum / weight;
    if (score >= 1800)
        return 20;
    if (score >= 1200)
        return -1.0f / 60 * (score - 1200) + 30;
    if (score >= 900)
        return -1.0f / 30 * (score - 900) + 40;
    if (score >= 300)
        return -1.0f / 15 * (score - 300) + 80;
    return 80;
}

bool RPSportsPhysicalMgr::CanPlay(u16 date) {
    PlayerData* data =
        RPSysPlayerMgr::GetInstance()->getPlayer(0)->getSportsPlayerData();
    u16 prior = data->getPhysicalBeginLastDate();
    if (prior == date)
        return false;
    prior = data->getPhysicalEndLastDate();
    if (prior == date)
        return false;
    for (int i = 0; i < 91; ++i) {
        prior = data->getPhysicalDateHistory(i);
        if (prior == date)
            return false;
    }
    return true;
}
u16 RPSportsPhysicalMgr::Today() {
    return RPSysSystem::GetInstance()->getCalendarTime16();
}
u16 RPSportsPhysicalMgr::LastEndDate() {
    return RPSysPlayerMgr::GetInstance()
        ->getPlayer(0)
        ->getSportsPlayerData()
        ->getPhysicalEndLastDate();
}
u16 RPSportsPhysicalMgr::LastBeginDate() {
    return RPSysPlayerMgr::GetInstance()
        ->getPlayer(0)
        ->getSportsPlayerData()
        ->getPhysicalBeginLastDate();
}

u8 RPSportsPhysicalMgr::DaysInMonth(int year, int month) {
    OSCalendarTime t;
    t.sec = 0;
    t.min = 0;
    t.hour = 0;
    t.mday = 1;
    t.month = month;
    t.year = year;
    if (month > 11) {
        t.month -= 12;
        ++t.year;
    }
    t.wday = 0;
    t.yday = 0;
    t.msec = 0;
    t.usec = 0;
    OSTicksToCalendarTime(OSCalendarTimeToTicks(&t) - 1, &t);
    return t.mday;
}

static inline u16 WeightedScore(RPSportsStaticMem* mem, int i, int sport,
                                int game) {
    f32 value = mem->GetScore(i);
    u16 score = value * sWeights[sport][game];
    if (score > 1000)
        score = 1000;
    return score;
}

u16 RPSportsPhysicalMgr::GetCurrentStat(int stat) {
    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    for (int i = 0; i < 3; ++i) {
        s32 sport, game;
        mem->GetEvent(&sport, &game, i);
        if (GetStatIndex(sport, game) == stat)
            return WeightedScore(mem, i, sport, game);
    }
    return 0;
}
u16 RPSportsPhysicalMgr::GetLastStat(int stat) {
    PlayerData* data =
        RPSysPlayerMgr::GetInstance()->getPlayer(0)->getSportsPlayerData();
    if (data->getPhysicalEndLastDate()) {
        for (int i = 0; i < 3; ++i) {
            int event = data->getPhysicalEvent(i);
            if (GetStatIndex(event / 3, event % 3) == stat)
                return data->getPhysicalStat(PlayerData::EStat(i));
        }
    }
    return 0;
}
bool RPSportsPhysicalMgr::IsFirstPlay() {
    PlayerData* data =
        RPSysPlayerMgr::GetInstance()->getPlayer(0)->getSportsPlayerData();
    if (!data->getPhysicalEndCount() && !data->getPhysicalBeginLastDate())
        return true;
    return false;
}

void RPSportsPhysicalMgr::FormatDate(u32 year, u32 month, u32 day,
                                     wchar_t* text, int, int digits) {
    typedef RPSysProjectLocal Local;
    Local::EArea area = Local::GetInstance()->getLocale();
    switch (area) {
    case Local::EArea_Japan:
        (&text[digits])[0] = ' ';
        (&text[digits])[1] = '/';
        (&text[digits])[2] = ' ';
        (&text[digits])[5] = ' ';
        (&text[digits])[6] = '/';
        (&text[digits])[7] = ' ';
        break;
    case Local::EArea_Germany:
        text[2] = ' ';
        text[3] = '.';
        text[4] = ' ';
        text[7] = ' ';
        text[8] = '.';
        text[9] = ' ';
        break;
    default:
        text[2] = ' ';
        text[3] = '/';
        text[4] = ' ';
        text[7] = ' ';
        text[8] = '/';
        text[9] = ' ';
        break;
    }
    int pos;
    switch (area) {
    case Local::EArea_Japan:
        pos = 0;
        break;
    default:
        pos = 10;
        break;
    }
    if (digits == 4) {
        text[pos] = year / 1000 + '0';
        text[pos + 1] = year % 1000 / 100 + '0';
        pos += 2;
    }
    text[pos] = year % 100 / 10 + '0';
    text[pos + 1] = year % 10 + '0';
    switch (area) {
    case Local::EArea_Japan:
        pos = digits + 3;
        break;
    case Local::EArea_USA:
        pos = 0;
        break;
    default:
        pos = 5;
        break;
    }
    text[pos] = month / 10 + '0';
    text[pos + 1] = month % 10 + '0';
    switch (area) {
    case Local::EArea_Japan:
        pos = digits + 8;
        break;
    case Local::EArea_USA:
        pos = 5;
        break;
    default:
        pos = 0;
        break;
    }
    text[pos] = day / 10 + '0';
    text[pos + 1] = day % 10 + '0';
    (&text[digits])[10] = 0;
}

Event RPSportsPhysicalMgr::PickEvent(u32 count, u16 fallback, const Event* list,
                                     bool allowBowling) {
    PlayerData* data =
        RPSysPlayerMgr::GetInstance()->getPlayer(0)->getSportsPlayerData();
    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    u16 index = 0;
    bool found = false;
    if (!data->getPhysicalEndCount())
        found = false;
    else {
        for (u32 attempt = 0; attempt < 30; ++attempt) {
            index = RPUtlRandom::getU32(count);

            if (!data->getTrainingPlayCount(
                    PlayerData::ESport(list[index].sport),
                    PlayerData::EGame(list[index].game)))
                continue;
            u8 event = mem->GetEventIndex(list[index].sport, list[index].game);
            bool repeat = false;
            for (u8 j = 0; j < 3; ++j) {
                if (event == data->getPhysicalEvent(j)) {
                    repeat = true;
                    break;
                }
            }
            if (repeat)
                continue;
            if (!allowBowling && list[index].sport == PlayerData::ESport_Bow)
                continue;
            found = true;
            break;
        }
    }
    if (!found)
        index = fallback;
    return list[index];
}

void RPSportsPhysicalMgr::Begin(s32* sports, s32* games, bool async) {
    RPSysPlayerMgr* mgr = RPSysPlayerMgr::GetInstance();
    PlayerData* data = mgr->getPlayer(0)->getSportsPlayerData();
    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    mem->SetEvents(sports, games);
    for (int i = 0; i < 3; ++i)
        mem->SetScore(0, i);
    data->setPhysicalBeginLastDate(
        RPSysSystem::GetInstance()->getCalendarTime16());
    mgr->saveAllData();
    RPSysSaveDataMgr* save = RPSysSaveDataMgr::GetInstance();
    if (async)
        save->saveAsync();
    else
        save->savePackFileSync();
}

struct FitnessResult {
    int age, previousAge;
    u16 firstDate, date;
    u32 count;
    int result;
};
extern "C" {
extern void* lbl_804BF760;
void fn_80211CB4(void*, FitnessResult*);
}

void RPSportsPhysicalMgr::Finish(int result, bool async) {
    RPSysPlayerMgr* mgr = RPSysPlayerMgr::GetInstance();
    PlayerData* data = mgr->getPlayer(0)->getSportsPlayerData();
    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    u16 date = data->getPhysicalBeginLastDate();
    u16 count = data->getPhysicalEndCount();
    if (!count)
        data->setPhysicalEndFirstDate(date);
    if (count < 65535)
        data->setPhysicalEndCount(count + 1);
    u16 previous = 0;
    if (data->getPhysicalEndLastDate()) {
        previous = 0;
        for (int i = 0; i < 3; ++i)
            previous += data->getPhysicalStat(PlayerData::EStat(i));
        u16 oldest = date;
        int index = 90;
        for (int i = 90; i >= 0; --i) {
            if (data->getPhysicalDateHistory(i) < oldest) {
                oldest = data->getPhysicalDateHistory(i);
                index = i;
            }
        }
        u16 score = data->getPhysicalStatSumHistory(90);
        u16 d = data->getPhysicalDateHistory(90);
        data->setPhysicalStatSumHistory(score, index);
        data->setPhysicalDateHistory(d, index);
        for (int i = 89; i >= 0; --i) {
            score = data->getPhysicalStatSumHistory(i);
            d = data->getPhysicalDateHistory(i);
            data->setPhysicalStatSumHistory(score, i + 1);
            data->setPhysicalDateHistory(d, i + 1);
        }
        data->setPhysicalStatSumHistory(previous, 0);
        data->setPhysicalDateHistory(data->getPhysicalEndLastDate(), 0);
    }
    s32 sport, game;
    for (int i = 0; i < 3; ++i) {
        mem->GetEvent(&sport, &game, i);
        data->setPhysicalStat(WeightedScore(mem, i, sport, game),
                              PlayerData::EStat(i));
    }
    for (int i = 0; i < 3; ++i) {
        mem->GetEvent(&sport, &game, i);
        data->setPhysicalEvent(mem->GetEventIndex(sport, game), i);
    }
    u16 sum = 0;
    for (int i = 0; i < 3; ++i)
        sum += data->getPhysicalStat(PlayerData::EStat(i));
    for (int i = 0; i < 3; ++i) {
        mem->GetEvent(&sport, &game, i);
        if (data->getPhysicalStatSumBest(PlayerData::ESport(sport),
                                         PlayerData::EGame(game)) < sum)
            data->setPhysicalStatSumBest(sum, PlayerData::ESport(sport),
                                         PlayerData::EGame(game));
    }
    FitnessResult info;
    info.age = CalcAge(sum);
    if (data->getPhysicalEndLastDate())
        info.previousAge = CalcAge(previous);
    else
        info.previousAge = info.age;
    info.firstDate = data->getPhysicalEndFirstDate();
    info.date = date;
    info.count = data->getPhysicalEndCount();
    info.result = result;
    data->setPhysicalEndLastDate(date);
    data->setPhysicalBeginLastDate(0);
    fn_80211CB4(lbl_804BF760, &info);
    mgr->saveAllData();
    RPSysSaveDataMgr* save = RPSysSaveDataMgr::GetInstance();
    if (async)
        save->saveAsync();
    else
        save->savePackFileSync();
}

int RPSportsPhysicalMgr::GetStatIndex(int sport, int game) {
    for (int i = 0; i < sCounts[0]; ++i)
        if (sport == sGroups[0][i].sport && game == sGroups[0][i].game)
            return 0;
    int speedCount = sCounts[1];
    for (int i = 0; i < speedCount; ++i)
        if (sport == sGroups[1][i].sport && game == sGroups[1][i].game)
            return 1;
    // The original reuses the second bound. All remaining valid events are in
    // the first three slots.
    for (int i = 0; i < speedCount; ++i)
        if (sport == sGroups[2][i].sport && game == sGroups[2][i].game)
            return 2;
    return 0;
}
