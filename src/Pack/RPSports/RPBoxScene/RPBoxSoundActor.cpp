#include <Pack/RPSports/RPBoxScene/RPBoxSoundActor.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndSpeakerMgr.h>
#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPAudio/archive/rp_Box_sound.h>

namespace {
u32 sStepSeed = 0x12345678;
int sSlowMotion;

inline u16 NextStepRoll() {
    sStepSeed = sStepSeed * 1664525 + 1013904223;
    return static_cast<int>(sStepSeed >> 16) >> 14;
}

inline void SetPan(nw4r::snd::SoundHandle* handle, RPBoxSoundActor::Pan pan) {
    switch (pan) {
    case RPBoxSoundActor::Center:
        handle->SetPan(0.0f);
        break;
    case RPBoxSoundActor::Left:
        handle->SetPan(-1.0f);
        break;
    case RPBoxSoundActor::Right:
        handle->SetPan(1.0f);
        break;
    }
}

inline void ApplySpeed(nw4r::snd::SoundHandle* handle) {
    if (!sSlowMotion) {
        handle->SetPitch(1.0f);
        handle->SetVolume(0.75f, 0);
    } else {
        handle->SetPitch(0.2f);
        handle->SetVolume(1.0f, 0);
    }
}

inline void ApplyStrength(nw4r::snd::SoundHandle* handle, f32 strength) {
    if (!sSlowMotion) {
        handle->SetPitch(0.75f + 0.25f * strength);
        handle->SetVolume(0.75f * (0.25f + 0.75f * strength), 0);
    } else {
        handle->SetPitch(0.2f * (0.75f + 0.25f * strength));
        handle->SetVolume(0.25f + 0.75f * strength, 0);
    }
}
} // namespace

void RPBoxSoundActor::Play(u32 id) {
    Handle* handle = startSound(id);
    if (handle) {
        ApplySpeed(handle);
    }
}

void RPBoxSoundActor::FadeAll(unsigned int id) {
    RP_NW4R_LIST_FOREACH (RPSndAudioActorBase, actor,
                          RPSndAudioActorBase::getActorList()) {
        actor->stopSound(id, 60);
    }
}

void RPBoxSoundActor::HoldVolume(u32 id, f32 strength) {
    Handle* handle = holdSound(id);
    if (handle) {
        f32 volume = 0.5f + 0.5f * strength;
        if (volume < 0.0f) {
            volume = 0.0f;
        }
        if (volume > 1.0f) {
            volume = 1.0f;
        }
        if (!sSlowMotion) {
            handle->SetPitch(1.0f);
            handle->SetVolume(volume, 0);
        } else {
            handle->SetPitch(0.2f);
            f32 slowVolume = 0.5f * volume;
            handle->SetVolume(slowVolume, 0);
        }
    }
}

void RPBoxSoundActor::Hold(u32 id) {
    Handle* handle = holdSound(id);
    if (handle) {
        ApplySpeed(handle);
    }
}

void RPBoxSoundActor::PlayPanned(u32 id, Pan pan) {
    Handle* handle = startSound(id);
    if (handle) {
        SetPan(handle, pan);
        ApplySpeed(handle);
    }
}

void RPBoxSoundActor::HoldScaled(u32 id, Pan pan, f32 strength) {
    if (strength < 0.002f) {
        return;
    }
    Handle* handle = holdSound(id);
    if (handle) {
        SetPan(handle, pan);
        ApplyStrength(handle, strength);
    }
}

void RPBoxSoundActor::PlayScaled(u32 id, Pan pan, f32 strength) {
    if (strength < 0.002f) {
        return;
    }
    Handle* handle = startSound(id);
    if (handle) {
        SetPan(handle, pan);
        ApplyStrength(handle, strength);
    }
}

