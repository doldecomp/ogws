#ifndef RP_SPORTS_BOX_SCENE_H
#define RP_SPORTS_BOX_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPSportsCommon.h>

//! @addtogroup rp_box
//! @{

/**
 * @brief Sports Pack Boxing scene
 */
class RPBoxObjManager;
class RPBoxSlowManager;
class RPBoxDirector;
class RPBoxMain;
class RPGrpScreen;
class RPGrpView;
struct BoxState;
struct BoxCameraChanger;
class RPBoxSound;

class RPBoxScene : public RPSportsBaseScene {
public:
    virtual void OnConfigure() override;    // at 0x5C
    virtual void OnLoadResource() override; // at 0x60
    virtual void OnReset() override;        // at 0x64
    virtual void OnCalculate() override;    // at 0x68
    virtual void OnUserDraw() override;     // at 0x6C
    virtual void OnExit() override;         // at 0x74

    static void* GetCommonFile(const char* name);
    static void* GetStageFile(const char* name);
    static void* GetTrainingFile(const char* name);
    f32 GetFrameRate() const;
    bool IsEvenFrame() const;
    void Notify();

private:
    void CreateViews();
    void SetDrawPaths(int mode);
    RPBoxObjManager* mpObjects;
    BoxCameraChanger* mpCamera;
    RPBoxSound* mpSound;
    RPBoxSlowManager* mpSlow;
    RPBoxMain* mpMain;
    BoxState* mpReplay;
    RPBoxDirector* mpDirector;
    RPGrpView* mpViews[8];
    RPGrpScreen* mpScreens[8];
    int mUnkF8;
    int mSnapshot;
    u16 mFlags;
    u32 mFrame;
    u32 mCounter;
};

//! @}

#endif
