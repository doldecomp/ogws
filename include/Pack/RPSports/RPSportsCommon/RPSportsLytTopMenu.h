#ifndef RP_SPORTS_LYT_TOP_MENU_H
#define RP_SPORTS_LYT_TOP_MENU_H
#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsAlphaCtrl.h>
#include <Pack/RPUtility/RPUtlLytFrameCursor.h>

class RPSportsLytMenuFrame;
class RPUtlLytButton;
class RPSportsLayoutButtonMgr;
class RPSportsLytTopMenu {
public:
    static void Create();
    static void Destroy();
    virtual ~RPSportsLytTopMenu();
    virtual void Configure();
    virtual void Load(EGG::Archive* local, EGG::Archive* common);
    virtual void Reset(RPSportsLytMenuFrame* frame);
    virtual void Calculate();
    virtual void Draw();
    virtual void Exit();
    bool IsDone() const;
    bool ApplySelection();
    void SetMode(int mode);
    int GetInitialChoice() const;

private:
    void UpdateState() DECOMP_DONT_INLINE;
    void UpdateSelection() DECOMP_DONT_INLINE;
    void UpdatePreview(int choice) DECOMP_DONT_INLINE;
    void CreateButtons(RPSysLayout* lyt) DECOMP_DONT_INLINE;
    void ResetButtons(RPSysLayout* lyt) DECOMP_DONT_INLINE;
    int HitTest(nw4r::math::VEC2 point) DECOMP_DONT_INLINE;
    int Navigate(int choice) DECOMP_DONT_INLINE;
    bool UpdatePointer() DECOMP_DONT_INLINE;
    EGG::Vector2f Normalize(EGG::Vector2f point) DECOMP_DONT_INLINE;
    void PlayCursor(int choice, nw4r::math::VEC2 point) DECOMP_DONT_INLINE;
    void ChangeFocus(int choice);
    void PlayConfirm(const char* name);
    void SetLabels();
    void StartPress(int choice);
    void ConfigureButton(RPSysLayout* lyt, int index, int type);
    static RPSportsLytTopMenu* spInstance;
    int state;
    u8 unk8[0x38];
    nw4r::lyt::Pane* preview[4];
    RPSysLytTextBox* labels[7];
    RPSysLytAnmObj* animations[4];
    int input;
    int rows[3], sizes[3];
    RPSportsLayoutButtonMgr* manager;
    RPUtlLytButton* buttons[7];
    u8 unkB8[8];
    int timer, last, initial, focus, current;
    u8 pointing, usingKeys, playSound;
    int titleTimer;
    nw4r::lyt::Pane* cursorPane;
    EGG::Vector2f pointer, normalized;
    RPSysLayout* layout;
    RPSysLytAnmObj* intro;
    RPUtlLytFrameCursor cursor;
    struct CircleCursor {
        CircleCursor();
        u8 data[0x250];
    } circleCursor;
    int mode;
    RPSysMessage *commonMsg, *sportsMsg;
    RPSysLytResAccessor* accessor;
    RPSportsLytMenuFrame* frame;
    RPSportsAlphaCtrl alpha;
};
#endif
