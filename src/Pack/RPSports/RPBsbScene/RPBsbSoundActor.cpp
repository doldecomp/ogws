#include <Pack/RPSports/RPBsbScene/RPBsbSoundActor.h>

void RPBsbSoundActor::PlaySequence(s8 value) {
    nw4r::snd::SoundHandle* pHandle;
    if (value == 0) {
        pHandle = StartSound(64);
    } else {
        pHandle = StartSound(63);
    }
    if (pHandle != NULL) {
        nw4r::snd::SeqSoundHandle seq(pHandle);
        seq.WriteVariable(0, value);
    }
}

void RPBsbSoundActor::UpdateVolume(f32 target) {
    if (target != mTarget) {
        mStart = mTarget;
        mFrame = 1;
    }

    f32 volume;
    if (mFrame != 0) {
        ++mFrame;
        volume = mFrame * ((target - mStart) / sFadeFrames) + mStart;
    } else {
        volume = target;
    }
    if (mFrame > 60) {
        mFrame = 0;
    }
    mTarget = target;

    nw4r::snd::SoundHandle* pHandle = GetSound(50);
    if (pHandle != NULL) {
        if (volume < sMinVolume) {
            volume = sMinVolume;
        }
        if (volume > sMaxVolume) {
            volume = sMaxVolume;
        }
        pHandle->SetVolume(volume, 0);
    }
}

nw4r::snd::SoundHandle* RPBsbSoundActor::Play(int id) {
    return StartSound(id);
}

const f32 RPBsbSoundActor::sMaxVolume = 1.0f;
const f32 RPBsbSoundActor::sMinVolume = 0.0f;
const f32 RPBsbSoundActor::sFadeFrames = 60.0f;
