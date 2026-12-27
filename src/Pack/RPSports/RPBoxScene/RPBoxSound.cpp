#include <Pack/RPSports/RPBoxScene/RPBoxSound.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSoundActor.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSound3DActor.h>
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsSoundBase.h>
#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPAudio/archive/rp_Box_sound.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

class RPBoxSoundSettings : public RPGolSoundBase {
public:
    virtual ~RPBoxSoundSettings();
    virtual void Setup(int mode);
};

RPBoxSoundSettings::~RPBoxSoundSettings() {}
RPBoxSound::~RPBoxSound() {}

RPBoxSound::RPBoxSound() {
    RPSndAudioMgr::GetInstance()->configureMiniGame(1);
    mpSettings = new RPBoxSoundSettings();
    mpSettings->Setup(0);
}

void RPBoxSound::Reset() {
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) {
            mPlayers[i].position[j].x = RPUtlDohMath::VEC3_ZERO.x;
            mPlayers[i].position[j].y = RPUtlDohMath::VEC3_ZERO.y;
            mPlayers[i].position[j].z = RPUtlDohMath::VEC3_ZERO.z;
        }
    }
    mMode = 0;
}

void RPBoxSound::PlayFootstep(int player, int surface, f32 strength) {
    if (mMode == 2)
        return;
    if (lbl_804BF958->cameraChanger->mode != 4)
        mPlayers[player].spatial[0]->PlayFootstep(surface, strength);
    else
        mPlayers[player].actor->PlayFootstep(
            player == 0 ? RPBoxSoundActor::Left : RPBoxSoundActor::Right, surface, strength);
}

static const u32 sCrowd[] = {SE_LV_Kansei, SE_LV_Kansei2, SE_LV_Kansei3};
static const u32 sSmallCrowd[] = {
    SE_LV_Kansei_small, SE_LV_Kansei2_small, SE_LV_Kansei3_small
};

void RPBoxSound::HoldCrowd(u8 index, f32 volume) {
    if (lbl_804BF958->cameraChanger->type != 10)
        mpCrowd->HoldVolume(sCrowd[index], volume);
    else
        mpCrowd->HoldVolume(sSmallCrowd[index], volume);
}

// Provisional offsets for RPSndAudioMgr's private sound handles.
static inline nw4r::snd::SoundHandle* HandleAt(RPSndAudioMgr* audio, int offset) {
    return reinterpret_cast<nw4r::snd::SoundHandle*>(reinterpret_cast<u8*>(audio) + offset);
}

static inline void PlaySystem(RPSndAudioMgr* audio, u32 id) {
    if (reinterpret_cast<u8*>(audio)[0x970]) {
        const char* name = audio->getSoundArchive().GetSoundLabelString(id);
        if (name[7] == 'B' && name[8] == 'G' && name[9] == 'M')
            return;
    }
    audio->startSound(HandleAt(audio, 0x928), id);
}

static const u32 sReaction[] = {
    SE_TR_KanseiHit, SE_TR_KanseiHitMid, SE_TR_Kansei_Yaji,
    SE_TR_Kansei_Daikansei, SE_TR_Kansei_KnockoutDaikansei,
    SE_TR_Kansei_RoundFinish, SE_TR_Kansei_MatchFinish,
    SE_TR_Kansei_Down, SE_TR_Kansei_DownFukkatsu
};

void RPBoxSound::PlayCrowd(int index) {
    if (index < 5)
        mpCrowd->Play(sReaction[index]);
    else
        PlaySystem(RPSndAudioMgr::GetInstance(), sReaction[index]);
}

static const u32 sMeter[] = {
    SE_TR_DamageMeter_L, SE_TR_DamageMeter_R, SE_TR_DamageMeter_C,
    SE_TR_DamageMeter_L_Me, SE_TR_DamageMeter_R_Me, SE_TR_DamageMeter_C_Me,
    SE_TR_DamageMeter_Recover_L, SE_TR_DamageMeter_Recover_R, SE_TR_DamageMeter_Recover_C
};

void RPBoxSound::PlayMeter(int index) {
    RPSndAudioMgr* audio;
    u32 id = sMeter[index];
    audio = RPSndAudioMgr::GetInstance();
    PlaySystem(audio, id);
}

void RPBoxSound::HoldTraining() {
    if (lbl_804BF958->match->phase != 2)
        mpCrowd->Hold(SE_LV_TrainingEnv);
}

void RPBoxSound::StopStream(int frames) {
    nw4r::snd::SoundHandle* handle = HandleAt(RPSndAudioMgr::GetInstance(), 0x924);
    if (handle->IsAttachedSound())
        handle->Stop(frames);
}

void RPBoxSound::StopWave(int frames) {
    nw4r::snd::SoundHandle* handle = HandleAt(RPSndAudioMgr::GetInstance(), 0x92C);
    if (handle->IsAttachedSound())
        handle->Stop(frames);
}

