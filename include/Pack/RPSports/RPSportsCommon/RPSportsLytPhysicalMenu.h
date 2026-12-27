#ifndef RP_SPORTS_LYT_PHYSICAL_MENU_H
#define RP_SPORTS_LYT_PHYSICAL_MENU_H
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility/RPUtlLytFrameCursor.h>

class RPSportsPhysicalText;
class RPSportsLytBackButton;
class RPSportsAlphaCtrl;
class RPSportsLayoutButtonMgr;
class RPSportsPhysicalGraph;
class RPSportsLytPhysicalMenu {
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
    bool IsClosed() const;
    void DrawSecondary();
    void DrawGraph();
    void DrawDetails();
    void PlayCursor(nw4r::math::VEC2 pos);

private:
    int state;
    u32 unk08;
    int counter;
    RPSportsLayoutButtonMgr* buttonMgr;
    void ResetButtons(RPSysLayout* layout);
    struct Button {
        u8 pad[0x30];
        int state;
        u8 pad34[0xB4 - 0x34];
        bool unkB4, unkB5;
    };
    Button* buttons[2];
    u8 unk1C[8];
    RPSportsLayoutButtonMgr* secondMgr;
    Button* secondaryButtons[2];
    nw4r::lyt::Pane* iconPane;
    nw4r::lyt::Pane* month[3];
    nw4r::lyt::Pane* choices[3];
    nw4r::lyt::Pane* age[3];
    nw4r::lyt::Pane* hint;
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
    u32 unk9C;
    RPSysLytAnmObj* anm[2];
    RPUtlLytFrameCursor frameCursor;
    RPSysLytResAccessor* accessor;
    u8 unk304[8];
    RPSysSystemWinMgr* window;
    RPSysKokeshiIcon* icon;
    RPSportsPhysicalText* text;
    RPSportsPhysicalGraph* graph;
    u8 unk31C[0x334 - 0x31C];
    void* unk334;
    RPSportsLytBackButton* prompt;
    RPSportsAlphaCtrl* fade;
};
#endif
