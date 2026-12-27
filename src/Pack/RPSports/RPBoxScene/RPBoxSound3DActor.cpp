#include <Pack/RPSports/RPBoxScene/RPBoxSound3DActor.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndSpeakerMgr.h>
#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPAudio/archive/rp_Box_sound.h>

namespace {
u32 sStepSeed = 0x12345678;
int sSlowMotion;

inline u16 NextStepRoll(int count) {
    sStepSeed = sStepSeed * 1664525 + 1013904223;
    return ((sStepSeed >> 16) * count) >> 16;
}
}

void RPBoxSound3DActor::Play(u32 id) {
    Handle* handle = startSound(id, 0);
    if (handle != NULL) {
        if (!sSlowMotion) {
            handle->SetPitch(1.0f);
            handle->SetVolume(0.85f, 0);
        } else {
            handle->SetPitch(0.2f);
            handle->SetVolume(1.0f, 0);
        }
    }
}

void RPBoxSound3DActor::HoldScaled(u32 id, f32 strength) {
    if (strength < 0.002f) {
        return;
    }
    Handle* handle = holdSound(id, 0);
    if (handle != NULL) {
        if (!sSlowMotion) {
            handle->SetPitch(0.75f + 0.25f * strength);
            handle->SetVolume(0.85f * (0.25f + 0.75f * strength), 0);
        } else {
            handle->SetPitch(0.2f * (0.75f + 0.25f * strength));
            handle->SetVolume(0.25f + 0.75f * strength, 0);
        }
        nw4r::snd::detail::SeqSound::WriteGlobalVariable(1, 10.0f * strength);
    }
}

void RPBoxSound3DActor::PlayScaled(u32 id, f32 strength) {
    if (strength < 0.002f) {
        return;
    }
    Handle* handle = startSound(id, 0);
    if (handle != NULL) {
        if (!sSlowMotion) {
            handle->SetPitch(0.75f + 0.25f * strength);
            handle->SetVolume(0.85f * (0.75f + 0.25f * strength), 0);
        } else {
            handle->SetPitch(0.2f * (0.75f + 0.25f * strength));
            handle->SetVolume(0.75f + 0.25f * strength, 0);
        }
    }
}

void RPBoxSound3DActor::PlayFootstep(int surface, f32 strength) {
    Handle* handle = NULL;
    if (strength < 0.002f) {
        return;
    }
    int side = mStep & 1;
    u16 roll = NextStepRoll(4);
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
        handle = startSound(SE_TR_WalkMat1 + variation, 0);
        break;
    case 1:
        handle = startSound(SE_TR_WalkRoom1 + variation, 0);
        break;
    }
    if (handle != NULL) {
        if (!sSlowMotion) {
            handle->SetPitch(1.0f);
            handle->SetVolume(0.85f * (0.25f + 0.75f * strength), 0);
        } else {
            handle->SetPitch(0.2f);
            handle->SetVolume(0.25f + 0.75f * strength, 0);
        }
    }
}

inline void RPBoxSound3DActor::ApplyRemoteSend(Handle* handle, u32 id) {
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

void RPBoxSound3DActor::StartHandle(Handle* handle, u32 id, u32 index) {
    if (handle->IsAttachedSound()) {
        handle->Stop(0);
    }
    mSound3DActors[index]->StartSound(handle, id);
    ApplyRemoteSend(handle, id);
}

inline RPBoxSound3DActor::Handle* RPBoxSound3DActor::FindPlaying(u32 id) {
    for (int i = 0; i < mHandleCount; ++i) {
        if (mSoundHandles[i].IsAttachedSound() && id == mSoundHandles[i].GetId()) {
            return &mSoundHandles[i];
        }
    }
    return NULL;
}

inline RPBoxSound3DActor::Handle* RPBoxSound3DActor::FindFree() {
    for (int i = 0; i < mHandleCount; ++i) {
        if (!mSoundHandles[i].IsAttachedSound()) {
            return &mSoundHandles[i];
        }
    }
    return NULL;
}

inline RPBoxSound3DActor::Handle* RPBoxSound3DActor::FindReplacement(u32 id, const nw4r::snd::SoundArchive& archive) {
    nw4r::snd::SoundArchive::SoundInfo info;
    archive.ReadSoundInfo(mSoundHandles[0].GetId(), &info);
    int lowest = info.playerPriority;
    int index = 0;
    for (int i = 1; i < mHandleCount; ++i) {
        archive.ReadSoundInfo(mSoundHandles[i].GetId(), &info);
        if (lowest > info.playerPriority) {
            lowest = info.playerPriority;
            index = i;
        }
    }
    archive.ReadSoundInfo(id, &info);
    if (lowest > info.playerPriority) {
        return &mSoundHandles[index];
    }
    return NULL;
}

RPBoxSound3DActor::Handle* RPBoxSound3DActor::startSound(u32 id, u32 index) {
    if (mIsSilenced) {
        return NULL;
    }
    RPSndAudioMgr::GetInstance()->getPlayer().IsAvailable();
    Handle* handle = NULL;
    if (!mAllowOverlap) {
        handle = FindPlaying(id);
    }
    if (!handle) {
        handle = FindFree();
    }
    if (!handle) {
        handle = FindReplacement(id, RPSndUtility::getPlayer()->GetSoundArchive());
    }
    if (handle) {
        StartHandle(handle, id, index);
        return handle;
    }
    return NULL;
}

void RPBoxSound3DActor::PlayImpact(u32 id, f32 strength) {
    if (strength < 0.002f) {
        return;
    }
    Handle* handle = startSound(id, 0);
    if (handle != NULL) {
        if (!sSlowMotion) {
            handle->SetPitch(1.0f);
            if (id == SE_TR_Training_Tamayoke_trainer_throw) {
                handle->SetVolume(0.85f * (0.5f + 0.5f * strength), 0);
            }
            handle->SetVolume(0.85f * (0.25f + 0.75f * strength), 0);
        } else {
            handle->SetPitch(0.2f);
            handle->SetVolume(0.25f + 0.75f * strength, 0);
        }
        nw4r::snd::detail::SeqSound::WriteGlobalVariable(1, 10.0f * strength);
    }
}

void RPBoxSound3DActor::HoldHandle(Handle* handle, u32 id, u32 index) {
    mSound3DActors[index]->HoldSound(handle, id);
    ApplyRemoteSend(handle, id);
}

RPBoxSound3DActor::Handle* RPBoxSound3DActor::holdSound(u32 id, u32 index) {
    Handle* handle = FindPlaying(id);
    if (!handle) {
        if (mIsSilenced) {
            return NULL;
        }
        handle = FindFree();
    }
    if (handle) {
        HoldHandle(handle, id, index);
        return handle;
    }
    return NULL;
}

void RPBoxSound3DActor::HoldImpact(u32 id, f32 strength) {
    if (strength < 0.002f) {
        return;
    }
    Handle* handle = holdSound(id, 0);
    if (handle != NULL) {
        if (!sSlowMotion) {
            handle->SetPitch(1.0f);
            handle->SetVolume(0.85f * (0.25f + 0.75f * strength), 0);
        } else {
            handle->SetPitch(0.2f);
            handle->SetVolume(0.25f + 0.75f * strength, 0);
        }
        nw4r::snd::detail::SeqSound::WriteGlobalVariable(1, 10.0f * strength);
    }
}

void RPBoxSound3DActor::EnableSlowMotion() {
    sSlowMotion = 1;
}

void RPBoxSound3DActor::DisableSlowMotion() {
    sSlowMotion = 0;
}
