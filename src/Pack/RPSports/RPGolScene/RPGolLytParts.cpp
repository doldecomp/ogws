#include <Pack/RPSports/RPGolScene/RPGolLytParts.h>
#include <Pack/RPSports/RPGolScene/RPGolLayoutArg.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <cstdio>

using nw4r::math::MTX34;
using nw4r::math::VEC3;

void RPGolLytHoleDemo::init(RPSysLytResAccessor* res, RPSysMessage* message) {
    mpMessage = message;
    mpLayout = RPSysLayout::create(NULL, res, "glfHoleDemo_00.brlyt");
    mAnimations[0] = mpLayout->createAnmObj(NULL, res, "glfHoleDemo_00_in_00.brlan");
    mAnimations[1] = mpLayout->createAnmObj(NULL, res, "glfHoleDemo_00_out_00.brlan");
    mBoxes[0] = mpLayout->findTextBox("T_hole_00");
    mBoxes[1] = mpLayout->findTextBox("T_hole_01");
    mState = 0;
}

void RPGolLytHoleDemo::reset() {
    mpLayout->reset();
    mpLayout->unbindAllAnmObj();
    mState = 0;
}

void RPGolLytHoleDemo::calc(SceneContext* context) {
    RPGolLayoutArg* arg = reinterpret_cast<RPGolLayoutArg*>(context);
    if ((mState == 0 || mState == 3) && mIsVisible) {
        mpLayout->unbindAllAnmObj();
        mpLayout->bindAnmObj(mAnimations[0]);
        mAnimations[0]->play();
        mState = 1;
    }
    if ((mState == 1 || mState == 2) && !mIsVisible) {
        mpLayout->unbindAllAnmObj();
        mpLayout->bindAnmObj(mAnimations[1]);
        mAnimations[1]->play();
        mState = 3;
    }
    if (mState == 1 && mAnimations[0]->isFinished()) mState = 2;
    if (mState == 3 && mAnimations[1]->isFinished()) mState = 0;
    wchar_t number[32];
    RPSysStringUtility::GetStringHalfSizeNumber(arg->mHole, number, 32, false);
    wchar_t par[32];
    RPSysStringUtility::GetStringHalfSizeNumber(arg->mPar, par, 32, false);
    mBoxes[0]->setMessage(mpMessage, 0x5a46, 0, 2, number, par);
    mBoxes[1]->setMessage(mpMessage, 0x5a46, 0, 2, number, par);
    mpLayout->calc();
}

void RPGolLytHoleDemo::draw() {
    mpLayout->draw();
}

bool RPGolLytHoleDemo::isFinished() const {
    return mState == 0;
}

void RPGolLytHoleOut::init(RPSysLytResAccessor* res, RPSysMessage* message) {
    char name[256];
    mpMessage = message;
    for (int i = 0; i < 4; ++i) {
        Entry& e = mEntries[i];
        sprintf(name, "glfHoleOutText_%02d.brlyt", i);
        e.layout = RPSysLayout::create(NULL, res, name);
        for (int j = 0; j < 3; ++j) {
            sprintf(name, "T_holeOut_%02d", j);
            e.boxes[j] = e.layout->findTextBox(name);
        }
        sprintf(name, "glfHoleOutText_%02d_holeOut_00.brlan", i);
        e.animation = e.layout->createAnmObj(NULL, res, name);
    }
    mState = 0;
}

void RPGolLytHoleOut::reset() {
    for (int i = 0; i < 4; ++i) {
        Entry& e = mEntries[i];
        e.layout->reset();
        e.layout->unbindAllAnmObj();
    }
    mState = 0;
    mIndex = 0;
}

void RPGolLytHoleOut::calc(SceneContext* context) {
    RPGolLayoutArg* arg = reinterpret_cast<RPGolLayoutArg*>(context);
    int indices[] = {0, 0, 0, 0, 1, 2, 2, 2};
    mIndex = arg->mHoleResult >= 1000 ? indices[arg->mHoleResult - 1000] : 3;
    Entry& e = mEntries[mIndex];
    bool started = false;
    if ((mState == 0 || mState == 3) && mIsVisible) {
        e.layout->unbindAllAnmObj();
        e.layout->bindAnmObj(e.animation);
        e.animation->play();
        mState = 1;
        started = true;
    }
    if ((mState == 1 || mState == 2) && !mIsVisible) mState = 0;
    if (mState == 1 && e.animation->isFinished()) mState = 0;
    int index = arg->mHoleResult >= 1000 ? arg->mHoleResult - 1000 : 8;
    for (int i = 0; i < 3; ++i) {
        if (index == 8) {
            wchar_t score[32];
            RPSysStringUtility::GetStringHalfSizeNumber(arg->mHoleResult, score, 32, true);
            e.boxes[i]->setText(score);
        } else {
            e.boxes[i]->setMessage(mpMessage, 0x5a6e, index);
        }
    }
    e.layout->calc();
    if (started) {
        const char* name = NULL;
        if (arg->mHoleResult == 1001) name = "Gol_2d_albat";
        if (arg->mHoleResult == 1002) name = "Gol_2d_eagle";
        if (arg->mHoleResult == 1003) name = "Gol_2d_birdie";
        if (name != NULL) {
            MTX34 mtx = e.boxes[0]->GetGlobalMtx();
            RPSysEffect effect(name, mDrawGroup, 0);
            effect.create();
            effect.setPos(VEC3(mtx._03, mtx._13, mtx._23));
            effect.update();
        }
    }
}

