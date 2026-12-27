#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPBoxScene/RPBoxLytJudge.h>
static const u32 sMessages[][2] = {
    {0x61B2, 0}, {0x61B3, 0}, {0x61C6, 0}, {0x61C6, 1}, {0x61C6, 2}};
struct JudgeResources {
    const char* anm[16];
    const char* panes[9];
    const char* titles[5];
    const char* scores[4];
};
static JudgeResources sResources = {
    {"boxJudge_00_inJudge_00.brlan", "boxJudge_00_inPoint_00.brlan",
     "boxJudge_00_inPoint_00.brlan", "boxJudge_00_b_00.brlan",
     "boxJudge_00_b_00.brlan", "boxJudge_00_b_00.brlan",
     "boxJudge_00_r_00.brlan", "boxJudge_00_r_00.brlan",
     "boxJudge_00_r_00.brlan", "boxJudge_00_g_00.brlan",
     "boxJudge_00_g_00.brlan", "boxJudge_00_g_00.brlan",
     "boxJudge_00_g_00.brlan", "boxJudge_00_g_00.brlan",
     "boxJudge_00_g_00.brlan", "boxJudge_00_outJudge_00.brlan"},
    {"N_PJudge_00", "N_tPoint_00", "N_tPoint_01", "P_light_00", "P_light_02",
     "P_light_04", "P_light_01", "P_light_03", "P_light_05"},
    {"T_judgeBnr_00", "T_judgeBnr_01", "T_round_00", "T_round_01",
     "T_round_02"},
    {"T_pointL_00", "T_pointL_01", "T_pointR_00", "T_pointR_01"}};
RPBoxLytJudge::~RPBoxLytJudge() {}
void RPBoxLytJudge::Create() {
    anm = new RPSysLytAnmObj*[16];
    panes = new nw4r::lyt::Pane*[9];
    text = new RPSysLytTextBox*[4];
}
void RPBoxLytJudge::LoadResource(const char* name) {
    layout = RPSysLayout::create(
        NULL, RPBoxLayoutManager::GetInstance()->GetAccessor(), name);
    for (u16 i = 0; i < 16; i++)
        anm[i] = layout->createAnmObj(
            NULL, RPBoxLayoutManager::GetInstance()->GetAccessor(),
            sResources.anm[i]);
    for (u16 i = 0; i < 9; i++)
        panes[i] = layout->findPane(sResources.panes[i]);
    for (u16 i = 0; i < 5; i++)
        layout->findTextBox(sResources.titles[i])
            ->setMessage(RPBoxLayoutManager::GetInstance()->GetMessage(),
                         sMessages[i][0], sMessages[i][1], 0);
    for (u16 i = 0; i < 4; i++) {
        text[i] = layout->findTextBox(sResources.scores[i]);
        text[i]->setText(L"", 0);
    }
}
void RPBoxLytJudge::Reset() {
    mState = 0;
    panes[0]->SetVisible(false);
    visible = false;
    timer = 0;
    score1 = 0;
    score2 = 0;
    SetPair(3, 9);
    SetPair(4, 10);
    SetPair(5, 11);
    SetPair(6, 12);
    SetPair(7, 13);
    SetPair(8, 14);
}
void RPBoxLytJudge::Draw() {
    layout->draw();
}
void RPBoxLytJudge::Calculate() {
    if (!visible)
        return;
    if (timer == 0) {
        switch (mState) {
        case 1:
            mState = 2;
            break;
        case 3:
        case 4:
        case 5:
            switch (index == 2 ? mArg.unk1C : mArg.unk14.values[index]) {
            case 1:
                score1++;
                SetPair(index + 3, index + 3);
                break;
            case 2:
                score2++;
                SetPair(index + 6, index + 6);
                break;
            case 3:
                score1++;
                SetPair(index + 3, index + 3);
                score2++;
                SetPair(index + 6, index + 6);
                break;
            }
            if (!index)
                flag = score1 > 0;
            if (++index > (int)mArg.unk20)
                timer = 30;
            else
                timer = 60;
            mState++;
            break;
        case 6:
            DisplayScore(1, score1);
            DisplayScore(2, score2);
            mState = 7;
            timer = length;
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            mState = 0;
            timer = -1;
            break;
        case 9:
            mState = 0;
            timer = -1;
            visible = false;
            break;
        }
    } else
        timer--;
    layout->calc();
}
void RPBoxLytJudge::Finish() {}
void RPBoxLytJudge::Begin() {
    panes[0]->SetVisible(true);
    layout->unbindAllAnmObj();
    SetPair(3, 9);
    SetPair(4, 10);
    SetPair(5, 11);
    SetPair(6, 12);
    SetPair(7, 13);
    SetPair(8, 14);
    layout->unbindAnmObj(anm[0]);
    anm[0]->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
    anm[0]->setRate(1.0f);
    anm[0]->play();
    RPSysLayout::bindAnmObjToPane(anm[0], panes[0], true);
    length = anm[0]->getLength();
    visible = true;
    score1 = 0;
    score2 = 0;
    index = 0;
    mState = 1;
    timer = length;
    panes[1]->SetVisible(false);
    panes[2]->SetVisible(false);
}
void RPBoxLytJudge::Show(const RPBoxLayoutArg& value) {
    mState = 3;
    mArg = value;
    index = 0;
    score1 = 0;
    score2 = 0;
    timer = 60;
}
void RPBoxLytJudge::Hide() {
    layout->unbindAnmObj(anm[15]);
    anm[15]->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
    anm[15]->setRate(1.0f);
    anm[15]->play();
    RPSysLayout::bindAnmObjToPane(anm[15], panes[0], true);
    length = anm[15]->getFrameCtrl()->getLength();
    mState = 9;
    timer = length;
    if (flag)
        SetPair(3, 3);
}
void RPBoxLytJudge::SetPair(int pane, int animation) {
    length = 0;
    layout->unbindAnmObj(anm[(u16)animation]);
    anm[(u16)animation]->setPlayMode(RPSysFrameCtrl::cPlayMode_Rewind);
    anm[(u16)animation]->stop();
    RPSysLayout::forceBindAnmObjToPane(anm[(u16)animation], panes[(u16)pane],
                                       true);
}
void RPBoxLytJudge::SetWinner(int winner, int score) {
    DisplayScore(winner, score);
}
inline void RPBoxLytJudge::DisplayScore(int winner, int score) {
    RPSysStringUtility::GetStringHalfSizeNumber(score, buffer, 64, false);
    panes[winner]->SetVisible(true);
    int animation;
    switch (winner) {
    case 1:
        animation = 1;
        text[0]->setText(buffer, 0);
        text[1]->setText(buffer, 0);
        break;
    case 2:
        animation = 2;
        text[2]->setText(buffer, 0);
        text[3]->setText(buffer, 0);
        break;
    }
    length = anm[(u16)animation]->getFrameCtrl()->getLength();
    layout->unbindAnmObj(anm[(u16)animation]);
    anm[(u16)animation]->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
    anm[(u16)animation]->setRate(1.0f);
    anm[(u16)animation]->play();
    RPSysLayout::forceBindAnmObjToPane(anm[(u16)animation], panes[(u16)winner],
                                       true);
}
