#ifndef RP_SPORTS_KOKESHI_MGR_H
#define RP_SPORTS_KOKESHI_MGR_H
#include <Pack/RPKernel/IRPSysCoreconDBLoader.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsKokeshiHead.h>
#include <nw4r/lyt.h>

class RPSysConKokeStoreManager;

class RPSportsKokeshiMgr : public IRPSysHostIOSocket, public IRPSysCoreconDBLoader {
public:
    struct Selection {
        RPSportsKokeshiHead* head;
        int group;
        u16 index;
        s8 source;
        u16 dbIndex;
    };

    virtual ~RPSportsKokeshiMgr();
    virtual void createKokeshi(s32 chan, u8 index);
    virtual void releaseKokeshi(s32 chan, u8 index);

    void Load(EGG::Archive*);
    void Sort();
    void Reset();
    void Update();
    void SetView(int mode, int size);
    void Bind(nw4r::lyt::Pane* pane, nw4r::lyt::Pane* scale, int group, int index);
    void Hide(int group, int index);
    void HideGroup(int group);
    void Select(int group, u16 index, int player);
    void SelectSource(s8 source, u16 index, int player);
    Selection* GetSelection(int player);
    u8 GetCount(int group) const { return mCount[group]; }
    bool IsSelected(int group, u16 index, int count) const;
    void Highlight(int count);
    void RequestLoad(s32 chan);
    bool IsFinished(s32 chan) const;
    void RequestCreate(s32 chan);
    BOOL IsError(s32 chan) const;
    bool IsDirty() const;
    void ClearDirty();
    void CheckSportsData() DECOMP_DONT_INLINE;
    void CheckPartyData() DECOMP_DONT_INLINE;
    void SetVisible(bool visible);
    u8 GetAlpha() const;
    const wchar_t* GetName(int group, int index) const;
    EGG::Vector3f GetScale(const nw4r::lyt::Pane* pane) const;
    EGG::Matrix34f GetMatrix(const nw4r::lyt::Pane* pane) const;

private:
    struct Binding {
        nw4r::lyt::Pane** panes;
        nw4r::lyt::Pane** scales;
    };

    Selection mPlayers[4];
    bool mVisible;
    int mAlpha;
    bool mDirty;
    u8 mView;
    u8 mScene;
    u8 mCount[6];
    GXColor mColor;
    f32 mOffset;
    f32 mScale;
    RPGrpCamera* mpCamera;
    Binding mBinding[6];
    RPSportsKokeshiHead** mHeads[6];
    RPSysConKokeStoreManager* mpStore;
};
#endif