void RPGolLytHoleOut::draw() {}

void RPGolLytHoleOut::vf_20() {
    mEntries[mIndex].layout->draw();
}

bool RPGolLytHoleOut::isFinished() const {
    return mState == 0;
}

void RPGolLytTargetPoint::init(RPSysLytResAccessor* res, RPSysMessage* message) {
    mpMessage = message;
    mpLayout = RPSysLayout::create(NULL, res, "glfTargetPoint_00.brlyt");
    mAnimations[0] = mpLayout->createAnmObj(NULL, res, "glfTargetPoint_00_point_00.brlan");
    mBoxes[0] = mpLayout->findTextBox("T_point_01");
    mBoxes[1] = mpLayout->findTextBox("T_point_00");
    mState = 0;
}

void RPGolLytTargetPoint::reset() {
    mpLayout->reset();
    mpLayout->unbindAllAnmObj();
    mState = 0;
}

void RPGolLytTargetPoint::calc(SceneContext* context) {
    RPGolLayoutArg* arg = reinterpret_cast<RPGolLayoutArg*>(context);
    if ((mState == 0 || mState == 3) && mIsVisible) {
        mpLayout->unbindAllAnmObj();
        mpLayout->bindAnmObj(mAnimations[0]);
        mAnimations[0]->play();
        mState = 1;
    }
    if ((mState == 1 || mState == 2) && !mIsVisible) {
        mState = 0;
    }
    if (mState == 1 && mAnimations[0]->isFinished()) {
        mState = 0;
    }
    int index = -1;
    if (arg->mTargetPoints == 0) index = 0;
    if (arg->mTargetPoints == 10) index = 1;
    if (arg->mTargetPoints == 25) index = 2;
    if (arg->mTargetPoints == 50) index = 3;
    if (arg->mTargetPoints == 100) index = 4;
    if (arg->mTargetPoints == 75) index = 5;
    u32 colors[] = {0, 1, 1, 1, 2, 1};
    mBoxes[0]->setMessage(mpMessage, 0x5b69, index);
    mBoxes[1]->setMessage(mpMessage, 0x5b69, index);
    mpLayout->changeFontColor(mBoxes[1], colors[index]);
    mpLayout->calc();
}

void RPGolLytTargetPoint::draw() {
    mpLayout->draw();
}

bool RPGolLytTargetPoint::isFinished() const {
    return mState == 0;
}

void RPGolLytShotNumber::init(RPSysLytResAccessor* res, RPSysMessage* message) {
    mpMessage = message;
    mpLayout = RPSysLayout::create(NULL, res, "glfShotNumber_00.brlyt");
    mAnimations[0] = mpLayout->createAnmObj(NULL, res, "glfShotNumber_00_in_00.brlan");
    mAnimations[1] = mpLayout->createAnmObj(NULL, res, "glfShotNumber_00_out_00.brlan");
    mBoxes[0] = mpLayout->findTextBox("T_shot_00");
    mBoxes[1] = mpLayout->findTextBox("T_shot_01");
    mBoxes[2] = mpLayout->findTextBox("T_shot_02");
    mState = 0;
}

void RPGolLytShotNumber::reset() {
    mpLayout->reset();
    mpLayout->unbindAllAnmObj();
    mState = 0;
}