void RPBoxSound::FadeCrowd() {
    mpCrowd->FadeAll(SE_TR_Kansei_KnockoutDaikansei);
}

void RPBoxSound::Exit() {
    RPSndAudioMgr::GetInstance()->changeScene();
}

void RPBoxSoundActor::stopSound(u32 id, int frames) {
    for (int i = 0; i < mHandleCount; ++i) {
        if (mSoundHandles[i].IsAttachedSound() && mSoundHandles[i].GetId() == id)
            mSoundHandles[i].Stop(frames);
    }
}

void RPBoxSoundActor::stopSound(unsigned int id, int frames) {
    for (int i = 0; i < mHandleCount; ++i) {
        if (mSoundHandles[i].IsAttachedSound() && mSoundHandles[i].GetId() == id)
            mSoundHandles[i].Stop(frames);
    }
}

void RPBoxSoundActor::stopSound(const char* name, int frames) {
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(name);
    if (id == 0xFFFFFFFF)
        return;
    for (int i = 0; i < mHandleCount; ++i) {
        if (mSoundHandles[i].IsAttachedSound() && mSoundHandles[i].GetId() == id)
            mSoundHandles[i].Stop(frames);
    }
}

void RPBoxSoundActor::stopAllSound(int frames) {
    for (int i = 0; i < mHandleCount; ++i) {
        if (mSoundHandles[i].IsAttachedSound())
            mSoundHandles[i].Stop(frames);
    }
}

void RPBoxSound3DActor::stopSound(u32 id, int frames) {
    for (int i = 0; i < mHandleCount; ++i) {
        if (mSoundHandles[i].IsAttachedSound() && mSoundHandles[i].GetId() == id)
            mSoundHandles[i].Stop(frames);
    }
}

void RPBoxSound3DActor::stopSound(unsigned int id, int frames) {
    for (int i = 0; i < mHandleCount; ++i) {
        if (mSoundHandles[i].IsAttachedSound() && mSoundHandles[i].GetId() == id)
            mSoundHandles[i].Stop(frames);
    }
}

void RPBoxSound3DActor::stopSound(const char* name, int frames) {
    u32 id = RPSndUtility::getPlayer()->GetSoundArchive().ConvertLabelStringToSoundId(name);
    if (id == 0xFFFFFFFF)
        return;
    for (int i = 0; i < mHandleCount; ++i) {
        if (mSoundHandles[i].IsAttachedSound() && mSoundHandles[i].GetId() == id)
            mSoundHandles[i].Stop(frames);
    }
}

void RPBoxSound3DActor::stopAllSound(int frames) {
    for (int i = 0; i < mHandleCount; ++i) {
        if (mSoundHandles[i].IsAttachedSound())
            mSoundHandles[i].Stop(frames);
    }
}

const nw4r::math::VEC3* RPBoxSound3DActor::get3DPosition(int index) {
    return &mSound3DActors[index]->GetPosition();
}

void RPBoxSound3DActor::set3DPosition(const nw4r::math::VEC3& pos) {
    for (int i = 0; i < 4; ++i)
        mSound3DActors[i]->SetPosition(pos);
}

// RPSndAudioActorBase currently keeps the volume interpolator private.
static inline RPSndMoveValueF32& VolumeOf(RPSndAudioActorBase* actor) {
    return *reinterpret_cast<RPSndMoveValueF32*>(reinterpret_cast<u8*>(actor) + 0x20);
}

static inline RPSndMoveValueF32& VolumeOf(RPBoxSound3DActor* actor) {
    return *reinterpret_cast<RPSndMoveValueF32*>(reinterpret_cast<u8*>(actor) + 0x30);
}

void RPBoxSoundActor::setActorVolume(f32 volume, int frames) {
    VolumeOf(this).moveValue(volume, frames);
}

void RPBoxSoundActor::update() {
    if (VolumeOf(this).update()) {
        for (int i = 0; i < mHandleCount; ++i) {
            if (mSoundHandles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seq(&mSoundHandles[i]);
                seq.SetTrackVolume(0xFFFF, *reinterpret_cast<f32*>(reinterpret_cast<u8*>(this) + 0x34));
            }
        }
    }
}

void RPBoxSound3DActor::setActorVolume(f32 volume, int frames) {
    VolumeOf(this).moveValue(volume, frames);
}

f32 RPBoxSound3DActor::getOuterVolume() {
    return VolumeOf(this).getValue();
}

void RPBoxSound3DActor::update() {
    if (VolumeOf(this).update()) {
        for (int i = 0; i < mHandleCount; ++i) {
            if (mSoundHandles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle seq(&mSoundHandles[i]);
                seq.SetTrackVolume(0xFFFF, *reinterpret_cast<f32*>(reinterpret_cast<u8*>(this) + 0x44));
            }
        }
    }
}
