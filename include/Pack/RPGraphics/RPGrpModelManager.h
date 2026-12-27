#ifndef RP_GRAPHICS_MODEL_MANAGER_H
#define RP_GRAPHICS_MODEL_MANAGER_H
#include <Pack/types_pack.h>
#include <egg/core/eggAllocator.h>

//! @addtogroup rp_graphics
//! @{

// Forward declarations
class RPGrpDrawPathManager;
class RPGrpModelResManager;
class RPGrpModelMisc;
namespace EGG {
class LightManager;
class FogManager;
}
class RPGrpModelScene;

/**
 * @brief Model manager
 */
class RPGrpModelManager {
public:
    //! Maximum number of model scenes
    static const int MAX_SCENE = 8;

public:
    /**
     * @brief Gets the currently active manager instance
     */
    static RPGrpModelManager* GetCurrent() {
        return spCurrent;
    }

    EGG::LightManager* GetLightManager(u8 scene) const;
    EGG::FogManager* GetFogManager(u8 scene) const;
    static void SetCurrentNull();
    RPGrpModelManager(EGG::Allocator* allocator, MEMAllocator* pathAllocator);
    void CreateScene(u8 scene, u32 paths, u8 mode, EGG::LightManager* lights,
                     EGG::FogManager* fog);
    void BecomeCurrent();
    void Destruct();
    void PreCalculate();
    void DrawFinish();
    void CalcBackground();
    void PostCalculate();
    void CalculateInPause();

    RPGrpModelMisc* GetMisc() const { return mpMisc; }

    void SetSkipCalculation(bool skip) { mSkipCalculation = skip; }

    RPGrpDrawPathManager* GetDrawPathManager(u8 scene) const;

    RPGrpModelScene* GetModelScene(int i) {
        return mpModelScenes[i];
    }

private:
    void calcViews();

    //! Allocator used for model-related allocations
    static RPGrpModelManager* spCurrent;

    //! Model scenes
    RPGrpModelScene* mpModelScenes[MAX_SCENE]; // at 0x0
    RPGrpModelResManager* mpResManager; // at 0x20
    EGG::Allocator* mpAllocator; // at 0x24
    MEMAllocator* mpPathAllocator; // at 0x28
    bool mSkipCalculation; // at 0x2C

public:
    virtual ~RPGrpModelManager() {}

private:
    RPGrpModelMisc* mpMisc; // at 0x34
};

//! @}

#endif