void RPGolLytShotNumber::calc(SceneContext* context) {
    RPGolLayoutArg* arg = reinterpret_cast<RPGolLayoutArg*>(context);
    if ((mState == 0 || mState == 3) && mIsVisible) {
        mpLayout->unbindAllAnmObj();
        mpLayout->bindAnmObj(mAnimations[0]);
        mAnimations[0]->play();
        mState = 1;
    }
    if ((mState == 1 || mState == 2) && !mIsVisible) {
        mpLayout->unbindAllAnmObj();
        mpLayout->bindAnmObj(mAnimations[1]);
        mAnimations[1]->play();
        mState = 3;
    }
    if (mState == 1 && mAnimations[0]->isFinished()) mState = 2;
    if (mState == 3 && mAnimations[1]->isFinished()) mState = 0;
    wchar_t number[32];
    RPSysStringUtility::GetStringHalfSizeNumber(arg->mShotNumber, number, 32, false);
    mBoxes[0]->setMessage(mpMessage, 0x5a50, 0, 1, number);
    mBoxes[1]->setMessage(mpMessage, 0x5a50, 0, 1, number);
    mBoxes[2]->setMessage(mpMessage, 0x5a50, 0, 1, number);
    mpLayout->calc();
}

void RPGolLytShotNumber::draw() {
    mpLayout->draw();
}

bool RPGolLytShotNumber::isFinished() const {
    return mState == 0;
}

void RPGolLytStartPoint::init(RPSysLytResAccessor* res, RPSysMessage* message) {
    mpMessage = message;
    mpLayout = RPSysLayout::create(NULL, res, "glfStartPoint_00.brlyt");
    mAnimations[0] = mpLayout->createAnmObj(NULL, res, "glfStartPoint_00_startPoint_00.brlan");
    mBoxes[0] = mpLayout->findTextBox("T_startPoint_00");
    mBoxes[1] = mpLayout->findTextBox("T_startPoint_01");
    mBoxes[2] = mpLayout->findTextBox("T_startPoint_02");
    mState = 0;
}

void RPGolLytStartPoint::reset() {
    mpLayout->reset();
    mpLayout->unbindAllAnmObj();
    mState = 0;
}

void RPGolLytStartPoint::calc(SceneContext* context) {
    RPGolLayoutArg* arg = reinterpret_cast<RPGolLayoutArg*>(context);
    if ((mState == 0 || mState == 3) && mIsVisible) {
        mpLayout->unbindAllAnmObj();
        mpLayout->bindAnmObj(mAnimations[0]);
        mAnimations[0]->play();
        mState = 1;
    }
    if ((mState == 1 || mState == 2) && !mIsVisible) {
        mState = 0;
    }
    if (mState == 1 && mAnimations[0]->isFinished()) {
        mState = 0;
        mpLayout->unbindAllAnmObj();
    }
    wchar_t number[32];
    RPSysStringUtility::GetStringHalfSizeNumber(arg->mStartPoint, number, 32, false);
    mBoxes[0]->setMessage(mpMessage, 0x5aa0, 0, 1, number);
    mBoxes[1]->setMessage(mpMessage, 0x5aa0, 0, 1, number);
    mBoxes[2]->setMessage(mpMessage, 0x5aa0, 0, 1, number);
    mpLayout->calc();
}

void RPGolLytStartPoint::draw() {
    mpLayout->draw();
}

bool RPGolLytStartPoint::isFinished() const {
    return mState == 0;
}

void RPGolLytGiveUp::init(RPSysLytResAccessor* res, RPSysMessage* message) {
    mpMessage = message;
    mpLayout = RPSysLayout::create(NULL, res, "glfGiveUp_00.brlyt");
    mAnimations[0] = mpLayout->createAnmObj(NULL, res, "glfGiveUp_00_giveUp_00.brlan");
    mBoxes[0] = mpLayout->findTextBox("T_giveUp_00");
    mBoxes[1] = mpLayout->findTextBox("T_giveUp_01");
    mBoxes[2] = mpLayout->findTextBox("T_giveUp_02");
    mBoxes[3] = mpLayout->findTextBox("T_score_00");
    mBoxes[4] = mpLayout->findTextBox("T_score_01");
    mBoxes[5] = mpLayout->findTextBox("T_score_02");
    mState = 0;
}

void RPGolLytGiveUp::reset() {
    mpLayout->reset();
    mpLayout->unbindAllAnmObj();
    mState = 0;
}

void RPGolLytGiveUp::calc(SceneContext* context) {
    RPGolLayoutArg* arg = reinterpret_cast<RPGolLayoutArg*>(context);
    if ((mState == 0 || mState == 3) && mIsVisible) {
        mpLayout->unbindAllAnmObj();
        mpLayout->bindAnmObj(mAnimations[0]);
        mAnimations[0]->play();
        mState = 1;
    }
    if ((mState == 1 || mState == 2) && !mIsVisible) {
        mState = 0;
    }
    if (mState == 1 && mAnimations[0]->isFinished()) {
        mState = 0;
        mpLayout->unbindAllAnmObj();
    }
    wchar_t number[32];
    RPSysStringUtility::GetStringHalfSizeNumber(arg->mGiveUpScore, number, 32, true);
    mBoxes[0]->setMessage(mpMessage, 0x5a78, 0);
    mBoxes[1]->setMessage(mpMessage, 0x5a78, 0);
    mBoxes[2]->setMessage(mpMessage, 0x5a78, 0);
    mBoxes[3]->setText(number);
    mBoxes[4]->setText(number);
    mBoxes[5]->setText(number);
    mpLayout->calc();
}

