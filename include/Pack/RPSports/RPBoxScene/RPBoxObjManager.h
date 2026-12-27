#ifndef RP_BOX_OBJ_MANAGER_H
#define RP_BOX_OBJ_MANAGER_H
#include <Pack/types_pack.h>

struct BoxDirectorPlayer;
class RPBoxAudience;
class RPBoxMiiManager;
class RPBoxPosition;
class RPBoxBallManager;
class RPBoxSandbag;

struct BoxManagedObject {
    u8 pad[0xC];
    u16 flags;
    u16 reserved;
};

struct BoxTargetState {
    u8 pad[0xC];
};

struct BoxTarget : BoxTargetState {
    virtual ~BoxTarget() {}
    virtual void Start() = 0;
    void Reset() { Start(); }
    virtual void Stop() = 0;
    virtual bool IsDone() const = 0;
};

struct BoxTrainingObject : BoxManagedObject, BoxTarget {};

struct BoxObjectStorage {
    BoxObjectStorage();
    u8 pad[0x408];
};

class RPBoxObjManager : private BoxObjectStorage {
public:
    virtual ~RPBoxObjManager();
    virtual void ConfigureObjects();
    virtual void LoadResource();
    virtual void Reset();
    virtual void Calculate();
    virtual void BeginFrame();
    virtual void Simulate();
    virtual void Entry();
    virtual void Exit();
    virtual void Create();
    virtual void RegisterObjects();
    virtual void Draw();
    BoxManagedObject* GetField() const { return field; }
    BoxDirectorPlayer* Get(u8 i) const { return players[i]; }
    RPBoxMiiManager* GetMiis() const { return miis; }
    BoxTarget* GetTarget(int mode);

private:
    void SetMatchStates() DECOMP_DONT_INLINE;
    void SetTrainingStates() DECOMP_DONT_INLINE;
    void DrawPlayers() DECOMP_DONT_INLINE;

    BoxManagedObject* field;
    RPBoxAudience* audience;
    BoxDirectorPlayer* players[2];
    BoxDirectorPlayer* pool[3];
    void* camera;
    RPBoxBallManager* balls;
    RPBoxSandbag* bag;
    RPBoxPosition* position;
    RPBoxMiiManager* miis;
};
#endif
