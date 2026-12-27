#ifndef RP_SPORTS_LYT_RIMOCON_ENTRY_H
#define RP_SPORTS_LYT_RIMOCON_ENTRY_H
#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlLayoutSimpleBase.h>
class RPSportsLytRimoconEntry : public RPUtlLayoutSimpleBase {
public:
    RPSportsLytRimoconEntry(bool four);
    virtual void LoadResource(EGG::Archive* archive);
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();
    void SetMessages(RPSysMessage* msg);
    void SetRemote(int i, int value);
    void Hide();
    bool IsAnimating() const;
    void SetButtonState(int i, int state) DECOMP_DONT_INLINE;
    bool IsInside(int i, const EGG::Vector2f& point);
    nw4r::lyt::Pane* GetButtonPane(int i);
    bool AreButtonsIdle() const;
    void ResetConfirm();
    void ShowPanel(bool show);
    bool IsPanelAnimating() const;

private:
    void BindPanel() DECOMP_DONT_INLINE;
    void UpdateRemote(int i, int state) DECOMP_DONT_INLINE;
    void UpdateLamps(int i, int state) DECOMP_DONT_INLINE;
    bool fourPlayers;
    int buttonStates[6];
    int current[4];
    int requested[4];
    RPSysLayout* layout;
    RPSysLytAnmObj* anm[49];
};
#endif
