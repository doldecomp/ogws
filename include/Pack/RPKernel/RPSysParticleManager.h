#ifndef RP_KERNEL_PARTICLE_MANAGER_H
#define RP_KERNEL_PARTICLE_MANAGER_H
#include <Pack/types_pack.h>

#include <egg/math.h>

#include <nw4r/ef.h>
#include <nw4r/math.h>

//! @addtogroup rp_kernel
//! @{

/**
 * @brief Particle manager
 */
class RPSysParticleManager : public nw4r::ef::ParticleManager {
public:
    /**
     * @brief Constructor
     */
    RPSysParticleManager();

    /**
     * @brief Destructor
     */
    virtual ~RPSysParticleManager(); // at 0x20

    /**
     * @brief Prepares this particle manager for creation
     *
     * @param pParent Parent emitter
     * @param pResource Emitter resource data
     * @return Success
     */
    virtual bool
    Initialize(nw4r::ef::Emitter* pParent,
               nw4r::ef::EmitterResource* pResource) override; // at 0x10

    /**
     * @brief Updates the particles' state and applies any parameter overrides
     */
    virtual void Calc() override; // at 0x18

    /**
     * @brief Sets the life of all active particles
     *
     * @param life New life
     */
    virtual void SetDefaultParticleLife(u16 life); // at 0x24

    /**
     * @brief Sets the size of all active particles
     *
     * @param size New size
     */
    virtual void SetDefaultParticleSize(nw4r::math::VEC2& size); // at 0x28

    /**
     * @brief Sets the rotation of all active particles
     *
     * @param rotate New rotation
     */
    virtual void
    SetDefaultParticleRotate(const nw4r::math::VEC3& rotate); // at 0x2C

private:
    /**
     * @brief Parameter override flags
     */
    enum {
        //! Default particle life is set
        cFlag_DefaultParticleLife = 1 << 0,

        //! Default particle size is set
        cFlag_DefaultParticleSize = 1 << 1,

        //! Default particle rotation is set
        cFlag_DefaultParticleRotate = 1 << 2,
    };

private:
    /**
     * @brief Resets all parameter overrides
     */
    virtual void Reset(); // at 0x30

private:
    //! Which parameters are overridden
    u32 mFlags; // at 0xBC

    //! Default particle life
    u16 mDefaultParticleLife; // at 0xC0
    //! Default particle size
    EGG::Vector2f mDefaultParticleSize; // at 0xC4
    //! Default particle rotation
    EGG::Vector3f mDefaultParticleRotate; // at 0xCC
};

//! @}

#endif
