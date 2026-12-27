#ifndef RP_SPORTS_LYT_BASE_H
#define RP_SPORTS_LYT_BASE_H
#include <Pack/RPKernel.h>

struct SceneContext;

class RPSportsLytBase {
    friend class RPGolLayoutManager;
public:
    RPSportsLytBase() : mIsVisible(false) {}
    virtual void vf_08() {}
    virtual void init(RPSysLytResAccessor*, RPSysMessage*) = 0;
    virtual void reset() = 0;
    virtual void calc(SceneContext*) = 0;
    virtual void draw() = 0;
    virtual void vf_1C() {}
    virtual void vf_20() {}
    virtual void setVisible(bool visible) { mIsVisible = visible; }
    virtual bool isFinished() const = 0;
    virtual bool vf_2C() const { return true; }

protected:
    u8 mIsVisible;
    u32 mDrawGroup;
};

#endif
