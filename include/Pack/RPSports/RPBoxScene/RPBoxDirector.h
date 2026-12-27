#ifndef RP_BOX_DIRECTOR_H
#define RP_BOX_DIRECTOR_H
#include <Pack/types_pack.h>

struct RPBoxDirectorState {
    int status;
    int current, next, previous, last;
    f32 frame, previousFrame;
    int counter;

    int Current() const { return current; }

    f32 Frame() const { return frame; }
    void Step() {
        previousFrame = frame;
        if (next != -1) {
            if (next != current) {
                previous = current;
                current = next;
            }
            next = -1;
        }
        if (current != previous) {
            last = previous;
            frame = previousFrame = 0.0f;
            counter = 0;
        } else {
            frame += 1.0f;
        }
        previous = current;
    }

    void ResetState() {
        current = previous = last = next = -1;
        frame = previousFrame = 0.0f;
        counter = 0;
    }
};

class RPBoxDirector : private RPBoxDirectorState {
public:
    RPBoxDirector();
    virtual ~RPBoxDirector();
    void Reset();
    void Calculate();

private:
    struct Events {
        u8 e0, e2, e4, e20, e21, e25, e22, e23;
        u8 e24, e16, e13, e8, e7, e9, reserved, e26;
        u8 last26, e30, e27, opponentType, count7;
        int frames;
    };

    typedef void (RPBoxDirector::*Handler)(f32);
    static const Handler sHandlers[10];
    void ReadEvents() DECOMP_DONT_INLINE;
    void Idle(f32 time);
    void StartSequence(f32 time);
    void FinishSequence(f32 time);
    void OnEvent20(f32 time);
    void OnEvent25(f32 time);
    void OnEvent4(f32 time);
    void OnEvent21(f32 time);
    void OnEvent26(f32 time);
    void SlowHold(f32 time);
    void OnEvent23(f32 time);

    f32 mProgress;
    Events mEvents;
    bool HasFlag(u32 mask) const { return (mFlags & mask) != 0; }
    u32 mFlags;
    u16 mReserved;
    u16 mOptions;
};
#endif
