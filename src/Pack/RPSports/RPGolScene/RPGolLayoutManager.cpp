#include <Pack/RPSports/RPGolScene/RPGolLayoutManager.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytChallenge.h>
#include <Pack/RPUtility/RPUtlLayoutSimpleBase.h>
#include <Pack/RPKernel/IRPSysHostIOSocket.h>

using nw4r::math::MTX34;

RPGolLayoutManager* lbl_804BF948;
extern int lbl_804BF6E8;
extern "C" MTX34 fn_802BDD70(RPSportsLytBase*);
extern "C" MTX34 fn_802BDE24(RPSportsLytBase*, u8);
extern "C" void fn_802BDEEC(RPSportsLytBase*);

class RPSportsLytPlayerChange : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;
    u8 pad[0xc];
    int state;
    u8 tail[0x5c];
};

class RPSportsLytPlayerRecord : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;
    u8 pad[0xec];
};

class RPGolLytShotInfo : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;
    u8 pad[0x2ec];
};

class RPGolLytHoleOut : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;
    u8 pad[0x5c];
};

class RPGolLytHoleDemo : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;
    u8 pad[0x1c];
};

class RPGolLytTargetPoint : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;
    u8 pad[0x18];
};

class RPGolLytShotNumber : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;
    u8 pad[0x20];
};

class RPGolLytStartPoint : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;
    u8 pad[0x1c];
};

class RPGolLytGiveUp : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;
    u8 pad[0x28];
};

class RPGolLytLiePin : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;
    u8 pad[0x2c];
};

class RPGolLytScorecard : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;
    u8 pad[0x484];
};

class RPSportsLytBwgGlfScorecard : public RPSportsLytBase, public IRPSysHostIOSocket {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;
    u8 pad[0x104];
    int state;
    u8 tail[0x2c];
};

class RPGolLytExplain : public RPSportsLytBase {
public:
    virtual void init(RPSysLytResAccessor*, RPSysMessage*);
    virtual void reset();
    virtual void calc(SceneContext*);
    virtual void draw();
    virtual bool isFinished() const;
    u8 pad[0x4c];
};

void RPGolLayoutManager::CreateInstance() {
    lbl_804BF948 = new RPGolLayoutManager();
}

void RPGolLayoutManager::DestroyInstance() {
    delete lbl_804BF948;
    lbl_804BF948 = NULL;
}

inline RPGolLayoutManager::RPGolLayoutManager() {
    mpArg = new RPGolLayoutArg();
    lbl_804BF6E8 = 1;
}

RPGolLayoutManager::~RPGolLayoutManager() {}

void RPGolLayoutManager::Configure(u8 view, u8 secondView, int x, int y,
                                   u8 overlayView, u32 group) {
    mX = x;
    mY = y;
    mView = view;
    mSecondView = secondView;
    mOverlayView = overlayView;
    for (int i = 0; i < 3; ++i) {
        mpAccessors[i] = RPSysLytResAccessor::create();
    }
    std::memset(mEntries, 0, sizeof(mEntries));
    mEntries[0].layout = new RPSportsLytPlayerChange();
    mEntries[1].layout = new RPSportsLytPlayerRecord();
    mEntries[2].layout = new RPGolLytShotInfo();
    mEntries[3].layout = new RPGolLytHoleOut();
    mEntries[4].layout = new RPGolLytHoleDemo();
    mEntries[5].layout = new RPGolLytTargetPoint();
    mEntries[6].layout = new RPGolLytShotNumber();
    mEntries[7].layout = new RPGolLytStartPoint();
    mEntries[8].layout = new RPGolLytGiveUp();
    mEntries[9].layout = new RPGolLytLiePin();
    mEntries[10].layout = new RPGolLytScorecard();
    mEntries[11].layout = new RPSportsLytBwgGlfScorecard();
    mEntries[12].layout = new RPSportsLytChallenge();
    mEntries[13].layout = new RPGolLytExplain();
    for (int i = 0; i < 14; ++i) {
        mEntries[i].layout->vf_08();
        mEntries[i].layout->mDrawGroup = group;
    }
}

void RPGolLayoutManager::LoadResource(EGG::Archive* local, EGG::Archive* shared,
                                      RPSysMessage* message) {
    RPUtlLayoutSimpleBase::mountArchive(local, "golf.arc", mpAccessors[0]);
    RPUtlLayoutSimpleBase::mountArchive(shared, "playerIntroduction.arc", mpAccessors[1]);
    RPUtlLayoutSimpleBase::mountArchive(local, "BwgGlfScorecard.arc", mpAccessors[2]);
    for (int i = 0; i < 14; ++i) {
        if (i == 11) {
            mEntries[i].layout->init(mpAccessors[2], message);
        } else if (i == 0 || i == 1) {
            mEntries[i].layout->init(mpAccessors[1], message);
        } else {
            mEntries[i].layout->init(mpAccessors[0], message);
        }
    }
}

