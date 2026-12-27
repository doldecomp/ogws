#ifndef RP_SPORTS_COMMON_PLAYER_SELECT_SCENE_H
#define RP_SPORTS_COMMON_PLAYER_SELECT_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem/RPSysScene.h>

class RPSysMessage;
class RPSysLayout;
class RPSportsLytMenuFrame;
class RPSportsKokeshiMgr;
class PlayerRemoteEntry;
class RPSportsPlayerSelectMgr;
//! @addtogroup rp_sports
//! @{

/**
 * @brief Sports Pack player select scene
 */
class RPSportsPlayerSelectScene : public RPSysScene {
public:
    virtual ~RPSportsPlayerSelectScene() override; // at 0x8

    virtual void Configure() override;    // at 0x44
    virtual void LoadResource() override; // at 0x48
    virtual void Reset() override;        // at 0x4C
    virtual void Calculate() override;    // at 0x50
    virtual void Exit() override;         // at 0x54
    virtual void UserDraw() override;     // at 0x5C

private:
    void UpdateRemotes();
    void BeginPlayer();
    void BeginHands();
    void UpdateHands();
    void LeaveScene();
    void UpdateConnection();
    bool RestorePlayers() DECOMP_DONT_INLINE;
    void SetTitle(int message) DECOMP_DONT_INLINE;
    void PlayRemote(int player, bool check, bool active) DECOMP_DONT_INLINE;
    void SaveSelection(int next, bool save) DECOMP_DONT_INLINE;

    int state, previous;
    bool disconnected;
    bool restore[5];
    bool restored;
    int player, mode;
    u32 frameCount;
    u8 unk60[4];
    RPSysMessage* message;
    u8 unk68[8];
    RPSysLayout* background;
    RPSportsLytMenuFrame* frame;
    u8 unk78[8];
    PlayerRemoteEntry* remotes;
    RPSportsPlayerSelectMgr* selection;
    RPSportsKokeshiMgr* avatars;
};

//! @}

#endif
