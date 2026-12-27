#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPAudio/archive/rp_Bow_sound.h>
#include <Pack/RPUtility/RPUtlRandom.h>

using nw4r::snd::SoundHandle;

extern u32 lbl_804BE960;
f32 lbl_804BF9A0;
bool lbl_804BF9A4;

static inline void SetLevel(SoundHandle* handle, f32 volume, f32 limit = 1.0f) {
    if (volume > limit) volume = limit;
    if (volume < 0.0f) volume = 0.0f;
    handle->SetVolume(volume, 0);
}

static inline void SetImpact(SoundHandle* handle, f32 strength) {
    if (handle != NULL) {
        SetLevel(handle, 0.5f + 0.5f * strength);
        handle->SetPitch(0.9f + 0.2f * strength);
    }
}

void RPBowSound::PlayBallPin(int lane, f32 strength, f32) {
    if (lbl_804BF9A4 == true) return;
    if (strength < 0.002f) return;
    SoundHandle* handle;
    if (lane == 0) {
        handle = startSoundByIndex(SE_TR_BowlHitPin1, 0);
    } else {
        handle = startSoundByIndex(SE_TR_BowlHitPin1_NPC, 0);
    }
    SetImpact(handle, strength);
}

void RPBowSound::PlayPinPin(int lane, f32 strength, f32) {
    if (lbl_804BF9A4 == true) return;
    if (strength < 0.002f) return;
    f32 adjusted;
    if (1.0f == strength && 1.0f == lbl_804BF9A0) {
        f32 offset = 0.15f * RPUtlRandom::getF32();
        adjusted = strength - offset;
    } else {
        adjusted = strength;
    }
    lbl_804BF9A0 = strength;
    SoundHandle* handle;
    if (lane == 0) {
        handle = startSoundByIndex(SE_TR_PinHitPin1, 0);
    } else {
        handle = startSoundByIndex(SE_TR_PinHitPin1_NPC, 0);
    }
    SetImpact(handle, adjusted);
}

void RPBowSound::PlayPinFloor(int lane, f32 strength) {
    if (lbl_804BF9A4 == true) return;
    if (strength < 0.002f) return;
    SoundHandle* handle;
    if (lane == 0) {
        handle = startSoundByIndex(SE_TR_PinHitFloor1, 0);
    } else {
        handle = startSoundByIndex(SE_TR_PinHitFloor1_NPC, 0);
    }
    SetImpact(handle, strength);
}

void RPBowSound::PlayWall(int lane, f32 strength) {
    if (lbl_804BF9A4 == true) return;
    if (strength < 0.002f) return;
    SoundHandle* handle;
    if (strength > 0.7f) {
        if (lane == 0) handle = startSoundByIndex(SE_TR_BowlHitWallFast, 0);
        else handle = startSoundByIndex(SE_TR_BowlHitWallFast_NPC, 0);
    } else {
        handle = lane == 0 ? startSoundByIndex(SE_TR_BowlHitWallSlow, 0)
                           : startSoundByIndex(SE_TR_BowlHitWallSlow_NPC, 0);
    }
    SetImpact(handle, strength);
}

void RPBowSound::PlayFootstep(f32 strength) {
    if (lbl_804BF9A4 == true) return;
    int foot = mStep & 1;
    lbl_804BE960 = lbl_804BE960 * 1664525 + 1013904223;
    u16 choice = static_cast<u16>(lbl_804BE960 >> 16) >> 14;
    int index;
    if (foot == 1) {
        if (choice == 3 && !mLastLeft && !mLastRight) {
            mLastLeft = 1;
            index = 0;
        } else {
            mLastLeft = 0;
            index = 1;
        }
    } else {
        if (choice == 3 && !mLastLeft && !mLastRight) {
            mLastRight = 1;
            index = 2;
        } else {
            mLastRight = 0;
            index = 3;
        }
    }
    ++mStep;
    SoundHandle* handle = startSound(SE_TR_bow_walk1 + index, 0);
    if (handle != NULL) SetLevel(handle, strength);
}

void RPBowSound::UpdateRoll(u32 id, int lane, f32 strength) {
    if (lbl_804BF9A4 == true) return;
    SoundHandle* handle = NULL;
    if (strength < 0.002f) return;
    if (id == SE_LV_BowlRoll) {
        handle = lane == 0 ? holdSoundByIndex(SE_LV_BowlRoll, 0)
                           : holdSoundByIndex(SE_LV_BowlRoll_NPC, 0);
    }
    if (id == SE_LV_BowlRollGutter) {
        handle = lane == 0 ? holdSoundByIndex(SE_LV_BowlRollGutter, 0)
                           : holdSoundByIndex(SE_LV_BowlRollGutter_NPC, 0);
    }
    if (handle != NULL) SetLevel(handle, 2.0f * strength);
}

void RPBowSound::PlayEffect(u32 id, int lane, f32 strength) {
    if (lbl_804BF9A4 == true) return;
    if (strength < 0.002f) return;
    SoundHandle* handle = startSound(id, 0);
    if (handle == NULL) return;
    if (lane == 0) {
        if (id == SE_TR_HitFloor_TVSP) SetLevel(handle, 0.3f + 0.7f * strength);
        else SetLevel(handle, 0.3f + 0.7f * strength);
    } else {
        if (id == SE_TR_HitFloor_TVSP) SetLevel(handle, 0.3f + 0.7f * strength);
        else SetLevel(handle, 0.3f + 0.7f * strength, 0.8f);
    }
}

void RPBowSound::PlayDamped(u32 id, int count, f32 strength) {
    if (lbl_804BF9A4 == true) return;
    if (strength < 0.002f) return;
    SoundHandle* handle = startSound(id, 0);
    if (handle == NULL) return;
    if (count > 20) count = 20;
    SetLevel(handle, (0.5f + 0.5f * strength) * (1.0f + -0.05f * count) + 0.1f);
}

void RPBowSound::SetMuted(bool muted) {
    lbl_804BF9A4 = muted;
}
