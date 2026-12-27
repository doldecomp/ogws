#include <Pack/RPSports/RPBsbScene/RPBsbRunner2D.h>

using EGG::Vector3f;

extern "C" {
void fn_801BFD20(RPUtlObjBase*);
Vector3f fn_801BF1CC(const Vector3f&, const Vector3f&);
Vector3f fn_801BF308(const Vector3f&, const Vector3f&);
Vector3f fn_801BF32C(const Vector3f&, f32);
void fn_8027C75C(RPBsbLytVsGame*, int);
void fn_8027C6C8(RPBsbLytVsGame*, int);
}

namespace {
f32 sCenterX = 580.0f;
f32 sCenterY = 380.0f;
f32 sFramesPerBase = 10.0f;
const Vector3f sUp(0.0f, -1.0f, 0.0f);
const Vector3f sRight(1.0f, 0.0f, 0.0f);
}

RPBsbRunner2D::Runner::~Runner() {}

RPBsbRunner2D::RPBsbRunner2D() : mUnk14(0), mpRunners(NULL), mpLayout(NULL) {
    f32 x = sCenterX;
    f32 y = sCenterY;
    Vector3f center(x, y, 0.0f);
    f32 scale = 1.0f;
    mBases[0] = fn_801BF1CC(center, fn_801BF32C(fn_801BF32C(sUp, 35.0f), scale));
    mBases[1] = fn_801BF308(center, fn_801BF32C(fn_801BF32C(sRight, 35.0f), scale));
    mBases[2] = fn_801BF308(center, fn_801BF32C(fn_801BF32C(sUp, 35.0f), scale));
    mBases[3] = fn_801BF1CC(center, fn_801BF32C(fn_801BF32C(sRight, 35.0f), scale));
    mStops[0] = fn_801BF1CC(center, fn_801BF32C(fn_801BF32C(fn_801BF32C(sUp, 35.0f), scale), 0.85f));
    mStops[1] = fn_801BF308(center, fn_801BF32C(fn_801BF32C(fn_801BF32C(sRight, 35.0f), scale), 0.85f));
    mStops[2] = fn_801BF308(center, fn_801BF32C(fn_801BF32C(fn_801BF32C(sUp, 35.0f), scale), 0.85f));
    mStops[3] = fn_801BF1CC(center, fn_801BF32C(fn_801BF32C(fn_801BF32C(sRight, 35.0f), scale), 0.85f));
    mpRunners = new Runner[6];
}

RPBsbRunner2D::~RPBsbRunner2D() {}

void RPBsbRunner2D::VF_0xC() {}
void RPBsbRunner2D::VF_0x10() {}

void RPBsbRunner2D::Reset() {
    Clear();
}

int RPBsbRunner2D::Update() {
    UpdateDiamond();
    return 0;
}

void RPBsbRunner2D::Stop() {
    fn_801BFD20(this);
}

void RPBsbRunner2D::Clear() {
    Runner* runner = mpRunners;
    for (int i = 0; i < 6; ++i, ++runner) {
        runner->state = Inactive;
    }
}

void RPBsbRunner2D::AddRunner(int bases, bool forceOnly) {
    Runner* batter = mpRunners;
    for (int i = 0; i < 6; ++i, ++batter) {
        if (batter->state != Inactive) {
            continue;
        }
        batter->state = Running;
        batter->remaining = bases;
        batter->base = 0;
        batter->frame = 0.0f;
        batter->position = mStops[0];
        if (forceOnly) {
            ForceAdvance(batter);
        } else {
            int j;
            Runner* runner = mpRunners;
            for (j = 0; j < 6; ++runner, ++j) {
                if (runner != batter && (runner->state == Running || runner->state == OnBase)) {
                    runner->state = Running;
                    runner->remaining += batter->remaining;
                    if (runner->state == OnBase) {
                        runner->frame = 0.0f;
                    }
                }
            }
        }
        return;
    }
}

void RPBsbRunner2D::UpdateDiamond() {
    f32 scale = 1.0f;
    Vector3f bases[4];
    for (int i = 0; i < 4; ++i) {
        bases[i].x = mBases[i].x;
        bases[i].y = mBases[i].y;
        bases[i].z = mBases[i].z;
    }
    MoveRunners(scale);
}

void RPBsbRunner2D::ForceAdvance(Runner* batter) {
    Runner* runner = mpRunners;
    for (int i = 0; i < 6; ++i, ++runner) {
        if (runner->state == OnBase && runner->base == batter->base + 1) {
            runner->state = Running;
            runner->frame = 0.0f;
            ForceAdvance(runner);
        }
    }
}

void RPBsbRunner2D::MoveRunners(f32 scale) {
    Vector3f direction[4] = {
        Vector3f(1.0f, -1.0f, 0.0f), Vector3f(-1.0f, -1.0f, 0.0f),
        Vector3f(-1.0f, 1.0f, 0.0f), Vector3f(1.0f, 1.0f, 0.0f)
    };
    Runner* runner = mpRunners;
    for (int i = 0; i < 6; ++i, ++runner) {
        switch (runner->state) {
        case Inactive:
            break;
        case Running: {
            Vector3f step = fn_801BF32C(direction[runner->base],
                                              0.85f * (35.0f * scale) / sFramesPerBase);
            f32 duration = sFramesPerBase;
            runner->position += step;
            runner->frame += 1.0f;
            if (runner->frame >= duration) {
                ++runner->base;
                --runner->remaining;
                runner->frame = 0.0f;
                if (runner->base >= 4) {
                    runner->state = Scored;
                } else if (runner->remaining <= 0) {
                    runner->state = OnBase;
                }
            }
            break;
        }
        case OnBase:
            runner->position = mStops[runner->base];
            break;
        case Scored:
            runner->state = Inactive;
            break;
        }
    }
    for (int i = 0; i < 3; ++i) {
        Runner* current = mpRunners;
        bool occupied = false;
        for (int j = 0; j < 6; ++j, ++current) {
            if (current->state == OnBase && current->base == i + 1) {
                occupied = true;
                break;
            }
        }
        if (occupied) {
            fn_8027C75C(mpLayout, i);
        } else {
            fn_8027C6C8(mpLayout, i);
        }
    }
}

RPBsbRunner2D::Runner::Runner() : state(Inactive), frame(0.0f) {}
