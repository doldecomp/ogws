#ifndef RP_SPORTS_PLAYER_NUM_SELECT_MGR_H
#define RP_SPORTS_PLAYER_NUM_SELECT_MGR_H
#include <Pack/RPKernel.h>

class RPSportsLytPlayAdvice;
class RPSportsLytPlayerNumSelect;
class RPSportsLytMenuFrame;
class RPSportsLytABPress;
class RPUtlLytFrameCursor;

class RPSportsPlayerNumSelectMgr : public IRPSysHostIOSocket {
public:
    struct Player {
        u8 unk0[0x68];
        wchar_t name[11];
    };

    struct Players {
        Players();
        const wchar_t* GetName(int i) const { return players[i]->name; }
        int GetChannel(int i) const { return channels[i]; }

        int count;
        Player* players[4];
        int channels[4];
        int advice;
        bool checkButtons;
    };

    static RPSportsPlayerNumSelectMgr* GetInstance() { return spInstance; }
    static RPSportsPlayerNumSelectMgr* Create(int mode);
    static void Destroy();
    explicit RPSportsPlayerNumSelectMgr(int mode) DECOMP_DONT_INLINE;
    virtual ~RPSportsPlayerNumSelectMgr();
    void LoadResource();
    void Reset(RPSportsLytMenuFrame* frame) DECOMP_DONT_INLINE;
    void Calculate();
    void DrawSelect();
    void DrawCursor();
    void DrawAdvice();
    void Start(const Players& players);
    nw4r::lyt::Pane* GetPlayerModelPane(int player) const;
    Players& GetList() { return mPlayers; }
    RPSysMessage* GetMessage() const { return mpMessage; }
    int GetMode() const { return mMode; }

private:
    enum State { Hidden, Enter, Select, Confirm, Cancel, Advice, Buttons, Leave, Done, StateCount };
    typedef void (RPSportsPlayerNumSelectMgr::*Callback)();
    struct StateMachine {
        StateMachine(RPSportsPlayerNumSelectMgr* owner, int count) DECOMP_DONT_INLINE;
        void Bind(const Callback& enter, const Callback& update, int index) DECOMP_DONT_INLINE;
        void Reset(int state) DECOMP_DONT_INLINE;
        void Change(int state) DECOMP_DONT_INLINE;
        void Calc() DECOMP_DONT_INLINE;
        void RunExit() DECOMP_DONT_INLINE;
        void RunUpdate() DECOMP_DONT_INLINE;
        void RunEnter() DECOMP_DONT_INLINE;

        int current, previous, next, frame;
        bool pending, exiting;
        RPSportsPlayerNumSelectMgr* owner;
        Callback *enter, *update, *exit;
        int count;
    };

    void BeginEnter();
    void CalcEnter();
    void BeginSelect();
    void CalcSelect();
    void BeginConfirm();
    void CalcConfirm();
    void BeginCancel();
    void CalcCancel();
    void BeginAdvice();
    void CalcAdvice();
    void BeginButtons();
    void CalcButtons();
    void BeginLeave();
    void CalcLeave();
    void BeginDone();

    static RPSportsPlayerNumSelectMgr* spInstance;
    int mMode;
    Players mPlayers;
    StateMachine* mpState; // at 0x34
    int mResult;
    int mChoice;
    int mLastChoice;
    int unk44;
    int mHover;
    int mPreviousHover;
    bool mUsingButtons;
    EGG::Vector2f mPointer;
    bool mOverBack;
    RPSportsLytPlayerNumSelect* mpSelect;
    RPSportsLytPlayAdvice* mpAdvice;
    RPSportsLytMenuFrame* mpFrame;
    RPUtlLytFrameCursor* mpCursor;
    RPSportsLytABPress* mpButtons;
    RPSysMessage* mpMessage;
};

#endif
