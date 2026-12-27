#ifndef RP_SPORTS_LYT_CHALLENGE_H
#define RP_SPORTS_LYT_CHALLENGE_H
#include <Pack/RPSports/RPSportsCommon/RPSportsLytBase.h>

class RPSportsLytChallenge : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor* accessor, RPSysMessage* message) override;
    virtual void reset() override;
    virtual void calc(SceneContext*) override;
    virtual void draw() override;
    virtual bool isFinished() const override;

private:
    enum State { Hidden, Showing, Shown, Hiding };
    RPSysLayout* mpLayout;
    RPSysLytAnmObj* mpIn;
    RPSysLytAnmObj* mpOut;
    RPSysLytTextBox* mpText[2];
    State mState;
};

#endif
