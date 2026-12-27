#ifndef RP_SPORTS_LYT_PHYSICAL_RESULT_H
#define RP_SPORTS_LYT_PHYSICAL_RESULT_H
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility/RPUtlLytFrameCursor.h>

class RPSportsPhysicalText;
class RPSportsLytAButton;
class RPSportsAlphaCtrl;
class RPSportsLayoutButtonMgr;
class RPSportsPhysicalGraph;
class RPSportsLytPhysicalResult {
public:
    virtual void Configure();
    virtual void LoadResource(EGG::Archive*, EGG::Archive*, EGG::Archive*);
    virtual void Reset(RPGrpScreen*);
    virtual void Calculate();
    virtual void Draw();
    virtual void Exit();
    bool UpdateCursor();
    int HitTest(nw4r::math::VEC2 pos);
    int Navigate(int fallback);
    void Begin();
    bool IsReady() const;
    static int GetMessage(int index);
    void DrawSecondary();
    void DrawGraph();
    void DrawDetails();
    void PlayCursor(nw4r::math::VEC2 pos);

private:
    int state;
    u32 unk08;
    int counter;
    RPSportsLayoutButtonMgr* buttonMgr;
    u8 unk14[0x24 - 0x14];
    void* widgets[6];
    u32 unk3C;
    nw4r::lyt::Pane* iconPane;
    u8 unk44[0x58 - 0x44];
    nw4r::lyt::Pane* overlay;
    int frames;
    int last;
    u32 unk64;
    int selection;
    int unk6C;
    bool active;
    u8 usingKeys;
    bool unk72;
    int alpha;
    nw4r::lyt::Pane* target;
    EGG::Vector2f cursor, normalized;
    RPGrpScreen* screen;
    RPSysLayout *mainLayout, *secondary;
    u32 unk98;
    RPSysLytAnmObj* anm[2];
    RPUtlLytFrameCursor frameCursor;
    RPSysLytResAccessor* accessor;
    u8 unk300[8];
    RPSysSystemWinMgr* window;
    RPSysKokeshiIcon* icon;
    RPSportsPhysicalText* text;
    RPSportsPhysicalGraph* graph;
    u8 unk318[0x330 - 0x318];
    void* unk330;
    RPSportsLytAButton* prompt;
    RPSportsAlphaCtrl* fade;
};
#endif
