#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPBsbScene/RPBsbSound3DActor.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTrainingBall.h>
using nw4r::math::MTX34;
using nw4r::math::VEC3;
typedef RPBsbTrainingBallData BallData;
typedef RPBsbTrainingBall Ball;
extern "C" {
void fn_801BEB18(MTX34*);
f32 fn_801BEB1C(f32);
void fn_801BEAF4(MTX34*, const VEC3*, f32);
void fn_802544BC(BallData*, f32);
f32 lbl_804BDE94 = -0.01f, lbl_804BDE98 = -0.025f, lbl_804BDE9C = 5.0f,
    lbl_804BDEA0 = 1000000.0f;
}
void BallData::Reset() {
    fn_801BEB18(&transform);
    gravity.set(0.0f, lbl_804BDE94, 0.0f);
    velocity.x = velocity.y = velocity.z = 0;
    spin.x = spin.y = spin.z = 0;
    field84.x = field84.y = field84.z = 0;
    field90.x = field90.y = field90.z = 0;
    field9C.x = field9C.y = field9C.z = 0;
    contact = false;
    landed = false;
    hit = false;
    inPlay = false;
    held = false;
    flagA9 = false;
    distance = 0;
    time = -1;
    slowTime = 0;
    slowRate = 0;
    owner = -1;
}
extern "C" bool fn_80254B08(BallData* data, int player) {
    if (player == data->owner)
        return data->held;
    return false;
}
extern "C" void fn_80254AEC(BallData* data, const VEC3* pos) {
    const VEC3& tmp = *pos;
    data->transform._03 = tmp.x;
    data->transform._13 = tmp.y;
    data->transform._23 = tmp.z;
}
extern "C" VEC3 fn_80254AD0(BallData* data) DECOMP_DONT_INLINE;
extern "C" VEC3 fn_80254AD0(BallData* data) {
    VEC3 p;
    p.x = data->transform._03;
    p.y = data->transform._13;
    p.z = data->transform._23;
    return p;
}
void BallData::MarkHit() {
    hit = true;
    inPlay = true;
    gravity.set(0.0f, lbl_804BDE98, 0.0f);
}
static inline f32 Strength(BallData* data) {
    f32 value = PSVECMag(data->velocity) / lbl_804BDE9C;
    if (value > 1.0f)
        value = 1.0f;
    else if (value < 0.0f)
        value = 0.0f;
    return value;
}
extern "C" f32 fn_80254A5C(BallData* data) {
    return Strength(data);
}
void BallData::Update(f32 step) {
    hit = false;
    if (slowTime > 0.0f) {
        slowTime -= step;
        step *= slowRate;
    }
    if (!held)
        fn_802544BC(this, step);
    f32 value = distance + step;
    f32 limit = lbl_804BDEA0;
    distance = value;
    if (distance > limit)
        distance = limit;
}
extern "C" VEC3 fn_801BF3E8(const VEC3*, const VEC3*);
extern "C" VEC3 fn_801BF1CC(const VEC3*, const VEC3*);
void BallData::SetSpin(const VEC3& normal, f32 scale) {
    EGG::Vector3f v;
    v = velocity;
    EGG::Vector3f delta;
    delta = fn_801BF3E8(&velocity, &normal);
    delta = fn_801BF1CC(&v, &delta);
    EGG::Vector3f axis;
    axis = normal;
    PSVECNormalize(axis, axis);
    PSVECCrossProduct(axis, delta, spin);
    spin.x *= scale;
    spin.y *= scale;
    spin.z *= scale;
}
extern "C" void fn_80253DBC(Ball* ball, int force) DECOMP_DONT_INLINE;
void Ball::Reset() {
    fn_80253DBC(this, 0);
    data->Reset();
    if (glow)
        glow->forceKill();
    if (trail)
        trail->forceKill();
    lifetime = -1.0f;
    unkC = true;
    flagE = false;
    unk90 = -1;
}
void Ball::Activate() {
    if (!active) {
        active = true;
        if (ballEffect)
            ballEffect->create();
        if (glow)
            glow->create();
    }
}
extern "C" void fn_80253DBC(Ball* ball, int force) {
    if (ball->active) {
        ball->active = false;
        if (ball->ballEffect) {
            if (force)
                ball->ballEffect->forceKill();
            else
                ball->ballEffect->fade();
        }
        if (ball->glow) {
            if (force)
                ball->glow->forceKill();
            else
                ball->glow->fade();
        }
        if (ball->trail) {
            if (force)
                ball->trail->forceKill();
            else
                ball->trail->fade();
        }
    }
}
void Ball::ApplyPitch(const RPBsbPitchResult& result) {
    BallData* d = data;
    d->velocity = result.a;
    d->spin = result.b;
    d->field84 = result.c;
    d->field90 = result.d;
    d->field9C = result.e;
    d->time = result.time;
}
void Ball::RandomizeRotation() {
    f32 x = fn_801BEB1C(100) - 50;
    f32 y = fn_801BEB1C(100) - 50;
    f32 z = fn_801BEB1C(100) - 50;
    VEC3 axis(x, y, z);
    PSVECNormalize(reinterpret_cast<const Vec*>(&axis),
                   reinterpret_cast<Vec*>(&axis));
    f32 angle = fn_801BEB1C(6.2831853f);
    MTX34 rot;
    fn_801BEB18(&rot);
    fn_801BEAF4(&rot, &axis, angle);
    BallData* d = data;
    d->transform._00 = rot._00;
    d->transform._01 = rot._01;
    d->transform._02 = rot._02;
    d->transform._03 = rot._03;
    d->transform._10 = rot._10;
    d->transform._11 = rot._11;
    d->transform._12 = rot._12;
    d->transform._13 = rot._13;
    d->transform._20 = rot._20;
    d->transform._21 = rot._21;
    d->transform._22 = rot._22;
    d->transform._23 = rot._23;
    d->previous._00 = rot._00;
    d->previous._01 = rot._01;
    d->previous._02 = rot._02;
    d->previous._03 = rot._03;
    d->previous._10 = rot._10;
    d->previous._11 = rot._11;
    d->previous._12 = rot._12;
    d->previous._13 = rot._13;
    d->previous._20 = rot._20;
    d->previous._21 = rot._21;
    d->previous._22 = rot._22;
    d->previous._23 = rot._23;
}
void Ball::SetPlayer(int value) {
    player = value;
}
extern "C" void fn_802539B8(Ball* to, Ball* from) {
    *to->data = *from->data;
    *to->collision = *from->collision;
    to->active = from->active;
}
void Ball::Update(f32 step) {
    if (active)
        data->Update(step);
    if (lifetime >= 0) {
        lifetime -= step;
        if (lifetime < 0) {
            lifetime = -1;
            if (glow)
                glow->forceKill();
            if (trail)
                trail->forceKill();
            ballEffect->forceKill();
        }
    }
}
extern "C" void fn_80253470(Ball* ball) {
    ball->sound->PlayCatch(16, 0, Strength(ball->data));
}
void Ball::PlayGloveCatch() {
    sound->PlayCatch(17, 0, Strength(data));
}
void Ball::PlayImpact(int surface) {
    if (trail) {
        VEC3 p = fn_80254AD0(data);
        p.y -= radius;
        switch (surface) {
        case 1:
        case 2:
        case 3:
        case 4: {
            RPSysEffect fx("Bsb_bound_smoke01", 0, 0);
            fx.create();
            fx.setPos(p);
            fx.update();
            break;
        }
        case 6:
        case 7: {
            RPSysEffect fx("Bsb_bound_grass01", 0, 0);
            fx.create();
            fx.setPos(p);
            fx.update();
            break;
        }
        }
    }
}
void Ball::PlayBounce() {
    if (sound) {
        int type = collision->type;
        f32 power = Strength(data);
        sound->PlayBounce(type, power);
    }
}
void Ball::ShowTrails(bool enable) {
    if (enable) {
        if (glow)
            glow->create();
        if (trail)
            trail->create();
    } else {
        if (glow)
            glow->forceKill();
        if (trail)
            trail->forceKill();
    }
}
VEC3 BallData::GetVelocity() const {
    VEC3 result;
    result.x = velocity.x;
    result.y = velocity.y;
    result.z = velocity.z;
    return result;
}
