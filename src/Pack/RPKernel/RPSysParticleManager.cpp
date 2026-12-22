#include <Pack/RPKernel.h>

/**
 * @brief Constructor
 */
RPSysParticleManager::RPSysParticleManager() : mFlags(0) {
    Reset();
}

/**
 * @brief Destructor
 */
RPSysParticleManager::~RPSysParticleManager() {}

/**
 * @brief Prepares this particle manager for creation
 *
 * @param pParent Parent emitter
 * @param pResource Emitter resource data
 * @return Success
 */
bool RPSysParticleManager::Initialize(nw4r::ef::Emitter* pParent,
                                      nw4r::ef::EmitterResource* pResource) {
    bool success = nw4r::ef::ParticleManager::Initialize(pParent, pResource);

    Reset();
    return success;
}

/**
 * @brief Updates the particles' state and applies any parameter overrides
 */
void RPSysParticleManager::Calc() {
    nw4r::ef::ParticleManager::Calc();

    if (mFlags == 0) {
        return;
    }

    nw4r::ef::Particle* pPrev = NULL;

    RP_NW4R_LIST_FOREACH (nw4r::ef::Particle, it,
                          GetParticleList()->mActiveList) {
        nw4r::ef::ReferencedObject::LifeStatus status = it->GetLifeStatus();
        if (it->mTick != 1) {
            continue;
        }

        if (!(status == nw4r::ef::ReferencedObject::NW4R_EF_LS_ACTIVE ||
              status == nw4r::ef::ReferencedObject::NW4R_EF_LS_WAIT)) {
            continue;
        }

        if (mFlags & cFlag_DefaultParticleLife) {
            it->mLife = mDefaultParticleLife;
        }

        nw4r::ef::ParticleParameter* pParameter = it->GetParticleParameter();
        if (pParameter == NULL) {
            continue;
        }

        if (mFlags & cFlag_DefaultParticleSize) {
            pParameter->mSize = mDefaultParticleSize;
        }

        if (mFlags & cFlag_DefaultParticleRotate) {
            pParameter->mRotate = mDefaultParticleRotate;
        }

        pPrev = it;
    }
}

/**
 * @brief Sets the life of all active particles
 *
 * @param life New life
 */
void RPSysParticleManager::SetDefaultParticleLife(u16 life) {
    mFlags |= cFlag_DefaultParticleLife;
    mDefaultParticleLife = life;
}

/**
 * @brief Sets the size of all active particles
 *
 * @param size New size
 */
void RPSysParticleManager::SetDefaultParticleSize(nw4r::math::VEC2& size) {
    mFlags |= cFlag_DefaultParticleSize;
    mDefaultParticleSize.set(size.x, size.y);
}

/**
 * @brief Sets the rotation of all active particles
 *
 * @param rotate New rotation
 */
void RPSysParticleManager::SetDefaultParticleRotate(
    const nw4r::math::VEC3& rotate) {

    mFlags |= cFlag_DefaultParticleRotate;
    mDefaultParticleRotate = rotate;
}

/**
 * @brief Resets all parameter overrides
 */
void RPSysParticleManager::Reset() {
    mFlags = 0;

    mDefaultParticleLife = 0;

    mDefaultParticleSize.x = 1.0f;
    mDefaultParticleSize.y = 1.0f;

    mDefaultParticleRotate.x = 0.0f;
    mDefaultParticleRotate.y = 0.0f;
    mDefaultParticleRotate.z = 0.0f;
}
