#ifndef RP_KERNEL_EFFECT_MGR_H
#define RP_KERNEL_EFFECT_MGR_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPSingleton.h>

#include <egg/core.h>

//! @addtogroup rp_kernel
//! @{

// Forward declarations
class RPSysEffectCreator;

/**
 * @brief Effect manager
 */
class RPSysEffectMgr : public IRPSysHostIOSocket {
    RP_SINGLETON_DECL_EX(RPSysEffectMgr);

public:
    /**
     * @brief Effect draw scene ID
     */
    enum EDrawScene {
        cDrawScene_0,
        cDrawScene_1,
        cDrawScene_2,
        cDrawScene_3,

        cDrawScene_Cursor = 15,
        cDrawScene_Max = 16,
    };

    /**
     * @brief Effect creator type
     */
    enum ECreatorType {
        cCreatorType_Scene,  //!< Scene effects
        cCreatorType_Cursor, //!< Cursor effects
        cCreatorType_Static, //!< Static/common effects

        cCreatorType_Max
    };

    /**
     * @brief Effect update type
     */
    enum ECalcSetting {
        cCalcSetting_All,    //!< Update all effects
        cCalcSetting_Cursor, //!< Only update cursor effects
    };

    /**
     * @brief Effect memory settings
     */
    struct EffectArg {
        //! Heap to use for allocations
        EGG::Heap* pHeap; // at 0x0

        //! Effect object pool size
        int maxEffect; // at 0x4
        //! Emitter object pool size
        int maxEmitter; // at 0x8
        //! Particle manager object pool size
        int maxParticleManager; // at 0xC
        //! Particle object pool size
        int maxParticle; // at 0x10
    };

    /**
     * @brief Framebuffer texture information
     */
    struct EfbTexData {
        //! Texture format (GXTexFmt)
        u8 format; // at 0x0
        //! Texture width
        u16 width; // at 0x2
        //! Texture height
        u16 height; // at 0x4
    };

public:
    /**
     * @brief Attaches a new effect creator
     *
     * @param pCreator Effect creator
     * @param type Creator type
     */
    void setCreator(RPSysEffectCreator* pCreator, u32 type);

    /**
     * @brief Releases the specified effect creator
     *
     * @param pCreator Effect creator
     */
    void resetCreator(RPSysEffectCreator* pCreator);

    /**
     * @brief Kills all effects and particles
     */
    void stopAllEffect();

    /**
     * @brief Updates the state of effects
     *
     * @param setting Effect update type
     */
    void update(ECalcSetting setting);

    /**
     * @brief Applies a framebuffer capture texture to dummy_tex effects
     *
     * @param pTexture Framebuffer texture
     * @param data Framebuffer texture information
     */
    void setCaptureEfb(void* pTexture, const EfbTexData& data);

    /**
     * @brief Draws the specified set of effects
     *
     * @param viewMtx View matrix
     * @param drawScene Effect draw scene
     * @param type Effect creator type
     */
    void draw(const nw4r::math::MTX34& viewMtx, u32 drawScene, u32 type);

    /**
     * @brief Creates an instance of the specified effect
     *
     * @param pName Effect name
     * @param drawScene Effect draw scene
     * @param type Effect creator type
     */
    nw4r::ef::Effect* createEffect(const char* pName, u32 drawScene, u32 type);

    /**
     * @brief Creates a memory manager using the specified settings
     *
     * @param pArg Effect memory settings
     * @return Effect work memory size
     */
    u32 createMemoryManager(EffectArg* pArg);

    /**
     * @brief Loads the assets required by system Effect draw scenes
     */
    void LoadResource();

private:
    //! Effect creator set
    RPSysEffectCreator* mpEffectCreators[cCreatorType_Max]; // at 0x8
    //! Effect resource heap
    void* mpResourceHeap; // at 0x14
};

//! @}

#endif
