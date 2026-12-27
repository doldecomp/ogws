#include <Pack/RPSports/RPBowScene/RPBowLane.h>
#include <Pack/RPSports/RPBowScene/RPBowPhysics.h>

/**
 * @brief Applies the lane settings to the ball and all pins.
 */
void RPBowLane::applyPhysicsSettings() {
    BowlingPhysicsData* pData = &gBowlingPhysicsData;
    throwContext.ballSettings.field_0x04 = pData->field_108;
    throwContext.ballSettings.field_0x08 = pData->field_10C;
    throwContext.ballSettings.radius = pData->ballRadius;
    throwContext.ballSettings.field_0x14 = pData->field_114;
    throwContext.ballSettings.field_0x18 = pData->field_118;
    throwContext.field_0x60 = pData->field_11C;
    throwContext.field_0x7C = pData->field_128;

    for (int i = 0; i < pinCount; i++) {
        pPinManager->pPinBodies[i]->setLinearDamping(pData->pinLinearDamping);
        pPinManager->pPinBodies[i]->setAngularDamping(pData->pinAngularDamping);
        pPinManager->pPinBodies[i]->setInteractionRadius(
            pData->pinInteractionRadius);
        pPinManager->pPinBodies[i]->setAngularResponseScale(
            pData->pinAngularResponseScale);
    }

    if (unkPtr_0x18 != NULL) {
        unkPtr_0x18->setBallSettings(throwContext.ballSettings);
    }
}

void UnknownField18::setBallSettings(const BallPhysicsSettings& rSettings) {
    ballSettings = rSettings;
}

BallPhysicsSettings&
BallPhysicsSettings::operator=(const BallPhysicsSettings& rOther) {
    field_0x00 = rOther.field_0x00;
    field_0x04 = rOther.field_0x04;
    field_0x08 = rOther.field_0x08;
    radius = rOther.radius;
    field_0x10 = rOther.field_0x10;
    field_0x14 = rOther.field_0x14;
    field_0x18 = rOther.field_0x18;
    field_0x1C = rOther.field_0x1C;
    return *this;
}

void PhysicsBody::setAngularResponseScale(f32 value) {
    state.angularResponseScale = value;
}

void PhysicsBody::setInteractionRadius(f32 value) {
    state.interactionRadius = value;
}

void PhysicsBody::setAngularDamping(f32 value) {
    state.angularDamping = value;
}

void PhysicsBody::setLinearDamping(f32 value) {
    state.linearDamping = value;
}
