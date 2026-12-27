#ifndef RP_GRAPHICS_MODEL_MANAGER_H
#define RP_GRAPHICS_MODEL_MANAGER_H
#include <Pack/types_pack.h>

//! @addtogroup rp_graphics
//! @{

// Forward declarations
class RPGrpDrawPathManager;
class RPGrpModelResManager;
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
    void BecomeCurrent();
    void Destruct();
    void PreCalculate();
    void DrawFinish();
    void CalcBackground();
    void PostCalculate();
    void CalculateInPause();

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
    char unk24[8];
    bool mSkipCalculation; // at 0x2C
};

//! @}

#endif
