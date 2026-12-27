#include <Pack/RPSports/RPBowScene/RPBowNpcIdleState.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <math.h>
#include <string.h>

struct BowIdleParams {
    u32 turnChance;
    f32 turnRange;
    f32 turnSpeed;
    u32 bounceChance;
    u32 lookChance;
    int minBounces;
    u32 extraBounces;
    f32 gravity;
    f32 bounceSpeed;
    u32 lookTurnChance;
    f32 lookRange;
    f32 lookSpeed;
    u32 lookDuration;
    f32 jumpGravity;
    f32 jumpSpeed;
    f32 spinStep;
    f32 spinSpeed;
};

static BowIdleParams sParams;
u32 lbl_804BF9F0;
u32 lbl_804BF9F4;

void InitBowIdleParams() {
    sParams.turnChance = 120;
    sParams.turnRange = 100.0f;
    sParams.turnSpeed = 0.01f;
    sParams.bounceChance = 1300;
    sParams.lookChance = 500;
    sParams.minBounces = 2;
    sParams.extraBounces = 5;
    sParams.gravity = -0.04f;
    sParams.bounceSpeed = 0.3f;
    sParams.lookTurnChance = 30;
    sParams.lookRange = 100.0f;
    sParams.lookSpeed = 0.1f;
    sParams.lookDuration = 300;
    sParams.jumpGravity = -0.06f;
    sParams.jumpSpeed = 0.8f;
    sParams.spinStep = 0.04f;
    sParams.spinSpeed = 1.0f;
}

void fn_8034CFC4(NpcIdleState* state, int group, int index) {
    state->unk_0x04 = group;
    state->unk_0x08 = index;
    memset(&state->sub, 0, sizeof(state->sub));
    state->sub.targetRotation = 180.0f + 80.0f * RPUtlRandom::getF32() - 40.0f;
    state->sub.rotationSpeed = 0.01f;
    state->sub.idleState = 0;
    state->sub.frameCounter = -1;
    lbl_804BF9F0 = 0;
    lbl_804BF9F4 = 0;
}

NpcIdleStateSub* fn_8034C95C(NpcIdleState* state) {
    BowIdleParams* params = &sParams;
    int event = 0;
    if (state->sub.unk_0x8 != int(lbl_804BF9F4)) {
        event = lbl_804BF9F0;
        state->sub.unk_0x8 = lbl_804BF9F4;
    }
    if (state->sub.frameCounter < 0) {
        state->sub.frameCounter = 0;
    }

    switch (state->sub.idleState) {
    case 0:
        if (RPUtlRandom::getU32(params->turnChance) == 0) {
            state->sub.targetRotation = 180.0f + params->turnRange * RPUtlRandom::getF32() -
                                  0.5f * params->turnRange;
        }
        state->sub.rotationSpeed = params->turnSpeed;
        if (RPUtlRandom::getU32(params->bounceChance) == 0) {
            state->sub.idleState = 1;
            state->sub.frameCounter = -1;
        }
        if (RPUtlRandom::getU32(params->lookChance) == 0 || state->sub.field_0x2C) {
            state->sub.field_0x2C = false;
            state->sub.idleState = 2;
            state->sub.frameCounter = -1;
        }
        if (event == 1) {
            state->sub.idleState = 3;
            state->sub.frameCounter = -1;
        }
        break;
    case 1:
        if (state->sub.frameCounter == 0) {
            state->sub.bouncesRemaining = params->minBounces + RPUtlRandom::getU32(params->extraBounces);
            state->sub.bounceVelocity = params->bounceSpeed;
        }
        state->sub.bounceVelocity += params->gravity;
        state->sub.pos.y += state->sub.bounceVelocity;
        if (state->sub.pos.y < 0.0f) {
            state->sub.pos.y = 0.0f;
            if (--state->sub.bouncesRemaining <= 0) {
                state->sub.idleState = 0;
                state->sub.frameCounter = -1;
            }
            state->sub.bounceVelocity = params->bounceSpeed;
        }
        break;
    case 2:
        if (state->sub.frameCounter == 0) {
            state->sub.unk_countdown_0x28 = RPUtlRandom::getU32(params->lookDuration);
        }
        if (RPUtlRandom::getU32(params->lookTurnChance) == 0) {
            state->sub.targetRotation = 180.0f + params->lookRange * RPUtlRandom::getF32() -
                                  0.5f * params->lookRange;
        }
        state->sub.rotationSpeed = params->lookSpeed;
        if (--state->sub.unk_countdown_0x28 < 0) {
            state->sub.idleState = 0;
            state->sub.frameCounter = -1;
        }
        if (event == 1) {
            state->sub.idleState = 3;
            state->sub.frameCounter = -1;
        }
        break;
    case 3:
        if (state->sub.frameCounter == 0) {
            state->sub.field_0x30 = params->jumpSpeed +
                              0.2f * (params->jumpSpeed * RPUtlRandom::getF32());
            state->sub.field_0x34 = 0.0f;
            if (RPUtlRandom::getU32(2) == 0) {
                state->sub.field_0x38 = true;
            } else {
                state->sub.field_0x38 = false;
            }
        }
        state->sub.field_0x34 += params->spinStep;
        if (state->sub.field_0x34 > 1.0f) state->sub.field_0x34 = 1.0f;
        f32 angle = 3.14159f * state->sub.field_0x34;
        f32 turn = f32(sin(0.5f * angle));
        state->sub.targetRotation = 180.0f + 2.0f * (360.0f * turn);
        if (state->sub.field_0x34 > 0.99f) state->sub.targetRotation = 180.0f;
        if (state->sub.field_0x38) state->sub.targetRotation = 360.0f - state->sub.targetRotation;
        state->sub.rotationSpeed = params->spinSpeed;
        state->sub.field_0x30 += params->jumpGravity;
        state->sub.pos.y += state->sub.field_0x30;
        if (state->sub.pos.y < 0.0f) {
            state->sub.pos.y = 0.0f;
            state->sub.idleState = 0;
            state->sub.frameCounter = -1;
        }
        break;
    }
    ++state->sub.frameCounter;
    return &state->sub;
}
