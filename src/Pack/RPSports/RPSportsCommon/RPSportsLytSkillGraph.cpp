#include <Pack/RPSports/RPSportsCommon/RPSportsLytSkillGraph.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayer.h>
#include <Pack/RPKernel/RPSysEffectBase.h>

extern "C" void fn_801F1C2C(void*);

void RPSportsLytSkillGraph::SortPlayers() {
    int i = count - 1;
    do {
        Row* p = rows[i];
        f32 skill = RPSportsPlayerMgr::GetInstance()->GetPlayer(p->player)->GetSkillLevel(0);
        int j = count - 1;
        do {
            if (i != j) {
                Row* other = rows[j];
                if (skill > RPSportsPlayerMgr::GetInstance()->GetPlayer(other->player)->GetSkillLevel(0) &&
                    p->order > other->order) {
                    int temp = p->order;
                    p->order = other->order;
                    other->order = temp;
                }
            }
        } while (--j >= 0);
    } while (--i >= 0);
}

void RPSportsLytSkillGraph::Exit() {}

extern "C" void fn_801EF944(RPSportsLytSkillGraph* graph, int index, f32 skill) {
    RPSportsLytSkillGraph::Row* row = graph->GetRow(index);
    row->delta = static_cast<int>(skill) -
        static_cast<int>(RPSportsPlayerMgr::GetInstance()->GetPlayer(row->player)->GetSkillLevel(0));
    RPSportsPlayerMgr::GetInstance()->GetPlayer(row->player)->SetSkillLevel(skill);
    row->value->SetVisible(true);
    row->empty->SetVisible(false);
    row->arrow->SetVisible(true);
}

extern "C" f32 fn_801EFA00(RPSportsLytSkillGraph* graph, int index) {
    return RPSportsPlayerMgr::GetInstance()->GetPlayer(graph->GetRow(index)->player)->GetSkillLevel(0);
}

void RPSportsLytSkillGraph::Begin() {
    frame = 0;
    flags |= 1;
    timer = 60;
    SortPlayers();
    int delay = 60;
    int i = 0;
    do {
        int j = 0;
        do {
            Row* row = rows[j];
            if (row->order == i) {
                RPSportsPlayerMgr::GetInstance()->GetPlayer(row->player);
                int level = RPSportsPlayerMgr::GetInstance()->GetPlayer(row->player)->GetSkillLevel(0);
                int old = (int)RPSportsPlayerMgr::GetInstance()->GetPlayer(row->player)->GetSkillLevel(0) - row->delta;
                bool changed;
                if ((level >= 1000 && old < 1000) || (level < 1000 && old >= 1000)) {
                    row->delay = delay;
                    if (level >= 1000)
                        row->promoted = 1;
                    changed = true;
                } else {
                    row->delay = 0;
                    changed = false;
                }
                if (changed)
                    delay += 60;
            }
        } while (++j < count);
    } while (++i < count);
}

inline void RPSportsLytSkillGraph::Row::Reset() {
    delta = 0;
    order = player;
    delay = 0;
    promoted = 0;
    position.z = 0.0f;
    position.y = 0.0f;
    position.x = 0.0f;
    layout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(arrows[1], arrow, true);
    arrows[1]->play();
    value->SetVisible(false);
    empty->SetVisible(true);
    arrow->SetVisible(false);
}

void RPSportsLytSkillGraph::Reset() {
    duration = 30;
    flags = 4;
    int i = 3;
    do {
        rows[i]->Reset();
    } while (--i >= 0);
    layout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(animations[0], main, true);
    animations[0]->play(0);
    animations[0]->stop();
    RPSysLayout::bindAnmObjToPane(animations[2], graph, true);
    animations[2]->setPlayMode(RPSysFrameCtrl::cPlayMode_OneTime);
    animations[2]->play(0);
    animations[2]->stop();
    count = RPSportsPlayerMgr::GetInstance()->GetPlayerNum();
    fn_801F1C2C(this);
    frame = 0;
    timer = 60;
}

void RPSportsLytSkillGraph::Row::LoadResource(RPSysLytResAccessor* accessor) {
    layout = RPSysLayout::create(NULL, accessor, "skill_01.brlyt");
    root = layout->findPane("N_player_00");
    arrow = layout->findPane("P_arrow_00");
    model = layout->findPane("N_3Dmodel_00");
    arrows[0] = layout->createAnmObj(NULL, accessor, "skill_01_uArrow_00.brlan");
    arrows[1] = layout->createAnmObj(NULL, accessor, "skill_01_rArrow_00.brlan");
    arrows[2] = layout->createAnmObj(NULL, accessor, "skill_01_dArrow_00.brlan");
    name = layout->findTextBox("T_name_00");
    score = layout->findTextBox("T_score_00");
    value = layout->findTextBox("T_score_01");
    empty = layout->findTextBox("T_score_02");
    RPSysLytPicture* bg0 = layout->findPicture("P_nameBg_00");
    RPSysLytPicture* bg1 = layout->findPicture("P_nameBg_01");
    bg0->applyPlayerColor(player);
    bg1->applyPlayerColor(player);
}

inline RPSportsLytSkillGraph::Row::Row(int index) : player(index) {
    const char* effects[] = {"Scm_skillgraph_blue", "Scm_skillgraph_red",
                             "Scm_skillgraph_green", "Scm_skillgraph_yellow"};
    effect = new RPSysEffect(effects[player], 0, 0);
}

RPSportsLytSkillGraph::RPSportsLytSkillGraph() : flags(0) {
    for (int i = 3; i >= 0; --i)
        rows[i] = new Row(i);
}
