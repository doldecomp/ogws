#include <Pack/RPSports/RPBoxScene/RPBoxPosition.h>
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

using namespace nw4r::math;
extern f32 lbl_804BDC30;
static s8 sSides[2] = {1, -1};

RPBoxPosition::RPBoxPosition() {
    turnScale = -0.5f;
    turnRate = 0.005f;
    moveScale = -0.1f;
    moveRate = 0.1f;
    radius = 16;
    turnStep = moveStep = distanceStep = 0.01f;
    Pair base = {{0, 0, 0}, 10, 0, {1, 0}};
    normal = base;
    Pair intro = {{0, 0, 0}, 32, -0.25f, {1, 0}};
    opening = intro;
    Pair end = {{0, 0, -6}, 10, -0.5f, {0.6f, 0.4f}};
    result = end;
    Pose a = {{0, 0, -4}, 0};
    winner = a;
    Pose b = {{19, 0, -19}, -0.9f};
    loser = b;
    Pose c = {{75, 4, -45}, 1};
    training[0][0] = c;
    Pose d = {{75, 4, -65}, 0};
    training[1][0] = d;
    Pose e = {{-85, 0, -30}, 1};
    training[0][1] = e;
    Pose f = {{-85, 0, -70}, 0};
    training[1][1] = f;
    Pose g = {{0, 0, 0}, 1};
    training[0][2] = g;
    Pose h = {{-16, 0, -45}, 0.13f};
    training[1][2] = h;
    delay = 250;
    duration = 60;
}

RPBoxPosition::~RPBoxPosition() {}

void RPBoxPosition::Reset() {
    flags = previousFlags = 0;
    for (int i = 0; i < 2; ++i) {
        players[i].player = lbl_804BF958->roster->Get(i);
        PSMTXIdentity(players[i].matrix);
        players[i].pose = training[0][0];
        players[i].selected = false;
    }
    speed = 0;
    direction = RPUtlDohMath::AXIS_ZP;
    turnProgress = 0;
    moveProgress = 0;
    distanceProgress = 0;
    weight = 1;
    current = normal;
}

void RPBoxPosition::Update() {
    switch (lbl_804BF958->match->mode) {
    case 0:
    case 1:
    case 7: {
        bool usePair = true;
        if (lbl_804BF958->match->phase == 9) {
            if (players[0].selected || players[1].selected) {
                for (int i = 0; i < 2; ++i) {
                    Mtx rotation, translation;
                    f32 sign = i == 0 ? -1.0f : 1.0f;
                    if (players[i].selected) {
                        PSMTXRotRad(rotation, 'y', 0.017453292f *
                            ((i == 1 ? 180.0f : 0.0f) + 180.0f * winner.yaw));
                        PSMTXTrans(translation, winner.position.x, winner.position.y,
                                   sign * winner.position.z);
                    } else {
                        PSMTXRotRad(rotation, 'y', 0.017453292f *
                            (180.0f * (i == 0 ? 0.0f : 1.0f) + 180.0f * -loser.yaw));
                        PSMTXTrans(translation, loser.position.x * sign, loser.position.y,
                                   loser.position.z * sign);
                    }
                    PSMTXConcat(translation, rotation, players[i].matrix);
                }
                usePair = false;
            } else {
                current = result;
                turnProgress = 0;
                moveProgress = 0;
                distanceProgress = 0;
                usePair = true;
            }
        }
        if (usePair) {
            Mtx rotation, temp;
            PSMTXRotRad(rotation, 'y', 0.017453292f * (180.0f * current.yaw));
            PSMTXMultVec(rotation, RPUtlDohMath::AXIS_ZP, direction);
            for (int i = 0; i < 2; ++i) {
                PSMTXTrans(players[i].matrix, 0, 0, sSides[i] * current.distance);
                PSMTXRotRad(temp, 'y', 0.017453292f * (180.0f * current.angles[i]));
                PSMTXConcat(players[i].matrix, temp, players[i].matrix);
                PSMTXConcat(rotation, players[i].matrix, players[i].matrix);
                PSMTXTrans(temp, current.center.x, current.center.y, current.center.z);
                PSMTXConcat(temp, players[i].matrix, players[i].matrix);
            }
        }
        break;
    }
    case 2:
    case 3:
    case 4:
        for (int i = 0; i < 2; ++i) {
            Mtx rotation, translation;
            Pose& pose = players[i].pose;
            PSMTXRotRad(rotation, 'y', 0.017453292f * (180.0f * pose.yaw));
            PSMTXTrans(translation, pose.position.x, pose.position.y, pose.position.z);
            PSMTXConcat(translation, rotation, players[i].matrix);
        }
        break;
    }
    previousFlags = flags;
    flags = 0;
}

