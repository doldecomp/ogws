#ifndef RP_SPORTS_LYT_PLAYER_CHANGE_H
#define RP_SPORTS_LYT_PLAYER_CHANGE_H
#include <Pack/RPSports/RPSportsCommon/RPSportsLytBase.h>

class RPSportsLytPlayerChange : public RPSportsLytBase {
    friend class RPGolLayoutManager;

public:
    virtual void init(RPSysLytResAccessor* accessor, RPSysMessage* message) override;
    virtual void reset() override;
    virtual void calc(SceneContext* context) override;
    virtual void draw() override;
    virtual bool isFinished() const override;

private:
    enum State { Idle, Entering, Waiting, Leaving };
    RPSysLayout* mpLayout; // at 0x0C
    RPSysLytAnmObj* mpIn;
    RPSysLytAnmObj* mpOut;
    int state; // at 0x18
    nw4r::lyt::Pane* mpLEDs[4];
    nw4r::lyt::Pane* mpStrap;
    RPSysLytAnmObj* mpLEDAnims[4][2]; // at 0x30
    int mLEDState[4];
    RPSysLytTextBox* mpName;
    RPSysMessage* mpMessage;
    RPSysLytPicture* mpBase;
    bool mAutoAdvance; // at 0x6C
    int mWaitFrames;
    bool mPlayedSound;
};

#endif
