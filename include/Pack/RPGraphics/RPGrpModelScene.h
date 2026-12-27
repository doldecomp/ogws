#ifndef RP_GRAPHICS_MODEL_SCENE_H
#define RP_GRAPHICS_MODEL_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <egg/gfxe.h>

//! @addtogroup rp_graphics
//! @{

// Forward declarations
class RPGrpCamera;
class RPGrpScreen;
class RPGrpProjectionObject;
class RPGrpDrawPathManager;

/**
 * @brief Model rendering scene
 */
class RPGrpModelScene {
    friend class RPGrpModelManager;
    static MEMAllocator* spPathAllocator;
    void PreCalculate();
    static void BeforeCalcBackground();
private:
    u8 mModelListCount;
    u8 unk01;
    u8 mIdx; // at 0x2
    u8 mSceneFlags;
    u8* mpPriorityOpa; // at 0x4
    u8* mpPriorityXlu; // at 0x8
    EGG::LightManager* mpLightManager; // at 0xC
    EGG::FogManager* mpFogManager;     // at 0x10
    RPGrpDrawPathManager* mpDrawPathManager; // at 0x14
    RPGrpProjectionObject* mpProjections[32]; // at 0x18
    nw4r::g3d::ScnRoot* mpScnRoot; // at 0x98
    EGG::ScnRootEx* mpScnRootEx; // at 0x9C
    struct ModelList {
        RPGrpModel* head;
        RPGrpModel* tail;
    };
    ModelList* mpModelLists; // at 0xA0

public:
    RPGrpDrawPathManager* GetDrawPathManager() const { return mpDrawPathManager; }

    RPGrpModelScene(u32 paths, u8 mode, EGG::LightManager* lights,
                    EGG::FogManager* fog);
    virtual ~RPGrpModelScene();                      // at 0x8
    virtual void CalcView();                         // at 0xC
    virtual void CalcDrawList();                     // at 0x10
    virtual void Draw();                             // at 0x14
    virtual void DrawFinish();                       // at 0x18

    void g_calc_background();

    void DrawPrepare(const RPGrpCamera* pCamera, const RPGrpScreen* pScreen);

    void appendModel(RPGrpModel* pModel);
    void setProjection(RPGrpProjectionObject* pObject);
    void clearProjection(RPGrpProjectionObject* pObject);

    /**
     * @brief Initializes a scene's projection matrix,
     * ambient lights, and fog GX
     */
    virtual void setupEnvironment() const; // at 0x1C
    virtual void setDrawPriority(RPGrpModel* pModel) const; // at 0x20
};

//! @}

#endif
