#include <Pack/RPSports/RPBsbScene/RPBsbSound3DActor.h>
#include <Pack/RPAudio/archive/rp_Bsb_sound.h>

static inline void SetVolume(nw4r::snd::SoundHandle* pHandle, f32 volume) {
    if (volume < 0.0f) {
        volume = 0.0f;
    }
    if (volume > 1.0f) {
        volume = 1.0f;
    }
    pHandle->SetVolume(volume, 0);
}

void RPBsbSound3DActor::PlayBounce(int surface, f32 strength) {
    nw4r::snd::SoundHandle* pHandle = NULL;
    switch (surface) {
    case 0:
        pHandle = startSoundByIndex(SE_TR_BallBoundDirt, 0);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        pHandle = startSoundByIndex(SE_TR_BallBoundDirt, 0);
        break;
    case 5:
    case 8:
    case 9:
        pHandle = startSoundByIndex(SE_TR_BallHitFence, 0);
        break;
    case 6:
    case 7:
        pHandle = startSoundByIndex(SE_TR_BallBoundGrass, 0);
        break;
    case 10:
    case 11:
    case 12:
        pHandle = startSoundByIndex(SE_TR_BallBound_Dummy, 0);
        break;
    }
    if (pHandle != NULL) {
        SetVolume(pHandle, 0.7f + 0.3f * strength);
    }
}

void RPBsbSound3DActor::UpdateRoll(u32 id, f32 strength) {
    if (strength < 0.25f) {
        return;
    }
    nw4r::snd::SoundHandle* pHandle = holdSound(id, 0);
    if (pHandle != NULL) {
        SetVolume(pHandle, 0.4f + 0.6f * strength);
    }
}

void RPBsbSound3DActor::PlayCatch(u32 id, u32 remoteFlag, f32 strength) {
    mRemoteFlag = remoteFlag;
    nw4r::snd::SoundHandle* pHandle = startSound(id, 0);
    if (pHandle != NULL) {
        f32 volume;
        // The original uses two independent checks. The second overwrites
        // the field-player volume with the scaled value.
        if (id == SE_TR_FieldPlayerCatch) {
            volume = strength;
        }
        if (id == SE_TR_CatcherCatch) {
            volume = strength;
        } else {
            volume = 0.4f + 0.6f * strength;
        }
        SetVolume(pHandle, volume);
    }
}

void RPBsbSound3DActor::PlayHit(u32 id, u32 remoteFlag, f32 strength) {
    mRemoteFlag = remoteFlag;
    nw4r::snd::SoundHandle* pHandle = startSound(id, 0);
    if (pHandle != NULL) {
        f32 volume = 0.0f;
        volume = 0.3f + 0.7f * strength;
        SetVolume(pHandle, volume);
    }
}
