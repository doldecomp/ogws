#include <Pack/RPSports/RPSportsCommon/RPSportsLytChallenge.h>

void RPSportsLytChallenge::init(RPSysLytResAccessor* accessor,
                                 RPSysMessage* message) {
    mpLayout = RPSysLayout::create(NULL, accessor, "challenge_00.brlyt");
    mpIn = mpLayout->createAnmObj(NULL, accessor, "challenge_00_in_00.brlan");
    mpOut = mpLayout->createAnmObj(NULL, accessor, "challenge_00_out_00.brlan");
    mpText[0] = mpLayout->findTextBox("T_challenge_00");
    mpText[1] = mpLayout->findTextBox("T_challenge_01");
    mpText[0]->setMessage(message, 0x6608, 0, 0);
    mpText[1]->setMessage(message, 0x6608, 0, 0);
}

void RPSportsLytChallenge::reset() {
    mpLayout->reset();
    mpLayout->unbindAllAnmObj();
    mState = Hidden;
}

void RPSportsLytChallenge::calc(SceneContext*) {
    if ((mState == Hidden || mState == Hiding) && mIsVisible) {
        mpLayout->unbindAllAnmObj();
        mpLayout->bindAnmObj(mpIn);
        mpIn->play();
        mState = Showing;
    }
    if ((mState == Showing || mState == Shown) && !mIsVisible) {
        mpLayout->unbindAllAnmObj();
        mpLayout->bindAnmObj(mpOut);
        mpOut->play();
        mState = Hiding;
    }
    if (mState == Showing && mpIn->isFinished()) {
        mState = Shown;
    }
    if (mState == Hiding && mpOut->isFinished()) {
        mState = Hidden;
    }
    mpLayout->calc();
}

void RPSportsLytChallenge::draw() {
    mpLayout->draw();
}

bool RPSportsLytChallenge::isFinished() const {
    return mState == Hidden;
}
