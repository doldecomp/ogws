#include <Pack/RPSports/RPBowScene/RPBowPhysics.h>

#include <math.h>

static inline void accumulateComponent(f32& rMin, f32& rMax, f32 amount) {
    if (amount < rMin) {
        rMin = amount;
    } else if (amount > rMax) {
        rMax = amount;
    }
}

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
    accumulateComponent(rMin.x, rMax.x, rDelta.x);
    accumulateComponent(rMin.y, rMax.y, rDelta.y);
    accumulateComponent(rMin.z, rMax.z, rDelta.z);
}

/**
 * @brief Splits a contact impulse into translation and rotation.
 *
 * @param rPoint World position of the contact
 * @param rImpulse Applied impulse
 * @param linear Whether to apply the translational component
 * @param angular Whether to apply the rotational component
 * @param response Angular response override, or a negative value for the body's
 * setting
 */
void PhysicsBody::applyImpulse(const nw4r::math::VEC3& rPoint,
                               const nw4r::math::VEC3& rImpulse, bool linear,
                               bool angular, f32 response) {
    f32 invRadius = 1.0f / state.interactionRadius;
    f32 scale = state.angularResponseScale;
    f32 angularFactor = 3.17f;
    nw4r::math::VEC3 arm;
    nw4r::math::VEC3 delta;
    nw4r::math::VEC3 position = state.position;
    if (response >= 0.0f) {
        scale = response;
    }

    f32 magnitude = sqrt(nw4r::math::VEC3Dot(&rImpulse, &rImpulse));
    if (magnitude <= 0.00001f) {
        return;
    }

    f32 invLength = 1.0f / magnitude;
    delta = rImpulse * invLength;
    arm = rPoint - position;
    f32 armSq = nw4r::math::VEC3Dot(&arm, &arm);
    f32 projection = nw4r::math::VEC3Dot(&delta, &arm);
    // Squared distance from the center to the line of the impulse.
    f32 distanceSq = armSq - projection * projection;
    f32 distance;
    if (distanceSq < 0.000001f) {
        distance = 0.0f;
    } else {
        distance = sqrt(distanceSq);
    }

    if (distance == 0.0f) {
        if (linear) {
            accumulateVelocity(rImpulse);
        }
        return;
    }

    // Contacts beyond the interaction radius contribute only to rotation.
    f32 share = 1.0f - distance * invRadius;
    if (share > 0.0f) {
        if (share > 1.0f) {
            share = 1.0f;
        }
        delta = rImpulse * share;
        if (linear) {
            accumulateVelocity(delta);
        }
    }

    if (angular) {
        f32 length = sqrt(armSq);
        arm *= 1.0f / length;
        f32 radial = nw4r::math::VEC3Dot(&arm, &rImpulse);
        invRadius *= scale;
        delta = (rImpulse - arm * radial) * invRadius * angularFactor;
        accumulateRotation(arm, delta);
    }
}

static inline void rotationDelta(nw4r::math::VEC3& rDelta,
                                 const nw4r::math::VEC3& rAxis,
                                 const nw4r::math::VEC3& rX,
                                 const nw4r::math::VEC3& rY,
                                 const nw4r::math::VEC3& rZ) {
    rDelta.x = rX.x * rAxis.x + rY.x * rAxis.y + rZ.x * rAxis.z - rAxis.x;
    rDelta.y = rX.y * rAxis.x + rY.y * rAxis.y + rZ.y * rAxis.z - rAxis.y;
    rDelta.z = rX.z * rAxis.x + rY.z * rAxis.y + rZ.z * rAxis.z - rAxis.z;
}

