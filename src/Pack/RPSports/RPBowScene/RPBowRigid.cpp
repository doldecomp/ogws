#include <Pack/RPSports/RPBowScene/RPBowPhysics.h>

/**
 * @brief Retains the largest correction in each direction on each axis.
 *
 * @param rMin Lower bounds
 * @param rMax Upper bounds
 * @param rDelta Correction for the current contact
 */
static inline void accumulateDelta(nw4r::math::VEC3& rMin,
                                   nw4r::math::VEC3& rMax,
                                   const nw4r::math::VEC3& rDelta) {
    if (rDelta.x < rMin.x) {
        rMin.x = rDelta.x;
    } else if (rDelta.x > rMax.x) {
        rMax.x = rDelta.x;
    }
    if (rDelta.y < rMin.y) {
        rMin.y = rDelta.y;
    } else if (rDelta.y > rMax.y) {
        rMax.y = rDelta.y;
    }
    if (rDelta.z < rMin.z) {
        rMin.z = rDelta.z;
    } else if (rDelta.z > rMax.z) {
        rMax.z = rDelta.z;
    }
}

/**
 * @brief Records a velocity correction for this step.
 *
 * @param rDelta Correction from one contact
 */
void PhysicsBody::accumulateVelocity(const nw4r::math::VEC3& rDelta) {
    accumulateDelta(state.minVelocityDelta, state.maxVelocityDelta, rDelta);
}

/**
 * @brief Records a position correction for this step.
 *
 * @param rDelta Correction from one contact
 */
void PhysicsBody::accumulatePosition(const nw4r::math::VEC3& rDelta) {
    accumulateDelta(state.minPositionDelta, state.maxPositionDelta, rDelta);
}

/**
 * @brief Applies damping and the extrema accumulated across all contacts.
 */
void PhysicsBody::applyDeltas() {
    state.position += state.minPositionDelta + state.maxPositionDelta;
    state.linearVelocity *= state.linearDamping;
    state.linearVelocity += state.minVelocityDelta + state.maxVelocityDelta;
    state.angularVelXY *= state.angularDamping;
    state.angularVelYZ *= state.angularDamping;
    state.angularVelZX *= state.angularDamping;

    state.angularVelXY.x +=
        state.minAngularDeltaXY.x + state.maxAngularDeltaXY.x;
    state.angularVelXY.y +=
        state.minAngularDeltaXY.y + state.maxAngularDeltaXY.y;
    state.angularVelYZ.x +=
        state.minAngularDeltaYZ.x + state.maxAngularDeltaYZ.x;
    state.angularVelYZ.y +=
        state.minAngularDeltaYZ.y + state.maxAngularDeltaYZ.y;
    state.angularVelZX.x +=
        state.minAngularDeltaZX.x + state.maxAngularDeltaZX.x;
    state.angularVelZX.y +=
        state.minAngularDeltaZX.y + state.maxAngularDeltaZX.y;
}

/**
 * @brief Advances the body one step and clears the contact accumulators.
 */
void PhysicsBody::integrate() {
    state.previousPosition = state.position;
    state.position += state.linearVelocity;

    // Each axis uses the axes already updated in this step.
    state.basisX += state.basisY * state.angularVelXY.x +
                    state.basisZ * state.angularVelXY.y;
    state.basisY += state.basisZ * state.angularVelYZ.x +
                    state.basisX * state.angularVelYZ.y;
    state.basisZ += state.basisX * state.angularVelZX.x +
                    state.basisY * state.angularVelZX.y;
    orthonormalize();

    state.minPositionDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    state.maxPositionDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    state.minVelocityDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    state.maxVelocityDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    state.minAngularDeltaXY = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    state.maxAngularDeltaXY = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    state.minAngularDeltaYZ = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    state.maxAngularDeltaYZ = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    state.minAngularDeltaZX = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    state.maxAngularDeltaZX = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
}

/**
 * @brief Initializes the dynamics and local axes of a rigid body.
 *
 * @param radius Interaction radius
 * @param response Angular response scale
 * @param linearDamping Linear velocity multiplier
 * @param angularDamping Angular velocity multiplier
 */
void PhysicsBody::initialize(f32 radius, f32 response, f32 linearDamping,
                             f32 angularDamping) {
    PhysicsBodyState* pState = &state;
    memset(pState, 0, sizeof(*pState));
    pState->linearDamping = linearDamping;
    pState->angularDamping = angularDamping;
    pState->interactionRadius = radius;
    pState->angularResponseScale = response;
    pState->basisX = nw4r::math::VEC3(1.0f, 0.0f, 0.0f);
    pState->basisY = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);
    pState->basisZ = nw4r::math::VEC3(0.0f, 0.0f, 1.0f);
    flags = 0;
}
