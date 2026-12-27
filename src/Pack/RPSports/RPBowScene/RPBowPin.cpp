#include <Pack/RPSports/RPBowScene/RPBowPhysics.h>

/**
 * @brief Builds the pin transform from the current axes and position.
 */
inline void PinPhysicsBody::updateTransform() {
    transform = nw4r::math::MTX34(
        state.basisX.x, state.basisY.x, state.basisZ.x, state.position.x,
        state.basisX.y, state.basisY.y, state.basisZ.y, state.position.y,
        state.basisX.z, state.basisY.z, state.basisZ.z, state.position.z);
}

/**
 * @brief Stands a pin upright at its current position on the lane.
 */
void PinPhysicsBody::resetOrientation() {
    state.basisX = nw4r::math::VEC3(1.0f, 0.0f, 0.0f);
    state.basisY = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);
    state.basisZ = nw4r::math::VEC3(0.0f, 0.0f, 1.0f);
    state.position.y = homePosition.y + centerHeight;

    updateTransform();
}

/**
 * @brief Checks whether a pin has stopped moving.
 * @details A fallen pin needs one quiet sample. A standing pin needs 21
 * consecutive samples so a wobble can still turn into a fall.
 */
void PinPhysicsBody::updateRestState() {
    if (state.position.y < -0.2f && state.position.z < -193.1f) {
        settled = true;
        return;
    }

    f32 scale = 1.0f;
    if (state.basisY.y < 0.5f) {
        scale = 2.0f;
    }

    f32 moveLimit;
    f32 spinLimit;
    if (fallen) {
        moveLimit = 0.7f * (fallenMoveLimit * scale);
        spinLimit = 0.7f * (fallenSpinLimit * scale);
    } else {
        moveLimit = 0.2f * standingMoveLimit;
        spinLimit = 0.15f * standingSpinLimit;
    }

    nw4r::math::VEC3 delta = state.position - state.previousPosition;
    if (nw4r::math::VEC3Len(&delta) > moveLimit) {
        restCount = 0;
        settled = false;
        return;
    }

    if (nw4r::math::VEC3Len(&state.angularVelXY) > spinLimit ||
        nw4r::math::VEC3Len(&state.angularVelYZ) > spinLimit ||
        nw4r::math::VEC3Len(&state.angularVelZX) > spinLimit) {
        restCount = 0;
        settled = false;
        return;
    }

    if (++restCount > 20 || fallen) {
        settled = true;
    } else {
        settled = false;
    }
}

/**
 * @brief Caps the speed of one rotation axis.
 *
 * @param rSpin Angular velocity to limit
 * @param limitSq Squared speed limit
 */
inline void PinPhysicsBody::limitSpin(nw4r::math::VEC3& rSpin, f32 limitSq) {
    if (rSpin.x * rSpin.x + rSpin.y * rSpin.y > limitSq) {
        nw4r::math::VEC3Normalize(&rSpin, &rSpin);
        rSpin *= maxAngularSpeed;
    }
}

/**
 * @brief Keeps the pin's 3D sound sources at its current position.
 */
void PinPhysicsBody::updateSoundPosition() {
    pSound->set3DPosition(state.position);
}

/**
 * @brief Updates the collision shape and limits the pin's angular velocity.
 *
 * @param blend Interpolation factor between the two sets of radii
 */
void PinPhysicsBody::updateCollisionSpheres(f32 blend) {
    updateTransform();
    PhysicsBody::integrate();

    f32 offset = -centerHeight + pRadii[0];
    for (int i = 0; i < 8; i++) {
        nw4r::math::VEC3 previous = pinVecs[i].center;
        pinVecs[i].center = state.position + state.basisY * offset;
        pinVecs[i].radius = pRadii[i] + blend * (pAltRadii[i] - pRadii[i]);
        pinVecs[i].displacement = pinVecs[i].center - previous;
        offset += pSpacing[i];
    }

    if (enlargedFrames != 0) {
        enlargedFrames--;
        pinVecs[7].radius = 2.0f;
    }

    f32 limitSq = maxAngularSpeed * maxAngularSpeed;

    limitSpin(state.angularVelXY, limitSq);
    limitSpin(state.angularVelYZ, limitSq);
    limitSpin(state.angularVelZX, limitSq);

    if (unkCounter_0x2AC != 0) {
        unkCounter_0x2AC++;
    }
}

/**
 * @brief Retrieves one of the pin's eight collision spheres.
 *
 * @param index Sphere index
 * @param pCenter World-space center
 * @param pRadius Current radius
 * @param pDisplacement Change in center since the last update
 */
void PinPhysicsBody::getCollisionSphere(int index, nw4r::math::VEC3* pCenter,
                                        f32* pRadius,
                                        nw4r::math::VEC3* pDisplacement) {
    *pCenter = pinVecs[index].center;
    *pDisplacement = pinVecs[index].displacement;
    *pRadius = pinVecs[index].radius;
}

/**
 * @brief Returns the pin to its starting position on the deck.
 */
void PinPhysicsBody::reset() {
    PhysicsBody::reset();
    memset(pinVecs, 0, sizeof(pinVecs));

    state.position.x = homePosition.x;
    state.position.z = homePosition.z;
    state.position.y = homePosition.y + centerHeight;
    state.basisX = nw4r::math::VEC3(1.0f, 0.0f, 0.0f);
    state.basisY = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);
    state.basisZ = nw4r::math::VEC3(0.0f, 0.0f, 1.0f);

    updateTransform();

    fallen = false;
    field_0x264 = 0;
    flag_0x268 = false;
    flag_0x269 = false;
    field_0x26C = 0;
    field_0x270 = 0;
    field_0x274 = 0;
    field_0x278 = 0;
    flag_0x26A = false;
    fallenMoveLimit = 0.0f;
    fallenSpinLimit = 0.0f;
    flag_0x290 = false;
    mode = MODE_FREE;
    flag_0x29C = false;
    restCount = 0;
    settled = false;
    unkCounter_0x2AC = 0;
    enlargedFrames = 0;
}

/**
 * @brief Configures a pin using the lane's shared geometry tables.
 *
 * @param rHome Position on the deck
 * @param pinHeight Full pin height
 * @param centerY Height of the center of mass
 * @param pBase Default collision radii
 * @param pSteps Distances between consecutive sphere centers
 * @param pProfile Pin shape data
 * @param spinLimit Maximum angular speed
 * @param pAlternate Alternate collision radii
 */
void PinPhysicsBody::setGeometry(const nw4r::math::VEC3& rHome, f32 pinHeight,
                                 f32 centerY, const f32* pBase,
                                 const f32* pSteps, const f32* pProfile,
                                 f32 spinLimit, const f32* pAlternate) {
    homePosition = rHome;
    height = pinHeight;
    centerHeight = centerY;
    pShape = pProfile;
    pRadii = pBase;
    pSpacing = pSteps;
    maxAngularSpeed = spinLimit;
    pAltRadii = pAlternate;
}

PinPhysicsBody::PinPhysicsBody() : pSound(NULL), unkPtr_0x2A0(NULL) {}