void RPBoxSoundActor::PlayFootstep(Pan pan, int surface, f32 strength) {
    Handle* handle = NULL;
    if (strength < 0.002f) {
        return;
    }
    int side = mStep & 1;
    u16 roll = NextStepRoll();
    int variation;
    if (side == 1) {
        if (roll == 3 && !mLastLeft && !mLastRight) {
            mLastLeft = 1;
            variation = 0;
        } else {
            mLastLeft = 0;
            variation = 1;
        }
    } else {
        if (roll == 3 && !mLastLeft && !mLastRight) {
            mLastRight = 1;
            variation = 2;
        } else {
            mLastRight = 0;
            variation = 3;
        }
    }
    ++mStep;
    switch (surface) {
    case 0:
        handle = startSound(SE_TR_WalkMat1 + variation);
        break;
    case 1:
        handle = startSound(SE_TR_WalkRoom1 + variation);
        break;
    }
    if (handle != NULL) {
        SetPan(handle, pan);
        if (!sSlowMotion) {
            handle->SetPitch(1.0f);
            handle->SetVolume(0.75f * (0.25f + 0.75f * strength), 0);
        } else {
            handle->SetPitch(0.2f);
            handle->SetVolume(0.25f + 0.75f * strength, 0);
        }
    }
}

template <> f32 TRPSndAudioHandles<16>::getOuterVolume() {
    return 1.0f;
}

template <> f32 TRPSndAudioHandles<16>::getOuterPitch() {
    return 1.0f;
}

inline void RPBoxSoundActor::ApplyRemoteSend(Handle* handle, u32 id) {
    u32 param = RPSndAudioMgr::GetInstance()->getUserParam(
        RPSndUtility::getPlayer()->GetSoundArchive(), id);
    if (param & 0xFFFF0000) {
        f32 main = ((param >> 16) & 127) / 127.0f;
        f32 mute = ((param >> 8) & 127) / 127.0f;
        f32 remote = (param >> 24) / 127.0f;
        RPSndSpeakerMgr::GetInstance()->setRemoteSend(handle, mRemoteFlag, main,
                                                      remote, mute);
    }
}

inline RPBoxSoundActor::Handle* RPBoxSoundActor::FindPlaying(u32 id) {
    for (int i = 0; i < mHandleCount; ++i) {
        if (mSoundHandles[i].IsAttachedSound() && id == mSoundHandles[i].GetId()) {
            return &mSoundHandles[i];
        }
    }
    return NULL;
}

inline RPBoxSoundActor::Handle* RPBoxSoundActor::FindFree() {
    for (int i = 0; i < mHandleCount; ++i) {
        if (!mSoundHandles[i].IsAttachedSound()) {
            return &mSoundHandles[i];
        }
    }
    return NULL;
}

inline void RPBoxSoundActor::SetVolume(Handle* handle, f32 volume) {
    if (handle) {
        handle->SetVolume(volume * getOuterVolume(), 0);
    }
}

inline void RPBoxSoundActor::SetPitch(Handle* handle, f32 pitch) {
    if (handle) {
        handle->SetPitch(pitch * getOuterPitch());
    }
}

RPBoxSoundActor::Handle* RPBoxSoundActor::startSound(u32 id) {
    if (mIsSilenced) {
        return NULL;
    }
    Handle* handle = FindFree();
    if (handle) {
        RPSndUtility::getPlayer()->StartSound(handle, id);
        SetVolume(handle, 1.0f);
        SetPitch(handle, 1.0f);
        ApplyRemoteSend(handle, id);
        return handle;
    }
    return NULL;
}

RPBoxSoundActor::Handle* RPBoxSoundActor::holdSound(u32 id) {
    Handle* handle = FindPlaying(id);
    if (!handle) {
        if (mIsSilenced) {
            return NULL;
        }
        handle = FindFree();
    }
    if (handle) {
        RPSndUtility::getPlayer()->HoldSound(handle, id);
        ApplyRemoteSend(handle, id);
        return handle;
    }
    return NULL;
}

void RPBoxSoundActor::HoldPanned(u32 id, Pan pan, f32 strength) {
    if (strength < 0.002f) {
        return;
    }
    Handle* handle = holdSound(id);
    if (handle) {
        SetPan(handle, pan);
    }
}

void RPBoxSoundActor::EnableSlowMotion() {
    sSlowMotion = 1;
}

void RPBoxSoundActor::DisableSlowMotion() {
    sSlowMotion = 0;
}
