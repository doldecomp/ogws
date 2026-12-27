#ifndef RP_SPORTS_LYT_TRAINING_MENU_H
#define RP_SPORTS_LYT_TRAINING_MENU_H
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility/RPUtlLytFrameCursor.h>
class RPSportsLytMenuFrame;
class RPUtlLytButton;
class RPSportsLayoutButtonMgr;
class RPSportsLytTrainingMenu {
public:
    virtual void Configure();
    virtual void Load(EGG::Archive*, EGG::Archive*);
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();
    virtual void Exit();
    void LoadResources(EGG::Archive* local, EGG::Archive* shared,
                       EGG::Archive* common) DECOMP_DONT_INLINE;
    void ResetSelection() DECOMP_DONT_INLINE;
    bool UpdateUnlocks() DECOMP_DONT_INLINE;
    bool UpdatePointer() DECOMP_DONT_INLINE;
    EGG::Vector2f Normalize(EGG::Vector2f point) DECOMP_DONT_INLINE;
    int HitTest(nw4r::math::VEC2 point) DECOMP_DONT_INLINE;
    int Navigate(int choice) DECOMP_DONT_INLINE;
    void Start() DECOMP_DONT_INLINE;
    void Hide() DECOMP_DONT_INLINE;
    void Resume() DECOMP_DONT_INLINE;
    int IsCancelled() const DECOMP_DONT_INLINE;
    int IsConfirmed() const DECOMP_DONT_INLINE;
    void SetPosition(nw4r::math::VEC2 pos) DECOMP_DONT_INLINE;
    void SetLabels();
    void StartPress(int choice);
    void UpdateEffect();
    void PlayConfirm(const char* name);
    void SetHint(int choice);
    bool SameSport(int a, int b) const;
    void UpdateSelection() DECOMP_DONT_INLINE;
    void ChangeFocus(int choice) DECOMP_DONT_INLINE;
    void CreateButtons(RPSysLayout* lyt) DECOMP_DONT_INLINE;
    void ResetButtons(RPSysLayout* lyt) DECOMP_DONT_INLINE;
    void UpdateCovers() DECOMP_DONT_INLINE;
    void PlayCursor(int choice, nw4r::math::VEC2 point) DECOMP_DONT_INLINE;
    int state, back;
    RPSysLytTextBox* labels[5];
    int input;
    RPSportsLayoutButtonMgr* manager;
    RPUtlLytButton* buttons[15];
    RPSportsLayoutButtonMgr* barManager;
    RPUtlLytButton* bars[5];
    RPSportsLayoutButtonMgr* coverManager;
    RPUtlLytButton* cover;
    int timer, selection, unk8C, focus, current;
    u8 pointing, usingKeys, playSound;
    int titleTimer;
    nw4r::lyt::Pane *cursorPane, *root;
    EGG::Vector2f pointer, normalized;
    int unkB8;
    RPSysLayout* layout;
    RPSportsLytMenuFrame* frame;
    RPSysLytAnmObj* intro;
    RPUtlLytFrameCursor cursor;
    RPSysLytResAccessor* accessor;
    RPSysMessage *commonMsg, *sportsMsg;
    u8 open[15];
    int newEvent;
    RPSysSaveDataMgr* save;
    RPSysEffect* effect;
};
#endif