void RPBoxPosition::BeginIntro() {
    if (int(lbl_804BF958->match->frame) == 0) {
        current = opening;
        Restart();
    }
}

static inline f32 Blend(f32 a, f32 b, f32 t) {
    return a * (1 - t) + b * t;
}

static inline f32 Progress(int frame, f32 start, f32 end) {
    f32 t;
    if (frame <= start) t = 0;
    else if (frame >= end) t = 1;
    else t = (frame - start) / (end - start);
    return t;
}

static inline int GetFrame() {
    return lbl_804BF958->match->frame;
}

void RPBoxPosition::UpdateIntro() {
    int frame = GetFrame();
    if (frame < delay) {
        Progress(frame, 0, delay);
    } else if (frame <= delay + duration) {
        f32 t = Progress(frame, delay, delay + duration);
        if (frame == delay) flags |= 4;
        if (t >= 0.9f) flags |= 2;
        current.distance = Blend(opening.distance, normal.distance, t);
        turnProgress = t * t;
    } else {
        flags |= 1;
    }
    Move();
}

void RPBoxPosition::UpdateMovement() {
    turnProgress += turnStep;
    if (turnProgress >= 1) turnProgress = 1;
    moveProgress += moveStep;
    if (moveProgress >= 1) moveProgress = 1;
    distanceProgress += distanceStep;
    if (distanceProgress >= 1) distanceProgress = 1;
    Move();
}

void RPBoxPosition::Unk8098() {}

void RPBoxPosition::BeginOpening() {
    if (int(lbl_804BF958->match->frame) == 0) {
        current = opening;
        Restart();
    }
}

void RPBoxPosition::BeginResult() {
    if (int(lbl_804BF958->match->frame) == 0) {
        current = result;
        Restart();
    }
}

void RPBoxPosition::SelectPlayer(s8 player) {
    if (int(lbl_804BF958->match->frame) == 0) {
        Restart();
        if (player != -1) {
            players[player].selected = true;
            players[1 - player].selected = false;
        } else {
            players[0].selected = players[1].selected = false;
        }
        flags |= 8;
    }
}

void RPBoxPosition::Move() {
    f32 turn = 0, movement = 0, product = 1;
    for (int i = 0; i < 2; ++i) {
        BoxDirectorPlayer* player = players[i].player;
        product *= player->motionWeight;
        turn += sSides[i] * player->movement->turn;
        movement += sSides[i] * player->movementSpeed;
    }
    f32 dt = lbl_804BDC30;
    weight = Blend(weight, product, 0.1f * dt);
    current.yaw = Blend(current.yaw, turn * turnScale, turnProgress * turnRate * weight);
    f32 ratio = PSVECMag(&current.center) / radius;
    if (ratio > 1) ratio = 1;
    movement = Blend(0.5f, 1.0f, ratio) * movement;
    speed = Blend(speed, moveScale * movement, weight * moveRate);
    f32 delta = moveProgress * (dt * speed);
    current.center.x += direction.x * delta;
    current.center.y += direction.y * delta;
    current.center.z += direction.z * delta;
    f32 magnitude = PSVECMag(&current.center);
    if (magnitude >= radius) {
        PSVECScale(&current.center, &current.center, radius / magnitude);
    }
    current.distance = Blend(current.distance, normal.distance, distanceProgress);
}

void RPBoxPosition::BeginTraining() {
    if (int(lbl_804BF958->match->frame) == 0) {
        switch (lbl_804BF958->match->mode) {
        case 2:
            players[0].pose = training[0][0];
            players[1].pose = training[1][0];
            break;
        case 3:
            players[0].pose = training[0][1];
            players[1].pose = training[1][1];
            break;
        case 4:
            players[0].pose = training[0][2];
            players[1].pose = training[1][2];
            break;
        }
        Restart();
    }
}

void RPBoxPosition::Unk7B90() {}
void RPBoxPosition::Unk7B8C() {}
void RPBoxPosition::Unk7B88() {}