static inline f32 dot(const nw4r::math::VEC3& a, const nw4r::math::VEC3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

/**
 * @brief Projects the turn at a contact onto the body's local axes.
 *
 * @param rArm Unit vector from the center to the contact
 * @param rDelta Tangential displacement
 */
void PhysicsBody::accumulateRotation(const nw4r::math::VEC3& rArm,
                                     const nw4r::math::VEC3& rDelta) {
    PhysicsBodyState& body = state;
    nw4r::math::VEC3& x = body.basisX;
    nw4r::math::VEC3& y = body.basisY;
    nw4r::math::VEC3& z = body.basisZ;

    nw4r::math::VEC3 colX(1.0f, 0.0f, 0.0f);
    nw4r::math::VEC3 colY(0.0f, 1.0f, 0.0f);
    nw4r::math::VEC3 colZ(0.0f, 0.0f, 1.0f);
    buildContactRotation(colX, colY, colZ, rArm, rDelta);

    nw4r::math::VEC3 delta;
    f32 inv;
    f32 amount;

    rotationDelta(delta, x, colX, colY, colZ);
    inv = 1.0f / (1.0f + delta.x * state.basisX.x + delta.y * state.basisX.y +
                  delta.z * state.basisX.z);
    amount = inv * dot(delta, y);
    accumulateComponent(state.minAngularDeltaXY.x, state.maxAngularDeltaXY.x,
                        amount);
    amount = inv * dot(delta, z);
    accumulateComponent(state.minAngularDeltaXY.y, state.maxAngularDeltaXY.y,
                        amount);

    rotationDelta(delta, y, colX, colY, colZ);
    inv = 1.0f / (1.0f + delta.x * state.basisY.x + delta.y * state.basisY.y +
                  delta.z * state.basisY.z);
    amount = inv * dot(delta, z);
    accumulateComponent(state.minAngularDeltaYZ.x, state.maxAngularDeltaYZ.x,
                        amount);
    amount = inv * dot(delta, x);
    accumulateComponent(state.minAngularDeltaYZ.y, state.maxAngularDeltaYZ.y,
                        amount);

    rotationDelta(delta, z, colX, colY, colZ);
    inv = 1.0f / (1.0f + delta.x * state.basisZ.x + delta.y * state.basisZ.y +
                  delta.z * state.basisZ.z);
    amount = inv * dot(delta, x);
    accumulateComponent(state.minAngularDeltaZX.x, state.maxAngularDeltaZX.x,
                        amount);
    amount = inv * dot(delta, y);
    accumulateComponent(state.minAngularDeltaZX.y, state.maxAngularDeltaZX.y,
                        amount);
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
 * @brief Corrects drift in the local axes after a rotation step.
 */
void PhysicsBody::orthonormalize() {
    f32 limit = 2.8f;
    f32 sum;
    do {
        nw4r::math::VEC3Normalize(&state.basisX, &state.basisX);
        nw4r::math::VEC3Normalize(&state.basisY, &state.basisY);
        nw4r::math::VEC3Normalize(&state.basisZ, &state.basisZ);

        nw4r::math::VEC3 crossX;
        crossX.x =
            state.basisY.y * state.basisZ.z - state.basisY.z * state.basisZ.y;
        crossX.y =
            state.basisY.z * state.basisZ.x - state.basisY.x * state.basisZ.z;
        crossX.z =
            state.basisY.x * state.basisZ.y - state.basisY.y * state.basisZ.x;

        nw4r::math::VEC3 crossY;
        crossY.x =
            state.basisZ.y * state.basisX.z - state.basisZ.z * state.basisX.y;
        crossY.y =
            state.basisZ.z * state.basisX.x - state.basisZ.x * state.basisX.z;
        crossY.z =
            state.basisZ.x * state.basisX.y - state.basisZ.y * state.basisX.x;

        nw4r::math::VEC3 crossZ;
        crossZ.x =
            state.basisX.y * state.basisY.z - state.basisX.z * state.basisY.y;
        crossZ.y =
            state.basisX.z * state.basisY.x - state.basisX.x * state.basisY.z;
        crossZ.z =
            state.basisX.x * state.basisY.y - state.basisX.y * state.basisY.x;

        f32 lengthX = sqrtf(crossX.x * crossX.x + crossX.y * crossX.y +
                            crossX.z * crossX.z);
        f32 invX = 1.0f / lengthX;
        state.basisX.x = 0.5f * (state.basisX.x + invX * crossX.x);
        state.basisX.y = 0.5f * (state.basisX.y + invX * crossX.y);
        state.basisX.z = 0.5f * (state.basisX.z + invX * crossX.z);
        sum = lengthX;

        f32 lengthY = sqrtf(crossY.x * crossY.x + crossY.y * crossY.y +
                            crossY.z * crossY.z);
        f32 invY = 1.0f / lengthY;
        state.basisY.x = 0.5f * (state.basisY.x + invY * crossY.x);
        state.basisY.y = 0.5f * (state.basisY.y + invY * crossY.y);
        state.basisY.z = 0.5f * (state.basisY.z + invY * crossY.z);
        sum += lengthY;

        f32 lengthZ = sqrtf(crossZ.x * crossZ.x + crossZ.y * crossZ.y +
                            crossZ.z * crossZ.z);
        f32 invZ = 1.0f / lengthZ;
        state.basisZ.x = 0.5f * (state.basisZ.x + invZ * crossZ.x);
        state.basisZ.y = 0.5f * (state.basisZ.y + invZ * crossZ.y);
        state.basisZ.z = 0.5f * (state.basisZ.z + invZ * crossZ.z);
        sum += lengthZ;
    } while (sum < limit);
}

/**
 * @brief Advances the body one step and clears the contact accumulators.
 */
void PhysicsBody::integrate() {
    PhysicsBodyState& body = state;
    body.previousPosition = body.position;
    body.position += body.linearVelocity;

    // Each axis uses the axes already updated in this step.
    body.basisX +=
        body.basisY * body.angularVelXY.x + body.basisZ * body.angularVelXY.y;
    body.basisY +=
        body.basisZ * body.angularVelYZ.x + body.basisX * body.angularVelYZ.y;
    body.basisZ +=
        body.basisX * body.angularVelZX.x + body.basisY * body.angularVelZX.y;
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
