#include <Pack/RPSports/RPBowScene/RPBowLane.h>
#include <Pack/RPSports/RPBowScene/RPBowPhysics.h>

/**
 * @brief Pushes overlapping pin spheres away from the ball.
 * @details The throw and matrix arguments are unused in this lane
 * implementation.
 *
 * @param pPin Pin being tested
 * @param pData Lane physics settings
 */
void RPBowLane::resolveBallOverlap(PinPhysicsBody* pPin,
                                   BowlingPhysicsData* pData, ThrowContext*,
                                   const nw4r::math::MTX34*,
                                   const nw4r::math::MTX34*,
                                   const nw4r::math::MTX34*) {
    for (int i = 0; i < 8; i++) {
        nw4r::math::VEC3 center;
        nw4r::math::VEC3 displacement;
        f32 radius;
        pPin->getCollisionSphere(i, &center, &radius, &displacement);
        nw4r::math::VEC3 delta = center - *unkPtr_0x18->vfunc_0x34();
        f32 distance = nw4r::math::VEC3Len(&delta);
        f32 ballRadius = gBowlingPhysicsData.ballRadius;
        if (distance < radius + ballRadius) {
            f32 overlap = radius + ballRadius - distance;
            nw4r::math::VEC3 normal = delta * (1.0f / distance);
            pPin->applyImpulse(center - normal * radius,
                               normal * overlap * pData->overlapResponse, true,
                               true, -1.0f);
        }
    }
}

/**
 * @brief Tests whether a pin has tipped, left the lane or dropped below the
 * deck.
 *
 * @param pPin Pin being tested
 * @param pData Lane physics settings
 * @param rTransform Current world transform of the pin
 * @return Whether to count the pin as down
 */
bool RPBowLane::isPinDown(PinPhysicsBody* pPin, const BowlingPhysicsData* pData,
                          const nw4r::math::MTX34& rTransform) {
    // The original computes this horizontal offset but leaves it unused.
    nw4r::math::VEC3 delta = pPin->state.position - pPin->homePosition;
    delta.y = 0.0f;

    if (rTransform._11 < 0.5f ||
        std::fabs(pPin->state.position.x - laneXOffset) >
            0.5f * pData->laneWidth) {
        return true;
    }
    return pPin->state.position.y -
               (pData->pinCenterHeight + pPin->homePosition.y) <
           -0.5f;
}

/**
 * @brief Stands a pin upright at the given position.
 *
 * @param pPin Pin held by the pinsetter
 * @param pos Position above its spot on the deck
 */
static inline void placePin(PinPhysicsBody* pPin, nw4r::math::VEC3 pos) {
    pPin->state.position = pos;
    pPin->state.basisX = nw4r::math::VEC3(1.0f, 0.0f, 0.0f);
    pPin->state.basisY = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);
    pPin->state.basisZ = nw4r::math::VEC3(0.0f, 0.0f, 1.0f);
}

/**
 * @brief Applies gravity or moves a pin in the pinsetter.
 *
 * @param pPin Pin being simulated
 * @param pData Lane physics settings
 */
void RPBowLane::updatePinHeight(PinPhysicsBody* pPin,
                                const BowlingPhysicsData* pData) {
    f32 gravity;
    if ((flag_0x2078 && field_0x2028 == 0) || pPin->fallen) {
        gravity = -0.004f;
    } else if ((pinStatus.pinBits[0] & 0x3FF) == 0x240) {
        // Only the 7 and 10 pins are standing.
        gravity = -0.004f;
    } else {
        gravity = pData->pinGravity;
    }

    switch (pPin->mode) {
    case PinPhysicsBody::MODE_FREE: {
        nw4r::math::VEC3 fall(0.0f, gravity, 0.0f);
        pPin->accumulateVelocity(fall);
        break;
    }
    case PinPhysicsBody::MODE_LIFT: {
        nw4r::math::VEC3 up(0.0f, 0.05f, 0.0f);
        pPin->accumulatePosition(up);
        if (pPin->state.position.y > 8.0f) {
            placePin(pPin, nw4r::math::VEC3(pPin->homePosition.x, 8.0f,
                                            pPin->homePosition.z));
        }
        break;
    }
    case PinPhysicsBody::MODE_HOLD:
        break;
    case PinPhysicsBody::MODE_LOWER: {
        f32 dy = pData->pinCenterHeight - pPin->state.position.y;
        if (dy < -0.05f) {
            dy = -0.05f;
        }
        pPin->accumulatePosition(nw4r::math::VEC3(0.0f, dy, 0.0f));
        break;
    }
    }
}
