#ifndef RP_BOX_OBJ_MANAGER_H
#define RP_BOX_OBJ_MANAGER_H
#include <Pack/types_pack.h>

struct BoxDirectorPlayer;

struct BoxManagedObject {
    u8 pad[0xC];
    u16 flags;
    u16 reserved;
};

struct BoxTargetState {
    u8 pad[0xC];
};

struct BoxTarget : BoxTargetState {
    virtual ~BoxTarget();
    virtual void Reset();
};

struct BoxTrainingObject : BoxManagedObject, BoxTarget {};

class RPBoxObjManager {
public:
    virtual ~RPBoxObjManager();
    void Create();
    void RegisterObjects();
    void Reset();
    void BeginFrame();
    void Simulate();
    void Entry();
    void Exit();
    void Draw();
    BoxDirectorPlayer* Get(u8 i) const { return players[i]; }
    BoxTarget* GetTarget(int mode);

private:
    void SetMatchStates() DECOMP_DONT_INLINE;
    void SetTrainingStates() DECOMP_DONT_INLINE;
    void DrawPlayers() DECOMP_DONT_INLINE;

    u8 pad[0x40C - 4];
    BoxManagedObject* field;
    void* audience;
    BoxDirectorPlayer* players[2];
    BoxDirectorPlayer* pool[3];
    void* camera;
    BoxTrainingObject* balls;
    BoxTrainingObject* bag;
    void* position;
    void* miis;
};
#endif
