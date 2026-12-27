#ifndef RP_BOX_SANDBAG_H
#define RP_BOX_SANDBAG_H
#include <Pack/RPSports/RPBoxScene/RPBoxBallManager.h>

class RPBoxBag;
class RPBoxLifeRing;

struct BoxBagSession : BoxBallStateData {
    BoxBagSession() { Init(); }
    virtual ~BoxBagSession();
};

struct BoxBagRound : BoxBallStateData {
    BoxBagRound() { Init(); }
    virtual ~BoxBagRound();
};

class RPBoxSandbag : public RPUtlDohObjBase, public BoxTarget {
    friend class RPBoxBag;
public:
    RPBoxSandbag();
    virtual ~RPBoxSandbag();
    virtual void Create();
    virtual void LoadResource();
    virtual void Reset();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void Start();
    virtual void Stop();
    virtual bool IsDone() const;
    bool GetPosition(nw4r::math::VEC3& out) const;
    void UpdatePhysics();
    void DrawShadows();
    void TestBags();
    void TestPlayer(BoxDirectorPlayer* player);
    void TestField(BoxManagedObject* field);
    void Simulate();

private:
    RPBoxBag* bags[4];
    RPBoxBag* current;
    GXColor color;
    BoxBagSession session;
    BoxBagRound round;
    int counter;
    u16 hits, timer;
    u8 unk80[0x20];
    RPBoxLifeRing* life;
    u16 score;
};

#endif
