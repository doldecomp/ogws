#include <Pack/RPSports/RPSportsCommon/RPSportsPhysicalText.h>
#include <Pack/RPSystem.h>

#include <cwchar>

namespace {
struct MessageId {
    u32 group;
    u32 index;
};

const MessageId sLabelIds[] = {
    {0x69DD, 0}, {0x69DC, 0}, {0x69DE, 0}, {0x6BD0, 0}, {0x6979, 0},
    {0x6996, 0}, {0x6982, 0}, {0x6983, 0}, {0x6997, 0},
};
const MessageId sMonthIds[] = {
    {0x6B08, 0}, {0x6B08, 1}, {0x6B08, 2}, {0x6B08, 3},
    {0x6B08, 4}, {0x6B08, 5}, {0x6B08, 6}, {0x6B08, 7},
    {0x6B08, 8}, {0x6B08, 9}, {0x6B08, 10}, {0x6B08, 11},
};
const MessageId sWeekdayIds[] = {
    {0x698D, 0}, {0x698D, 1}, {0x698D, 2}, {0x698D, 3},
    {0x698D, 4}, {0x698D, 5}, {0x698D, 6},
};
const MessageId sDetailIds[] = {
    {0x6A72, 0}, {0x6A73, 0}, {0x6A74, 0},
    {0x6A75, 0}, {0x6A76, 0}, {0x6A77, 0},
};
const MessageId sResultIds[] = {
    {0x6A40, 0}, {0x6A40, 0}, {0x6A40, 0}, {0x6BD1, 0}, {0x6BD1, 0},
    {0x6BD1, 0}, {0x6B6C, 0}, {0x6B6C, 0}, {0x6B6C, 0}, {0x6B6C, 0},
};

const char* sLabels[] = {
    "T_tGraph_00", "T_tGraph_01", "T_tGraph_02", "T_measure_00",
    "T_fTtestBnr_00", "T_button_01", "T_spAge_00", "T_spAge_02",
    "T_txtLGraphY_00", "T_txtLGraphY_01", "T_txtLGraphY_02", "T_txtLGraphY_03",
    "T_txtLGraphY_04", "T_txtLGraphY_05", "T_txtLGraphY_06",
};
const char* sDetails[] = {
    "T__txtLGraphX_00", "T__txtLGraphX_01", "T__txtLGraphX_02",
    "T__txtLGraphX_03", "T__txtLGraphX_04", "T_name_00", "T_spAge_01",
    "T_date_00", "T_week_00", "T_result_00",
};
const wchar_t* sAges[] = {
    L"20-", L"30-", L"40-", L"50-", L"60-", L"70-", L"80-",
};
const char* sResults[] = {
    "T_resultBnr_00", "T_resultBnr_01", "T_resultBnr_02", "T_resultSpAge_00",
    "T_SpAgeEf_00", "T_SpAgeEf_01", "T_resultAge_00", "T_AgeEf_01",
    "T_AgeEf_00", "T_resultAge_01",
};
}

RPSportsPhysicalText::RPSportsPhysicalText() {}

void RPSportsPhysicalText::LoadResource() {
    const void* data = RPSysResourceManager::GetMessageResource("sports_message.bmg");
    mpMessage = new RPSysMessage(data, NULL);
}

void RPSportsPhysicalText::Init() {
    for (int i = 0; i < 8; ++i) {
        mpLabels[i] = mpGraphLayout->findTextBox(sLabels[i]);
        mpLabels[i]->setMessage(mpMessage, sLabelIds[i].group, sLabelIds[i].index, 0);
    }
    for (int i = 8; i < 15; ++i) {
        mpLabels[i] = mpGraphLayout->findTextBox(sLabels[i]);
        mpLabels[i]->setText(sAges[i - 8], 0);
    }
    wchar_t empty[10] = {};
    for (int i = 0; i < 5; ++i) {
        mpMonths[i] = mpGraphLayout->findTextBox(sDetails[i]);
        mpMonths[i]->setText(empty, 0);
    }
    for (int i = 0; i < 5; ++i) {
        mpDetails[i] = mpGraphLayout->findTextBox(sDetails[i + 5]);
        mpDetails[i]->setText(empty, 0);
    }
    for (int i = 0; i < 10; ++i) {
        mpResults[i] = mpResultLayout->findTextBox(sResults[i]);
        mpResults[i]->setMessage(mpMessage, sResultIds[i].group, sResultIds[i].index, 0);
    }
}

void RPSportsPhysicalText::SetName(const wchar_t* name) {
    mpDetails[0]->setText(name, 0);
}

void RPSportsPhysicalText::SetWeekday(int day) {
    mpDetails[3]->setMessage(mpMessage, sWeekdayIds[day].group, sWeekdayIds[day].index, 0);
}

void RPSportsPhysicalText::SetDate(const wchar_t* date) {
    mpDetails[2]->setText(date, 0);
}

void RPSportsPhysicalText::SetAge(int age) {
    wchar_t text[100];
    std::swprintf(text, 100, L"%d", age);
    mpDetails[1]->setText(text, 0);
}

void RPSportsPhysicalText::SetResultAges(int age, int previous) {
    wchar_t currentText[100];
    wchar_t previousText[100];
    std::swprintf(currentText, 100, L"%d", age);
    std::swprintf(previousText, 100, L"%d", previous);
    for (int i = 6; i < 9; ++i) {
        mpResults[i]->setMessage(mpMessage, sResultIds[i].group, sResultIds[i].index, 1, currentText);
    }
    mpResults[9]->setMessage(mpMessage, sResultIds[7].group, sResultIds[7].index, 1, previousText);
}

void RPSportsPhysicalText::SetResult() {
    mpDetails[4]->setMessage(mpMessage, sDetailIds[5].group, sDetailIds[5].index, 0);
}

void RPSportsPhysicalText::SetMonths(int month, int history) {
    int last = (month + 11) % 12;
    int before = (month + 10) % 12;
    wchar_t empty[10] = {};
    for (int i = 0; i < 5; ++i) {
        mpMonths[i]->setText(empty, 0);
    }
    if (history == 0) {
        mpMonths[2]->setMessage(mpMessage, sMonthIds[month].group, sMonthIds[month].index, 0);
    } else if (history == 1) {
        mpMonths[3]->setMessage(mpMessage, sMonthIds[month].group, sMonthIds[month].index, 0);
        mpMonths[1]->setMessage(mpMessage, sMonthIds[last].group, sMonthIds[last].index, 0);
    } else {
        mpMonths[4]->setMessage(mpMessage, sMonthIds[month].group, sMonthIds[month].index, 0);
        mpMonths[2]->setMessage(mpMessage, sMonthIds[last].group, sMonthIds[last].index, 0);
        mpMonths[0]->setMessage(mpMessage, sMonthIds[before].group, sMonthIds[before].index, 0);
    }
}

void RPSportsPhysicalText::SetButton() {
    mpLabels[5]->setMessage(mpMessage, sLabelIds[8].group, sLabelIds[8].index, 0);
}
