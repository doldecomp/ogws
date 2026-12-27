#ifndef RP_BSB_SEQUENCE_MANAGER_H
#define RP_BSB_SEQUENCE_MANAGER_H
#include <Pack/RPSports/RPBsbScene/RPBsbObjectBase.h>

class RPBsbRemote;
class RPBsbField;
class RPBsbSequenceBase;
class RPBsbSequenceManager;
class RPBsbSequenceLight;
struct RPBsbSequenceArgs;

struct RPBsbStateStorage {
    u8 unk_0x0[0x28];
};

class RPBsbStateMachine : public RPBsbStateStorage {
public:
    RPBsbStateMachine();
    virtual ~RPBsbStateMachine() {}
    virtual void Tick();
    virtual void StateIdle();
    virtual void Begin();
};

class RPBsbSequenceState {
public:
    typedef void (RPBsbSequenceManager::*Action)(RPBsbSequenceState*);
    RPBsbSequenceState() : mpOwner(NULL), mEnter(NULL), mUpdate(NULL) {}
    virtual ~RPBsbSequenceState();
    virtual void Enter();
    virtual void Update();
    void Set(RPBsbSequenceManager* owner, Action enter, Action update) {
        mpOwner = owner;
        mEnter = enter;
        mUpdate = update;
    }
private:
    RPBsbSequenceManager* mpOwner;
    Action mEnter;
    Action mUpdate;
};

class RPBsbSequenceManager : public RPBsbStateMachine, public RPUtlObjBase {
public:
    RPBsbSequenceManager();
    virtual ~RPBsbSequenceManager();
    virtual void Begin();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x1C();
    virtual int VF_0x20();
    virtual void Stop();
    virtual void BeginPlay(RPBsbSequenceState*);
    virtual void UpdatePlay(RPBsbSequenceState*);
    virtual void BeginResult(RPBsbSequenceState*);
    virtual void UpdateResult(RPBsbSequenceState*);
    void Create(RPBsbSequenceArgs* args);

private:
    void UpdateScene();
    RPBsbSequenceState mPlay;
    RPBsbSequenceState mResult;
    f32 mSpeed;
    RPBsbRemote* mpRemotes;
    RPBsbSequenceBase* mpSequence;
    RPBsbField* mpField;
    RPBsbSequenceLight* mpLight;
};

#endif
