#include <Pack/RPSports/RPSportsCommon/RPSportsPhysicalGraph.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLayoutUtility.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPhysicalMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPhysicalText.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <cmath>

using nw4r::lyt::Pane;
using nw4r::math::VEC2;

static const char* sAnchorNames[] = {"N_tCT_00", "N_tCC_00", "N_tLB_00", "N_tRB_00"};
static const char* sCornerNames[] = {"N_lLB_00", "N_lRB_00", "N_lLT_00", "N_lRT_00"};

// Kept separate from UpdatePosition to preserve the original register allocation.
void RPSportsPhysicalGraph::BindLayout(RPSysLayout* layout) {
    layout->calc();
    VEC2 center;
    for (int i = 0; i < 4; ++i) {
        center = RPSportsLayoutUtility::GetPaneCenter(layout->findPane(sAnchorNames[i]));
        anchors[i].x = center.x;
        anchors[i].y = center.y;
        anchors[i].z = -120.0f;
    }
    for (int i = 0; i < 4; ++i) {
        corners[i] = RPSportsLayoutUtility::GetPaneCenter(layout->findPane(sCornerNames[i]));
    }
}

inline void RPSportsPhysicalGraph::UpdateMonthPanes() {
    panes[0]->SetVisible(false);
    panes[1]->SetVisible(false);
    panes[2]->SetVisible(false);
    switch (monthsBack) {
    case 0:
        panes[0]->SetVisible(true);
        break;
    case 1:
        panes[1]->SetVisible(true);
        break;
    case 2:
        panes[2]->SetVisible(true);
        break;
    }
}

void RPSportsPhysicalGraph::SetMonthPanes(Pane* a, Pane* b, Pane* c) {
    panes[0] = a;
    panes[1] = b;
    panes[2] = c;
    UpdateMonthPanes();
}

void RPSportsPhysicalGraph::NextMonth() {
    int next = monthsBack;
    ++next;
    next %= 3;
    monthsBack = next;
    UpdateMonthPanes();
    if (text)
        text->SetMonths(month, monthsBack);
}

void RPSportsPhysicalGraph::UpdatePosition(RPSysLayout* layout) {

    VEC2 center;
    for (int i = 0; i < 4; ++i) {
        center = RPSportsLayoutUtility::GetPaneCenter(layout->findPane(sAnchorNames[i]));
        anchors[i].x = center.x;
        anchors[i].y = center.y;
        anchors[i].z = -120.0f;
    }
    for (int i = 0; i < 4; ++i) {
        corners[i] = RPSportsLayoutUtility::GetPaneCenter(layout->findPane(sCornerNames[i]));
    }
}

bool RPSportsPhysicalGraph::IsHistoryEmpty() const {
    RPSportsPhysicalMgr::MonthHistory history;
    int total = 0;
    RPSportsPhysicalMgr::GetMonthHistory(date, 0, &history);
    total += history.count;
    RPSportsPhysicalMgr::GetMonthHistory(date, 1, &history);
    total += history.count;
    RPSportsPhysicalMgr::GetMonthHistory(date, 2, &history);
    total += history.count;
    return total == 0;
}

extern "C" void fn_8020E58C(RPSportsPhysicalGraph*);

void RPSportsPhysicalGraph::LoadHistory() {
    for (int i = 0; i < 3; ++i) {
        RPSportsPhysicalMgr::MonthHistory data;
        RPSportsPhysicalMgr::GetMonthHistory(date, (u8)i, &data);
        u32 offset = 12 - i;
        RPSportsPhysicalMgr::DaysInMonth(calendar.year, (calendar.month + offset) % 12 + 1);
        counts[i] = data.count;
        for (int j = 0; j < data.count; ++j) {
            int day = RPSportsPhysicalMgr::DecodeDate(data.entries[j].date).mday - 1;
            history[i].valid = 1;
            history[i].days = RPSportsPhysicalMgr::DaysInMonth(
                calendar.year, (calendar.month + offset) % 12 + 1);
            history[i].day[day].present = 1;
            history[i].day[day].age = RPSportsPhysicalMgr::CalcAge(data.entries[j].sum);
        }
    }
    fn_8020E58C(this);
}

void RPSportsPhysicalGraph::PlotHistory(History* data, int index) {
    if (!data->valid)
        return;
    f32 start, end;
    GetInterval(index, &start, &end);
    f32 width = std::fabs(end - start);
    f32 height = std::fabs(corners[1].y - corners[2].y);
    VEC2 origin(start, corners[2].y);
    for (int i = 0; i < data->days; ++i) {
        if (data->day[i].present == 1) {
            data->day[i].x = start + width * ((f32)i / data->days);
            data->day[i].y = origin.y + -height * (data->day[i].age - 20) / 60.0f;
        }
    }
}

void RPSportsPhysicalGraph::UpdateAge() {
    age = 80;
    if (valid == 1)
        age = RPSportsPhysicalMgr::CalcAge((u16)(scores[0] + scores[1] + scores[2]));
    text->SetAge(age);
}

void RPSportsPhysicalGraph::GetInterval(int index, f32* start, f32* end) const {
    f32 ticks[5];
    f32 x = corners[2].x;
    f32 width = std::fabs(corners[3].x - x);
    ticks[0] = x;
    ticks[1] = x + width / 3.0f;
    ticks[2] = width * 0.5f + x;
    ticks[3] = x + 2.0f * width / 3.0f;
    ticks[4] = x + width;
    switch (index) {
    case 0: *start = ticks[0]; *end = ticks[1]; break;
    case 1: *start = ticks[1]; *end = ticks[3]; break;
    case 2: *start = ticks[3]; *end = ticks[4]; break;
    case 3: *start = ticks[0]; *end = ticks[2]; break;
    case 4: *start = ticks[2]; *end = ticks[4]; break;
    case 5: *start = ticks[0]; *end = ticks[4]; break;
    }
}

int RPSportsPhysicalGraph::GetStatus() const {
    return status;
}

extern "C" {
void fn_8020DED4(RPSportsPhysicalGraph*);
void fn_8020C530(RPSportsPhysicalGraph*);
void fn_8020C038(RPSportsPhysicalGraph*);
}

void RPSportsPhysicalGraph::FindRecentResults() {
    fn_8020DED4(this);
    lastDay = -1;
    previousDay = -1;
    previousMonth = -1;
    History* months = history;
    int found = 0;
    for (int i = 0; i < 3; ++i) {
        for (int j = months[i].days - 1; j >= 0; --j) {
            if (months[i].day[j].present == 1) {
                if (found == 0 && lastDay == -1) {
                    lastDay = j;
                } else if (found == 1 && previousDay == -1) {
                    previousDay = j;
                    break;
                }
                ++found;
            }
        }
        if (previousDay != -1) {
            previousMonth = i;
            break;
        }
    }
    fn_8020C530(this);
    fn_8020C038(this);
}

int RPSportsPhysicalGraph::PickAlternateAge() {
    int offset = RPUtlRandom::getU32(10);
    age = RPSportsPhysicalMgr::CalcAge((u16)(scores[0] + scores[1] + scores[2]));
    offset -= 5;
    int alternate = age + offset + 10;
    if (offset < 0)
        alternate = age + offset - 10;
    if (alternate < 20) {
        alternate = 20;
        if (age == 20)
            alternate = 30 + RPUtlRandom::getU32(5);
    } else if (alternate > 80) {
        alternate = 80;
        if (age == 80)
            alternate = 80 - RPUtlRandom::getU32(5) - 10;
    }
    return alternate;
}
