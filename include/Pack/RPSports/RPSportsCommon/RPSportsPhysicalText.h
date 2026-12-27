#ifndef RP_SPORTS_PHYSICAL_TEXT_H
#define RP_SPORTS_PHYSICAL_TEXT_H
#include <Pack/RPKernel.h>

class RPSportsPhysicalText {
public:
    RPSportsPhysicalText();
    void LoadResource();
    void Init();
    void SetName(const wchar_t* name);
    void SetWeekday(int day);
    void SetDate(const wchar_t* date);
    void SetAge(int age);
    void SetResultAges(int age, int previous);
    void SetResult();
    void SetMonths(int month, int history);
    void SetButton();
    void SetLayouts(RPSysLayout* graph, RPSysLayout* result) {
        mpGraphLayout = graph;
        mpResultLayout = result;
    }

private:
    RPSysLytTextBox* mpLabels[15]; // at 0x00
    RPSysLytTextBox* mpMonths[5]; // at 0x3C
    RPSysLytTextBox* mpDetails[5]; // at 0x50
    RPSysLytTextBox* mpResults[10]; // at 0x64
    RPSysMessage* mpMessage; // at 0x8C
    RPSysLayout* mpGraphLayout; // at 0x90
    RPSysLayout* mpResultLayout; // at 0x94
};

#endif
