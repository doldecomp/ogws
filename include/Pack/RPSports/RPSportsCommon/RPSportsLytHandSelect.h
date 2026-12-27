#ifndef RP_SPORTS_LYT_HAND_SELECT_H
#define RP_SPORTS_LYT_HAND_SELECT_H
#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlLytFrameCursor.h>
class RPSportsLytMenuFrame;
class RPUtlLytButton;
class RPSportsLayoutButtonMgr;
class RPSportsLytHandSelect {
public:
    static void Create();
    static void Destroy();
    static RPSportsLytHandSelect* GetInstance() { return spInstance; }
    virtual ~RPSportsLytHandSelect();
    virtual void Configure();
    void Load(EGG::Archive* local, EGG::Archive* common);
    virtual void Reset(RPSportsLytMenuFrame* menuFrame);
    virtual void Calculate();
    virtual void Draw();
    void DrawCursors();
    virtual void Exit();
    void Start();
    bool IsDone() const;
    bool IsCancelled() const;
    void SetLeftHand(int sport, int left);
    int IsLeftHand(int sport) const;
    void SetPlayer(int remote, int playerNo);
    void SetSport(int value) { sport = value; }

private:
    void StartPress(int choice);
    int NextButton(int choice);
    int GetAction(int choice, int on, int off) const;
    void PlayConfirm(const char* name);
    void DisablePair(int row);
    RPSysCoreController* Controller() const;
    void UpdateState() DECOMP_DONT_INLINE;
    void UpdateSelection() DECOMP_DONT_INLINE;
    void ChangeFocus(int choice) DECOMP_DONT_INLINE;
    void ResetFocus() DECOMP_DONT_INLINE;
    void ResetIntro() DECOMP_DONT_INLINE;
    void CreateButtons(RPSysLayout* lyt) DECOMP_DONT_INLINE;
    void ResetButtons(RPSysLayout* lyt) DECOMP_DONT_INLINE;
    void FilterSports() DECOMP_DONT_INLINE;
    void SetLabels() DECOMP_DONT_INLINE;
    int HitTest(nw4r::math::VEC2 point) DECOMP_DONT_INLINE;
    int FilterButton(int choice) const DECOMP_DONT_INLINE;
    int Navigate(int choice) DECOMP_DONT_INLINE;
    int NavigateRow(int row, int previous) const DECOMP_DONT_INLINE;
    int FilterRow(int row) const DECOMP_DONT_INLINE;
    bool UpdatePointer() DECOMP_DONT_INLINE;
    void PlayCursor(int choice, nw4r::math::VEC2 point) DECOMP_DONT_INLINE;
    EGG::Vector2f Normalize(EGG::Vector2f point) DECOMP_DONT_INLINE;
    static RPSportsLytHandSelect* spInstance;
    int state;
    RPSysLytTextBox* labels[25];
    int input;
    RPSportsLayoutButtonMgr* manager;
    RPUtlLytButton* buttons[13];
    RPSportsLayoutButtonMgr* barManager;
    RPUtlLytButton* bars[6];
    nw4r::lyt::Pane* panels[7];
    RPSysLytAnmObj* animations[5];
    int timer, last, focus, current;
    u8 pointing, usingKeys;
    int back;
    u8 playSound;
    nw4r::lyt::Pane *cursorPane, *scene;
    EGG::Vector2f pointer;
    u8 unk120[8];
    RPSysLayout* layout;
    RPSportsLytMenuFrame* frame;
    RPSysLytAnmObj* intro;
    RPUtlLytFrameCursor cursor;
    struct CircleCursor {
        CircleCursor();
        u8 data[0x250];
    } circleCursor;
    RPUtlLayoutSimpleBase* Circle() {
        return reinterpret_cast<RPUtlLayoutSimpleBase*>(&circleCursor);
    }
    RPSysMessage* msg;
    RPSysLytResAccessor* accessor;
    u8 hands[12];
    int sport, controller, player;
    EGG::Vector2f normalized;
    int column, unk608;
    bool moved;
};
#endif
