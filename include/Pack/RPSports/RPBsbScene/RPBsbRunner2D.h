#ifndef RP_BSB_RUNNER_2D_H
#define RP_BSB_RUNNER_2D_H
#include <Pack/RPSports/RPBsbScene/RPBsbObjectBase.h>
#include <egg/math/eggVector.h>

class RPBsbLytVsGame;

class RPBsbRunner2D : public RPUtlObjBase {
public:
    RPBsbRunner2D();
    virtual ~RPBsbRunner2D();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual void Stop();

    void Clear();
    void AddRunner(int bases, bool forceOnly);

private:
    enum { Inactive, Running, OnBase, Scored };
    struct Runner {
        Runner();
        ~Runner();
        EGG::Vector3f position;
        int state;
        int base;
        int remaining;
        f32 frame;
    };

    void UpdateDiamond() DECOMP_DONT_INLINE;
    void ForceAdvance(Runner* batter);
    void MoveRunners(f32 scale);

    int mUnk14;
    Runner* mpRunners;
    EGG::Vector3f mBases[4];
    EGG::Vector3f mStops[4];
    RPBsbLytVsGame* mpLayout;
};
#endif
