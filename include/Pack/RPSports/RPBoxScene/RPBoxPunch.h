#ifndef RP_BOX_PUNCH_H
#define RP_BOX_PUNCH_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

class RPBoxPunch;

class BoxPunchTarget {
public:
    virtual ~BoxPunchTarget() {}
    virtual bool Hit(RPBoxPunch* punch, f32 force, f32 scale) = 0;
};

struct BoxPunchTimers {
    int current, next, previous, last;
    f32 frame, oldFrame;
    int counter;
};

struct BoxPunchState : BoxPunchTimers {
    virtual ~BoxPunchState();
    BoxPunchState() {
        current = previous = last = next = -1;
        frame = oldFrame = 0;
        counter = 0;
    }
    void Step(f32 rate) {
        oldFrame = frame;
        if (next != -1) {
            if (next != current) {
                previous = current;
                current = next;
            }
            next = -1;
        }
        if (current != previous) {
            last = previous;
            frame = oldFrame = 0;
            counter = 0;
        } else {
            frame += rate;
        }
        previous = current;
    }
    int Current() const { return current; }
    f32 Frame() const { return frame; }
};

class RPBoxPunch {
    int hand;
    BoxPunchState state;
    int type;
    f32 power;
    nw4r::math::VEC3 direction, start, position, end, origin;
    f32 twist, angle, unknown70, length;
    u16 options;
    nw4r::math::MTX34 basis;
    f32 offset, rotation;
    nw4r::math::VEC3 axis, velocity;
    u16 delay;
    f32 force, speed, reach, scale, bonus, rate, weight;
    f32 rebound, strength;
    nw4r::math::VEC3 shift;
    f32 factor, progress, recovery;
    u16 flags, duration;
    int hitType, severity;
    nw4r::math::VEC3 hitPos, impulse, hitNormal;
    BoxPunchTarget* target;

    bool HasFlag(u16 mask) const { return (flags & mask) != 0; }
public:
    RPBoxPunch(int hand);
    virtual ~RPBoxPunch();
    void Reset() DECOMP_DONT_INLINE;
    void UpdateState();
    void GetMatrix(nw4r::math::MTX34& out) const;
    void Cancel();
    void ApplyHit();
    void ClearDuration();
    void ExtendDuration();
    bool SetHit(BoxPunchTarget* object, int kind, const nw4r::math::VEC3& point,
                const nw4r::math::VEC3& normal, f32 t);
    int GetHitMask() const;
    f32 GetRange(bool close) const;
    f32 GetRate() const;
};

#endif
