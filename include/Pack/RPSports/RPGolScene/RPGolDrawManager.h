#ifndef RP_GOL_DRAW_MANAGER_H
#define RP_GOL_DRAW_MANAGER_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
class RPGrpScreen;

// Partial screen layout used by camera code that only changes the Y offset.
struct TiltSettings {
    u8 pad[0x24];
    f32 angle;
};

class RPGolCameraBase;
class RPGrpShadowTexture;

class RPGolDrawManagerBase : public RP_DEBUG_STUB_1 {};

class RPGolDrawManager : public RPGolDrawManagerBase {
public:
    RPGolDrawManager();
    static void CreateInstance();
    static void DestroyInstance();
    virtual ~RPGolDrawManager();
    void InitShadows();
    void CreateScreens();
    void CreateViews();
    void UpdateTreeOpacity();
    void AttachMainCamera(RPGolCameraBase* camera);
    void AttachMapCamera(RPGolCameraBase* camera);
    void AttachStaticCamera(RPGolCameraBase* camera);
    void AttachTiltCamera(RPGolCameraBase* camera);
    void SetMainFov(RPGolCameraBase* camera);
    void SetTiltFov(RPGolCameraBase* camera);
    void Draw();
    void SetShadowTexture(int index, RPGrpShadowTexture* texture);
    f32 GetMapScale(f32 width, f32 height, f32 scale, f32 minimum) const;
    void SetMapScale(f32 scale);
    bool HideInset() const;
    void ResetTreeOpacity();
    void ConfigureLayout();
    void UpdateMapScreen();
    void UpdateTiltScreen();

    RPGrpScreen* overlay;
    RPGrpScreen* view;
    RPGrpScreen* map;
    RPGrpScreen* backdrop;
    union {
        RPGrpScreen* settings;
        TiltSettings* tiltSettings;
    };
    int currentOpacity;
    int treeOpacity;
    bool opacityInitialized;
};

extern RPGolDrawManager* lbl_804BF870;
#endif
