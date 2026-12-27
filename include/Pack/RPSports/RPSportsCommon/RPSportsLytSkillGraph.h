#ifndef RP_SPORTS_LYT_SKILL_GRAPH_H
#define RP_SPORTS_LYT_SKILL_GRAPH_H
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

class RPSportsLayoutCursorBase {
public:
    RPSportsLayoutCursorBase();
    virtual void Exit();
private:
    u8 unk4[0x18 - 4];
};

class RPSportsLytSkillGraph : public RPSportsLayoutCursorBase {
public:
    struct Row {
        explicit Row(int index);
        void Reset();
        void LoadResource(RPSysLytResAccessor* accessor);
        RPSysLayout* layout;
        RPSysLytAnmObj* arrows[3];
        nw4r::lyt::Pane *root, *arrow, *model;
        RPSysLytTextBox *name, *score, *value, *empty;
        int player, delta;
        u8 unk34[0x234 - 0x34];
        int order, delay, promoted;
        RPSysEffect* effect;
        nw4r::math::VEC3 position;
    };

    RPSportsLytSkillGraph();
    virtual void Exit();
    void Reset();
    void SortPlayers() DECOMP_DONT_INLINE;
    void Begin();
    Row* GetRow(int index) const { return rows[index]; }

private:
    int frame;
    u8 unk1C[8];
    RPSysLayout* layout;
    RPSysLytAnmObj* animations[3];
    u8 unk34[0x44 - 0x34];
    nw4r::lyt::Pane* main;
    u8 unk48[8];
    nw4r::lyt::Pane* graph;
    u8 unk54[0x84 - 0x54];
    u32 flags;
    Row* rows[4];
    int count, duration, timer;
};
#endif
