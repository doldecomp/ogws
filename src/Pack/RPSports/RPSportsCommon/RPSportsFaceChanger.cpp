#include <Pack/RPSports/RPSportsCommon/RPSportsFaceChanger.h>

#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPUtility/RPUtlRandom.h>

RPSportsFaceChanger::RPSportsFaceChanger() {
    mpModel = NULL;
    mExpression = RFLExp_Normal;
    mTimer = 0.0f;
    mBlinkRate = 1.0f;
    mPhase = Wait;
}

void RPSportsFaceChanger::SetModel(RPGrpModel* model) {
    mpModel = model;
}

void RPSportsFaceChanger::SetExpression(RFLExpression expression) {
    mExpression = expression;
}

void RPSportsFaceChanger::Calc() {
    const int delays[] = {10, 10, 120, 180, 250, 260, 270, 280, 290, 300};
    RFLExpression expression = mExpression;
    if (expression == RFLExp_Normal) {
        switch (mPhase) {
        case Wait:
            mTimer -= mBlinkRate;
            if (mTimer < 0.0f) {
                mPhase = Blink;
                mTimer = 6.0f;
                expression = RFLExp_Blink;
            } else {
                expression = RFLExp_Normal;
            }
            break;
        case Blink:
            mTimer -= 1.0f;
            if (mTimer < 0.0f) {
                mTimer = delays[RPUtlRandom::getU32() % 10];
                mPhase = Wait;
                expression = RFLExp_Normal;
            } else {
                expression = RFLExp_Blink;
            }
            break;
        }
    } else {
        mPhase = Wait;
        mTimer = 0.0f;
    }
    RPSysKokeshiManager::ChangeExpression(mpModel, expression);
}

void RPSportsFaceChanger::SetBlinkRate(f32 rate) {
    mBlinkRate = rate;
}
