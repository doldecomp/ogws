#include <Pack/RPSports/RPSportsCommon/RPSportsLinerAnimS32.h>

RPSportsLinerAnimS32::RPSportsLinerAnimS32(int capacity) {
    for (int i = 0; i < capacity; ++i) {
        mpKeys[i] = new Key;
        mpKeys[i]->used = false;
    }
    mCapacity = capacity;
    mCount = 0;
    mFrame = 0;
    mDuration = 0;
    mPlaying = 0;
    mMode = Hold;
}

void RPSportsLinerAnimS32::Calc() {
    if (mPlaying == 0 || mCount == 0) {
        return;
    }
    if (mFrame >= mDuration - 1) {
        if (mMode == Loop) {
            mFrame = 0;
        } else if (mMode == Hold) {
            return;
        }
    } else {
        ++mFrame;
    }
}

s32 RPSportsLinerAnimS32::GetValue() const {
    if (mCount == 0) {
        return 255;
    }
    if (mCount == 1) {
        return mpKeys[0]->value;
    }
    int i;
    for (i = 1; i < mCount; ++i) {
        if (mpKeys[i] == NULL) {
            return 0;
        }
        if (mpKeys[i]->frame > mFrame) {
            break;
        }
    }

    const Key* a = mpKeys[i - 1];
    const Key* b = mpKeys[i];
    f32 start = a->value;
    f32 end = b->value;
    f32 duration = b->frame - a->frame;
    f32 elapsed = mFrame - a->frame;
    return start + elapsed * (end - start) / duration;
}

void RPSportsLinerAnimS32::AddKey(int frame, s32 value) {
    int i;
    for (i = 0; i < mCapacity; ++i) {
        if (!mpKeys[i]->used) {
            break;
        }
    }
    mpKeys[i]->used = true;
    mpKeys[i]->frame = frame;
    mpKeys[i]->value = value;
    ++mCount;
    if (frame > mDuration) {
        mDuration = frame;
    }
}

void RPSportsLinerAnimS32::Play() {
    mPlaying = 1;
}
