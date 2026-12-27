#include <Pack/RPSports/RPBowScene/RPBowWaitPlayer.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <math.h>

using namespace nw4r::math;

void fn_8034CFC4(NpcIdleState*, int, int);
NpcIdleStateSub* fn_8034C95C(NpcIdleState*);

static bool sDrawReflection;
static VEC3 sPositions[] = {
    VEC3(-4.5f, 0.0f, 53.0f),
    VEC3(-3.0f, -0.5f, 60.0f),
    VEC3(-0.7f, -1.0f, 70.0f),
    VEC3(6.0f, -1.0f, 72.0f)
};

RPBowWaitPlayer::~RPBowWaitPlayer() {}

void RPBowWaitPlayer::init(RPSysKokeshi* real, RPSysKokeshi* reflection, int idx) {
    mKokeshis[0] = real;
    mKokeshis[1] = reflection;
    index = idx;
}

void RPBowWaitPlayer::resetScene() {
    const f32 seats[4][2] = {
        {0.0f, 55.0f}, {0.0f, 61.0f}, {0.0f, 68.0f}, {-4.0f, 74.0f}
    };
    pos = VEC3(-seats[index][0], 0.0f, seats[index][1]);
    rot = VEC3(0.0f, 180.0f, 0.0f);
}

void RPBowWaitPlayer::hideActiveBowler() {
    f32 frame = RPUtlRandom::getF32() * mKokeshis[0]->GetBodyModel()->GetModelAnm()->GetNumFrame(RPGrpModelAnm::Anm_Chr, 0);
    for (int i = 0; i < 2; ++i) {
        mKokeshis[i]->GetBodyModel()->GetModelAnm()->Start(RPGrpModelAnm::Anm_Chr, 0, frame);
    }
    isVisible = false;
    fn_8034CFC4(&npcIdleState, 0, index);
    sDrawReflection = true;
}

void RPBowWaitPlayer::draw(void*) {
    NpcIdleStateSub* idle = fn_8034C95C(&npcIdleState);
    pos = sPositions[index] + idle->pos;
    f32 target = idle->targetRotation;
    f32 speed = idle->rotationSpeed;
    if (fabsf(target - rot.y) > fabsf(target + 360.0f - rot.y)) {
        target += 360.0f;
    }
    if (fabsf(target - rot.y) > fabsf(target - 360.0f - rot.y)) {
        target -= 360.0f;
    }
    rot.y += speed * (target - rot.y);

    MTX34 mtx, mtx2;
    MTX34Identity(&mtx);
    MTX34Trans(&mtx, &pos, &mtx);
    MTX34RotXYZDeg(&mtx2, rot.x, rot.y, rot.z);
    MTX34Mult(&mtx, &mtx, &mtx2);
    f32 one = 1.0f;
    VEC3 scale(0.7f, 0.7f, 0.7f);
    MTX34 mtx3 = mtx;
    mtx3._10 *= -1.0f;
    mtx3._11 *= -1.0f;
    mtx3._12 *= -1.0f;
    mtx3._13 *= -1.0f;

    for (int i = 0; i < 2; ++i) {
        nw4r::math::MTX34 leftHandMtx;
        nw4r::math::MTX34 rightHandMtx;
        nw4r::math::MTX34 headMtx;

        if (mKokeshis[i]->GetBodyModel()->GetScnObj() != NULL) {
            mKokeshis[i]->GetBodyModel()->GetScnObj()->SetMtx(
                nw4r::g3d::ScnObj::MTX_LOCAL, i == 0 ? &mtx : &mtx3);
        }
        mKokeshis[i]->GetBodyModel()->SetBaseScale(scale.x, scale.y, scale.z);
        mKokeshis[i]->GetBodyModel()->UpdateFrame();
        if (!isVisible) continue;
        mKokeshis[i]->GetBodyModel()->Calc();

        mKokeshis[i]->GetHeadJointMtx(reinterpret_cast<EGG::Matrix34f*>(&headMtx));
        mKokeshis[i]->GetLeftHandJointMtx(
            reinterpret_cast<EGG::Matrix34f*>(&leftHandMtx));
        mKokeshis[i]->GetRightHandJointMtx(
            reinterpret_cast<EGG::Matrix34f*>(&rightHandMtx));

        if (i != 0) {
            nw4r::math::MTX34 flipMtx(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, one, 0.0f,
                                      0.0f, 0.0f, 0.0f, one, 0.0f);
            nw4r::math::MTX34Mult(&headMtx, &headMtx, &flipMtx);
        }

        if (mKokeshis[i]->GetHeadModel()->GetScnObj() != NULL) {
            mKokeshis[i]->GetHeadModel()->GetScnObj()->SetMtx(
                nw4r::g3d::ScnObj::MTX_LOCAL, &headMtx);
        }
        mKokeshis[i]->GetHeadModel()->SetBaseScale(scale);
        mKokeshis[i]->GetHeadModel()->UpdateFrame();
        mKokeshis[i]->GetHeadModel()->Calc();

        if (mKokeshis[i]->GetLeftHandModel()->GetScnObj() != NULL) {
            mKokeshis[i]->GetLeftHandModel()->GetScnObj()->SetMtx(
                nw4r::g3d::ScnObj::MTX_LOCAL, &leftHandMtx);
        }
        mKokeshis[i]->GetLeftHandModel()->SetBaseScale(scale);
        mKokeshis[i]->GetLeftHandModel()->UpdateFrame();
        mKokeshis[i]->GetLeftHandModel()->Calc();

        if (mKokeshis[i]->GetRightHandModel()->GetScnObj() != NULL) {
            mKokeshis[i]->GetRightHandModel()->GetScnObj()->SetMtx(
                nw4r::g3d::ScnObj::MTX_LOCAL, &rightHandMtx);
        }
        mKokeshis[i]->GetRightHandModel()->SetBaseScale(scale);
        mKokeshis[i]->GetRightHandModel()->UpdateFrame();
        mKokeshis[i]->GetRightHandModel()->Calc();

        if (i == 1 && !sDrawReflection) {
            break;
        }

        mKokeshis[i]->GetBodyModel()->Entry();
        mKokeshis[i]->GetHeadModel()->Entry();
        mKokeshis[i]->GetLeftHandModel()->Entry();
        mKokeshis[i]->GetRightHandModel()->Entry();
    }
}

void RPBowWaitPlayer::update() {}
