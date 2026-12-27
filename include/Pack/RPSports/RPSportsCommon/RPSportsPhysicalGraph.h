#ifndef RP_SPORTS_PHYSICAL_GRAPH_H
#define RP_SPORTS_PHYSICAL_GRAPH_H
#include <Pack/RPKernel/RPSysLayout.h>
#include <nw4r/lyt/lyt_pane.h>
#include <revolution/OS/OSTime.h>

class RPSportsPhysicalText;

class RPSportsPhysicalGraph {
public:
    void Bind(RPGrpScreen* s, void* resource, RPSportsPhysicalText* labels) {
        screen = s;
        unk1970 = resource;
        text = labels;
    }

    void BindLayout(RPSysLayout* layout);
    void SetMonthPanes(nw4r::lyt::Pane*, nw4r::lyt::Pane*, nw4r::lyt::Pane*);
    void NextMonth();
    void UpdatePosition(RPSysLayout* layout);
    bool IsHistoryEmpty() const;
    void UpdateAge();
    void GetInterval(int index, f32* start, f32* end) const;
    int GetStatus() const;
    int PickAlternateAge();
    void FindRecentResults();

private:
    struct History {
        u8 valid;
        int days;
        struct Day {
            int age;
            u8 present;
            f32 x, y;
        } day[40];
    };
    void UpdateMonthPanes();
    void LoadHistory();
    void PlotHistory(History*, int);

    u8 valid;
    int scores[3];
    u8 pad10[0x68 - 0x10];
    History history[3];
    u8 pad800[0x1914 - 0x800];
    int monthsBack;
    int unk1918;
    int month;
    struct Point { f32 x, y, z; } anchors[4];
    nw4r::math::VEC2 corners[4];
    void* unk1970;
    RPGrpScreen* screen;
    RPSportsPhysicalText* text;
    nw4r::lyt::Pane* panes[3];
    u16 date;
    int mode;
    int age;
    int unk1994;
    int lastDay, previousDay, previousMonth;
    u8 pad19A4[0x19b8 - 0x19a4];
    OSCalendarTime calendar;
    u8 pad19E0[8];
    u8 status;
    int counts[3];
};
#endif
