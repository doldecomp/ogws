#ifndef RP_SPORTS_PLAYER_SELECT_MGR_H
#define RP_SPORTS_PLAYER_SELECT_MGR_H
#include <Pack/types_pack.h>
namespace EGG {
class Archive;
} // namespace EGG
class RPSportsLytMenuFrame;
class RPSportsKokeshiMgr;
class RPSportsLytPlayerSelect;
class RPUtlLytFrameCursor;
class RPSysMessage;
class RPSportsPlayerSelectMgr {
public:
    struct Selection {
        int group, index;
    };
    RPSportsPlayerSelectMgr(RPSportsLytMenuFrame*, RPUtlLytFrameCursor*,
                            RPUtlLytFrameCursor*, RPSportsKokeshiMgr*);
    void LoadResource(EGG::Archive*, RPSysMessage*);
    void Begin(int player);
    void Draw();
    void DrawCursors();
    Selection GetSelection();

private:
    struct Page {
        bool ready;
        int unk04, count, page, pages, visible;
    };
    int RemoteGroup() const;
    int Group() const;
    void UpdateEntry(bool ready);
    void SlidePage();
    void FinishSlide();
    void ShowSource();
    void FinishSource();
    void Ask(int question) DECOMP_DONT_INLINE;
    bool Taken() const;
    bool AtStart() const;
    bool AtEnd() const;
    void UpdateSource();
    void Answer(bool yes);
    void InitRemote(bool active, int channel) DECOMP_DONT_INLINE;
    void ChooseGroup() DECOMP_DONT_INLINE;
    bool IsEnabled(int button) const DECOMP_DONT_INLINE;
    int Index(int group) const DECOMP_DONT_INLINE;
    int FirstButton() DECOMP_DONT_INLINE;
    int ArrowTarget() DECOMP_DONT_INLINE;
    int button, source, previous, state, question, hover, player, channel;
    Page* groups;
    RPSportsKokeshiMgr* avatars;
    RPSysMessage* message;
    RPSportsLytMenuFrame* frame;
    RPUtlLytFrameCursor* cursor;
    RPUtlLytFrameCursor* second;
    RPSportsLytPlayerSelect* layout;
};
#endif