void RPGolLayoutManager::Reset() {
    for (int i = 0; i < 14; ++i) {
        mEntries[i].layout->reset();
        mEntries[i].active = false;
        mEntries[i].visible = false;
        mEntries[i].frames = 0;
    }
    mLastVisible = -1;
}

static inline bool IsClosing(const int& state) {
    return state == 3 || state == 0;
}

void RPGolLayoutManager::Update() {
    if (mpArg == NULL) {
        return;
    }
    for (int i = 0; i < 14; ++i) {
        Entry& entry = mEntries[i];
        entry.layout->setVisible(entry.visible);
        if (entry.active) {
            entry.layout->calc(reinterpret_cast<SceneContext*>(mpArg));
            ++entry.frames;
        } else {
            entry.frames = 0;
        }
        if (!entry.visible && entry.layout->isFinished()) {
            entry.active = false;
        }
    }
    SetVisible(6, mEntries[0].active);
    if (mEntries[0].active &&
        IsClosing(static_cast<RPSportsLytPlayerChange*>(mEntries[0].layout)->state)) {
        SetVisible(6, false);
    }
    SetVisible(10, mEntries[11].active);
    if (mEntries[11].active &&
        IsClosing(static_cast<RPSportsLytBwgGlfScorecard*>(mEntries[11].layout)->state)) {
        SetVisible(10, false);
    }
}

void RPGolLayoutManager::Draw(u8 view, RPGrpRenderer::RenderPassState pass) {
    if (view == mView && pass == RPGrpRenderer::RENDERPASS_DRAW2D) {
        for (int i = 0; i < 14; ++i) {
            Entry& entry = mEntries[i];
            if (entry.active && entry.frames != 0) {
                entry.layout->draw();
                entry.layout->vf_1C();
            }
        }
    }
    if (view == mOverlayView && pass == RPGrpRenderer::RENDERPASS_DRAW2D) {
        for (int i = 0; i < 14; ++i) {
            Entry& entry = mEntries[i];
            if (entry.active && entry.frames != 0) {
                entry.layout->vf_20();
            }
        }
    }
    if (view == mOverlayView && pass == RPGrpRenderer::RENDERPASS_DRAW2D) {
        RPSportsLytBase* info = mEntries[2].layout;
        if (mEntries[2].active && mEntries[2].frames != 0) {
            fn_802BDEEC(info);
        }
    }
}

void RPGolLayoutManager::SetVisible(int index, bool visible) {
    mEntries[index].visible = visible;
    if (visible) {
        mEntries[index].active = true;
        mLastVisible = index;
    }
}

bool RPGolLayoutManager::IsFinished(int index) {
    int order[] = {0, 3, 5, 7, 8, 11};
    for (u32 i = 0; i < 6; ++i) {
        int id = order[i];
        if (mEntries[id].active && mEntries[id].layout->isFinished() &&
            mEntries[id].frames > 0) {
            mEntries[id].visible = false;
            mEntries[id].layout->setVisible(false);
            mEntries[id].active = false;
            return true;
        }
    }
    if (index != -1) {
        return !mEntries[index].active;
    }
    return !mEntries[mLastVisible].active;
}

RPGolLayoutManager::Point RPGolLayoutManager::GetClubPosition() const {
    if (!mEntries[2].frames) {
        return Point(1000.0f, 0.0f);
    }
    MTX34 matrix;
    matrix = fn_802BDE24(mEntries[2].layout, mpArg->mClub);
    return Point(matrix._03, matrix._13);
}

RPGolLayoutManager::Point RPGolLayoutManager::GetShotPosition() const {
    if (!mEntries[2].frames) {
        return Point(1000.0f, 0.0f);
    }
    MTX34 matrix;
    matrix = fn_802BDD70(mEntries[2].layout);
    return Point(matrix._03, matrix._13);
}

static inline int Scaled(f32 value, f32 scale) {
    return static_cast<int>(value * scale);
}

int RPGolLayoutManager::GetShotWidth() const {
    MTX34 matrix;
    matrix = fn_802BDD70(mEntries[2].layout);
    int width = Scaled(matrix._00, 80.0f);
    if (width <= 0) {
        width = 1;
    }
    return width;
}

int RPGolLayoutManager::GetShotHeight() const {
    MTX34 matrix;
    matrix = fn_802BDD70(mEntries[2].layout);
    return Scaled(matrix._11, 64.0f);
}
