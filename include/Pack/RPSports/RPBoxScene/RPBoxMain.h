#ifndef RP_BOX_MAIN_H
#define RP_BOX_MAIN_H
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>

class RPBoxMain : public BoxMatch {
public:
    RPBoxMain();
    virtual ~RPBoxMain();
    virtual void Configure();
    virtual void LoadResource();
    virtual void Reset();
    virtual void BeginFrame();
    virtual void Calculate();
    virtual void EndFrame();
    virtual void Exit();
    virtual void Draw();
    bool UsesReplayRate() const;
    bool IsRoundStart() const;

private:
    void ResetScore() DECOMP_DONT_INLINE;
    void DecideResult();
};
#endif
