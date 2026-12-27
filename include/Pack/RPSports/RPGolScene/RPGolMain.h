#ifndef RP_GOL_MAIN_H
#define RP_GOL_MAIN_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

class RPGolScene;
class RPGolSound;
class RPSysMessage;

class RPGolMainBase : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolMainBase() {}
};

class RPGolMain : public RPGolMainBase {
public:
    static void CreateInstance();
    static void DestroyInstance();
    virtual ~RPGolMain();

    void Configure();
    void LoadResource();
    void Reset();
    void ResetField();
    void StartHole(int player);
    void Update();
    void Exit();
    void Draw();
    void EnableScene();
    void DisableScene();

    RPGolScene* mpScene;
    RPGolSound* mpSound;
    RPSysMessage* mpMessage;
    bool mUnk10;
    bool mUnk11;
};

extern RPGolMain* lbl_804BF850;

#endif
