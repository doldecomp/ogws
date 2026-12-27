#ifndef RP_GOL_LYT_PARTS_H
#define RP_GOL_LYT_PARTS_H
#include <Pack/RPSports/RPSportsCommon/RPSportsLytBase.h>

class RPGolLytHoleDemo : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;

private:
    RPSysLayout* mpLayout;
    int mState;
    RPSysLytAnmObj* mAnimations[2];
    RPSysMessage* mpMessage;
    RPSysLytTextBox* mBoxes[2];
};

class RPGolLytHoleOut : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual void vf_20();
    virtual bool isFinished() const;

private:
    struct Entry {
        RPSysLayout* layout;
        RPSysLytTextBox* boxes[3];
        RPSysLytAnmObj* animation;
    };
    Entry mEntries[4];
    int mState;
    RPSysMessage* mpMessage;
    int mIndex;
};

class RPGolLytTargetPoint : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;

private:
    RPSysLayout* mpLayout;
    int mState;
    RPSysLytAnmObj* mAnimations[1];
    RPSysMessage* mpMessage;
    RPSysLytTextBox* mBoxes[2];
};

class RPGolLytShotNumber : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;

private:
    RPSysLayout* mpLayout;
    int mState;
    RPSysLytAnmObj* mAnimations[2];
    RPSysMessage* mpMessage;
    RPSysLytTextBox* mBoxes[3];
};

class RPGolLytStartPoint : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;

private:
    RPSysLayout* mpLayout;
    int mState;
    RPSysLytAnmObj* mAnimations[1];
    RPSysMessage* mpMessage;
    RPSysLytTextBox* mBoxes[3];
};

class RPGolLytGiveUp : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;

private:
    RPSysLayout* mpLayout;
    int mState;
    RPSysLytAnmObj* mAnimations[1];
    RPSysMessage* mpMessage;
    RPSysLytTextBox* mBoxes[6];
};

class RPGolLytLiePin : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;

private:
    RPSysLayout* mpLayout;
    int mState;
    RPSysLytAnmObj* mAnimations[3];
    RPSysMessage* mpMessage;
    RPSysLytTextBox* mBoxes[4];
    nw4r::lyt::Pane* mpTryAgain;
};

#endif
