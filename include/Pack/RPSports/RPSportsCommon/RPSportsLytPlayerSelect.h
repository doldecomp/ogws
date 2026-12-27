#ifndef RP_SPORTS_LYT_PLAYER_SELECT_H
#define RP_SPORTS_LYT_PLAYER_SELECT_H
#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlLayoutSimpleBase.h>

class RPSportsLytPlayerSelect : public RPUtlLayoutSimpleBase {
public:
    RPSportsLytPlayerSelect();
    virtual void LoadResource(EGG::Archive* archive);
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();
    void DrawArrows();
    void SetPlayer(RPSysMessage* msg, int player, bool single);
    void SetMessages(RPSysMessage* msg);
    void Hide();
    bool IsAnimating() const;
    bool IsInside(int i, const EGG::Vector2f& point);
    void SetButtonState(int i, int state, bool force);
    nw4r::lyt::Pane* GetButtonPane(int i);
    bool IsPushIdle() const;
    bool IsHoverIdle() const;
    void ResetSlide(bool forward);
    void Slide(bool forward);
    bool IsSliding() const;
    void SetArrowVisible(int i, bool show, bool immediate) DECOMP_DONT_INLINE;
    void ShowMessage(bool reverse);
    void MoveMessage();
    bool IsMessageAnimating() const;
    nw4r::lyt::Pane* GetModelPane(int i);
    nw4r::lyt::Pane* GetFacePane(int i);
    EGG::Vector2f GetFacePos(int i);

private:
    void ApplyPlayerColor(int player);
    void SetItemState(int i, int state) DECOMP_DONT_INLINE;
    void SetActionState(int i, int state, bool force) DECOMP_DONT_INLINE;
    void SetDrawMode(int mode) DECOMP_DONT_INLINE;

    // Three action buttons, two arrows and ten face slots.
    int states[15]; // at 0x8
    RPSysLayout* layout; // at 0x44
    RPSysLytAnmObj* anm[46]; // at 0x48
};
#endif