void RPGolLytGiveUp::draw() {
    mpLayout->draw();
}

bool RPGolLytGiveUp::isFinished() const {
    return mState == 0;
}

void RPGolLytLiePin::init(RPSysLytResAccessor* res, RPSysMessage* message) {
    mpMessage = message;
    mpLayout = RPSysLayout::create(NULL, res, "glfLiePinTA_00.brlyt");
    mAnimations[0] = mpLayout->createAnmObj(NULL, res, "glfLiePinTA_00_in_00.brlan");
    mAnimations[1] = mpLayout->createAnmObj(NULL, res, "glfLiePinTA_00_out_00.brlan");
    mAnimations[2] = mpLayout->createAnmObj(NULL, res, "glfLiePinTA_00_tryAgain_00.brlan");
    mpTryAgain = mpLayout->findPane("N_tTryAgain_00");
    mBoxes[0] = mpLayout->findTextBox("T_lie_00");
    mBoxes[1] = mpLayout->findTextBox("T_lie_01");
    mBoxes[2] = mpLayout->findTextBox("T_pin_00");
    mBoxes[3] = mpLayout->findTextBox("T_pin_01");
    mpLayout->findTextBox("T_tryAgain_00")->setMessage(message, 0x5ab4, 0);
    mpLayout->findTextBox("T_tryAgain_01")->setMessage(message, 0x5ab4, 0);
    mpLayout->findTextBox("T_tryAgain_02")->setMessage(message, 0x5ab4, 0);
    mState = 0;
}

void RPGolLytLiePin::reset() {
    mpLayout->reset();
    mpLayout->unbindAllAnmObj();
    mState = 0;
}

void RPGolLytLiePin::calc(SceneContext* context) {
    int animation = 0;
    RPGolLayoutArg* arg = reinterpret_cast<RPGolLayoutArg*>(context);
    if (arg->mTryAgain) animation = 2;
    if ((mState == 0 || mState == 3) && mIsVisible) {
        mpLayout->unbindAllAnmObj();
        mpLayout->bindAnmObj(mAnimations[animation]);
        mAnimations[animation]->play();
        mState = 1;
        if (animation == 2) mpTryAgain->SetVisible(true);
        else mpTryAgain->SetVisible(false);
    }
    if ((mState == 1 || mState == 2) && !mIsVisible) {
        mpLayout->unbindAllAnmObj();
        mpLayout->bindAnmObj(mAnimations[1]);
        mAnimations[1]->play();
        mState = 3;
    }
    if (mState == 1 && mAnimations[animation]->isFinished()) mState = 2;
    if (mState == 3 && mAnimations[1]->isFinished()) mState = 0;
    mBoxes[0]->setMessage(mpMessage, 0x5a64, arg->mLie);
    mBoxes[1]->setMessage(mpMessage, 0x5a64, arg->mLie);
    int id;
    bool previous = arg->mUseShortDistance;
    if (!(arg->mMode != 0 && arg->mMode != 1 && arg->mMode != 2)) {
        arg->mUseShortDistance = true;
    }
    f32 distance = arg->GetDistance();
    wchar_t number[64];
    RPSysStringUtility::GetStringHalfSizeNumber(distance, 2, 1, number, 64,
                                                false, RPSysStringUtility::cFillType_HalfWidth);
    int plural = !RPSysStringUtility::IsSingular(RPSysStringUtility::GetFloat(number));
    if (arg->mUnk80) {
        id = 0x5b0f;
        plural = 1;
    } else if (arg->mUseShortDistance) {
        id = 0x5a66;
    } else {
        id = 0x5a65;
        RPSysStringUtility::GetStringHalfSizeNumber(int(distance), number, 64, false);
    }
    mBoxes[2]->setMessage(mpMessage, id, plural, 1, number);
    mBoxes[3]->setMessage(mpMessage, id, plural, 1, number);
    arg->mUseShortDistance = previous;
    if (!(arg->mLie != 5 && arg->mLie != 6)) {
        mBoxes[2]->SetVisible(false);
        mBoxes[3]->SetVisible(false);
    } else {
        mBoxes[2]->SetVisible(true);
        mBoxes[3]->SetVisible(true);
    }
    mpLayout->calc();
}

void RPGolLytLiePin::draw() {
    mpLayout->draw();
}

bool RPGolLytLiePin::isFinished() const {
    return mState == 0;
}
