#ifndef RP_GOL_CAMERA_MANAGER_H
#define RP_GOL_CAMERA_MANAGER_H

#include <Pack/RPSports/RPGolScene/RPGolCameraBase.h>

class RPGolCameraChanger;
class RPGolCameraShot;
class RPGolCameraZoom;
class RPGolCameraResult;
class RPGolCameraPlace;
class RPGolCameraPursuit;
class RPGolCameraDemo;
class RPGolCameraMap;

class RPGolCameraManager : public RPGolCameraObject {
public:
    static void CreateInstance();
    static void DestroyInstance();
    RPGolCameraManager();
    virtual ~RPGolCameraManager();

    void CheckTransition();
    void Update();
    void Reset();
    void StartHole(int player);
    void LoadResource();
    void SetAnimation(u16 handle, const char* name, int frames);
    void SelectResult();
    void SelectDemo();
    bool IsDemoPlaying() const;
    static void SelectShot();
    static void SelectShotAlternate();
    static void ClearShotFlag();
    static void UpdateShot();
    static bool IsAlternateShot();
    static bool IsShot();
    static bool IsTracking();
    static RPGolCameraMap* GetMap();
    static f32 GetShotWeight();
    void SetPlaceTarget(int target);
    RPGolCameraBase* GetActive() const { return mpActive; }

private:
    inline void Select(RPGolCameraBase* next);
    RPGolCameraChanger* mpChanger;
    RPGolCameraBase* mpPrimary;
    RPGolCameraBase* mpActive;
    int mUnk10;
    int mOffsetTimer;
    RPGolCameraShot* mpShot;
    RPGolCameraZoom* mpZoom;
    RPGolCameraResult* mpResult;
    RPGolCameraPlace* mpPlace;
    RPGolCameraPursuit* mpPursuit;
    RPGolCameraDemo* mpDemo;
    RPGolCameraMap* mpMap;
    RPGolCameraStatic* mpStatic;
    RPGolCameraTilt* mpTilt;
};

extern RPGolCameraManager* lbl_804BF860;
#endif
