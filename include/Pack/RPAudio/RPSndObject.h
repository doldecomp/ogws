#ifndef RP_AUDIO_SND_OBJECT_H
#define RP_AUDIO_SND_OBJECT_H
#include <Pack/types_pack.h>

#include <Pack/RPAssert.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndMoveParam.h>
#include <Pack/RPAudio/RPSndSpeakerMgr.h>
#include <Pack/RPAudio/RPSndUtility.h>

#include <egg/audio.h>
#include <egg/core.h>

#include <nw4r/snd.h>
#include <nw4r/ut.h>

//! @addtogroup rp_audio
//! @{

/******************************************************************************
 *
 * RPSndAudioActorBase
 *
 ******************************************************************************/

/**
 * @brief Base class for managed audio actors
 */
class RPSndAudioActorBase : public EGG::Disposer {
    friend class RPSndObjMgr;

public:
    RPSndAudioActorBase(UNKWORD arg0) {
        mIsSilenced = false;
        WORD_0x14 = arg0;
        nw4r::ut::List_Append(&sActorList, this);
    }

    virtual ~RPSndAudioActorBase() { // at 0x8
        nw4r::ut::List_Remove(&sActorList, this);
    }

    virtual void stopSound(u32 id, int frames) = 0;            // at 0xC
    virtual void stopSound(unsigned int id, int frames) = 0;   // at 0x10
    virtual void stopSound(const char* pName, int frames) = 0; // at 0x14
    virtual void stopAllSound(int frames) = 0;                 // at 0x18

    virtual void setActorVolume(f32 volume, int frames) = 0; // at 0x1C
    virtual void update() = 0;                               // at 0x20

    static void initList() {
        NW4R_UT_LIST_INIT(sActorList, RPSndAudioActorBase);
    }

    static nw4r::ut::List& getActorList() {
        return sActorList;
    }

protected:
    bool mIsSilenced;  // at 0x10
    UNKWORD WORD_0x14; // at 0x14

public:
    NW4R_UT_LIST_LINK_DECL(); // at 0x18

protected:
    RPSndMoveValueF32 mVolume; // at 0x20

private:
    static nw4r::ut::List sActorList;
};

/******************************************************************************
 *
 * TRPSndAudioHandles
 *
 ******************************************************************************/

template <int N> class TRPSndAudioHandles {
public:
    TRPSndAudioHandles() {
        mHandleCount = N;
        unkC = N;
    }

    ~TRPSndAudioHandles() {
        mHandleCount = 0;
        unkC = 0;
    }

    virtual f32 getOuterVolume() {
        return 1.0f;
    } // at 0x8

    virtual f32 getOuterPitch() {
        return 1.0f;
    } // at 0xC

protected:
    nw4r::snd::SoundHandle* getHandle(int index) {
#line 159
        RP_ASSERT(index<mHandleCount);

        if (index < mHandleCount) {
            if (mSoundHandles[index].IsAttachedSound()) {
                mSoundHandles[index].Stop(0);
            }
            return &mSoundHandles[index];
        }

        return NULL;
    }

    f32 getInnerVolume() const {
        return 1.0f;
    }
    f32 getInnerPitch() const {
        return 1.0f;
    }

    void setHandleParam(nw4r::snd::SoundHandle* pHandle) {
        if (pHandle != NULL) {
            pHandle->SetVolume(getInnerVolume() * getOuterVolume(), 0);
        }

        if (pHandle != NULL) {
            pHandle->SetPitch(getInnerPitch() * getOuterPitch());
        }
    }

    nw4r::snd::SoundHandle* findFreeHandle() {
        for (int i = 0; i < mHandleCount; i++) {
            if (!mSoundHandles[i].IsAttachedSound()) {
                return &mSoundHandles[i];
            }
        }

        return NULL;
    }

    nw4r::snd::SoundHandle* findHandle(u32 id) {
        for (int i = 0; i < mHandleCount; i++) {
            if (mSoundHandles[i].IsAttachedSound() &&
                mSoundHandles[i].GetId() == id) {
                return &mSoundHandles[i];
            }
        }

        return NULL;
    }

protected:
    s32 mHandleCount;
    s32 unkC;
    nw4r::snd::SoundHandle mSoundHandles[N];
};

/******************************************************************************
 *
 * TRPSndAudioActorBaseWithHandles
 *
 ******************************************************************************/

template <int N1, int N2>
class TRPSndAudioActorBaseWithHandles : public RPSndAudioActorBase,
                                        public TRPSndAudioHandles<N1 + N2> {
public:
    TRPSndAudioActorBaseWithHandles(UNKWORD arg0) : RPSndAudioActorBase(arg0) {}

    virtual const nw4r::math::VEC3* get3DPosition(int /* idx */) { // at 0x10
        return NULL;
    }
};

/******************************************************************************
 *
 * TRPSndAudioActor
 *
 ******************************************************************************/

/**
 * @brief Audio actor which owns a fixed number of sound handles
 *
 * @tparam N Sound handle count
 */
template <int N>
class TRPSndAudioActor : public TRPSndAudioActorBaseWithHandles<N, 0> {
public:
    TRPSndAudioActor() : TRPSndAudioActorBaseWithHandles<N, 0>(1) {}
    virtual ~TRPSndAudioActor() {} // at 0x8

    virtual void stopSound(u32 id, int frames) { // at 0xC
        for (int i = 0; i < this->mHandleCount; i++) {
            if (this->mSoundHandles[i].IsAttachedSound() &&
                this->mSoundHandles[i].GetId() == id) {
                this->mSoundHandles[i].Stop(frames);
            }
        }
    }
    virtual void stopSound(unsigned int id, int frames) { // at 0x10
        for (int i = 0; i < this->mHandleCount; i++) {
            if (this->mSoundHandles[i].IsAttachedSound() &&
                this->mSoundHandles[i].GetId() == id) {
                this->mSoundHandles[i].Stop(frames);
            }
        }
    }
    virtual void stopSound(const char* pName, int frames) { // at 0x14
        u32 id = getSoundId(pName);
        if (id == -1) {
            return;
        }

        for (int i = 0; i < this->mHandleCount; i++) {
            if (this->mSoundHandles[i].IsAttachedSound() &&
                this->mSoundHandles[i].GetId() == id) {
                this->mSoundHandles[i].Stop(frames);
            }
        }
    }

    virtual void stopAllSound(int frames) { // at 0x18
        for (int i = 0; i < this->mHandleCount; i++) {
            if (this->mSoundHandles[i].IsAttachedSound()) {
                this->mSoundHandles[i].Stop(frames);
            }
        }
    }

    virtual void setActorVolume(f32 volume, int frames) { // at 0x1C
        this->mVolume.moveValue(volume, frames);
    }

    virtual void update() { // at 0x20
        if (!this->mVolume.doUpdate()) {
            return;
        }

        for (int i = 0; i < this->mHandleCount; i++) {
            if (this->mSoundHandles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle handle(&this->mSoundHandles[i]);
                handle.SetTrackVolume(0xFFFF, this->mVolume.getValue());
            }
        }
    }

    virtual void calc() { // at 0x14
        if (!this->mVolume.doUpdate()) {
            return;
        }

        for (int i = 0; i < this->mHandleCount; i++) {
            if (this->mSoundHandles[i].IsAttachedSound()) {
                nw4r::snd::SeqSoundHandle handle(&this->mSoundHandles[i]);
                handle.SetTrackVolume(0xFFFF, this->mVolume.getValue());
            }
        }
    }

    virtual nw4r::snd::SoundHandle* startSound(u32 id) { // at 0x18
        if (this->mIsSilenced) {
            return NULL;
        }

        nw4r::snd::SoundHandle* pHandle = this->findFreeHandle();
        if (pHandle != NULL) {
            getStartable().StartSound(pHandle, id);
            this->setHandleParam(pHandle);
            setRemoteSendDefault(pHandle, getUserParam(id));
            return pHandle;
        }

        return NULL;
    }

    virtual nw4r::snd::SoundHandle*
    startSoundWithRemotePlayer(u32 id, u32 playerFlag) { // at 0x1C
        if (this->mIsSilenced) {
            return NULL;
        }

        nw4r::snd::SoundHandle* pHandle = this->findFreeHandle();
        if (pHandle != NULL) {
            getStartable().StartSound(pHandle, id);
            this->setHandleParam(pHandle);
            setRemoteSend(pHandle, playerFlag, getUserParam(id));
            return pHandle;
        }

        return NULL;
    }

    virtual nw4r::snd::SoundHandle* startSound(u32 id, int index) { // at 0x20
        if (this->mIsSilenced) {
            return NULL;
        }

        nw4r::snd::SoundHandle* pHandle = this->getHandle(index);
        if (pHandle != NULL) {
            getStartable().StartSound(pHandle, id);
            this->setHandleParam(pHandle);
            setRemoteSendDefault(pHandle, getUserParam(id));
            return pHandle;
        }

        return NULL;
    }

    virtual nw4r::snd::SoundHandle* holdSound(u32 id) { // at 0x24
        nw4r::snd::SoundHandle* pHandle = this->findHandle(id);
        if (pHandle == NULL) {
            if (this->mIsSilenced) {
                return NULL;
            }

            pHandle = this->findFreeHandle();
        }

        if (pHandle != NULL) {
            getStartable().HoldSound(pHandle, id);
            setRemoteSendDefault(pHandle, getUserParam(id));
            return pHandle;
        }

        return NULL;
    }

    virtual nw4r::snd::SoundHandle* holdSound(unsigned int id) { // at 0x28
        nw4r::snd::SoundHandle* pHandle = this->findHandle(id);
        if (pHandle == NULL) {
            if (this->mIsSilenced) {
                return NULL;
            }

            pHandle = this->findFreeHandle();
        }

        if (pHandle != NULL) {
            getStartable().HoldSound(pHandle, id);
            setRemoteSendDefault(pHandle, getUserParam(id));
            return pHandle;
        }

        return NULL;
    }

    virtual nw4r::snd::SoundHandle* holdSound(const char* pName) { // at 0x2C
        u32 id = getSoundId(pName);
        if (id != -1) {
            nw4r::snd::SoundHandle* pHandle = this->findHandle(id);
            if (pHandle == NULL) {
                if (this->mIsSilenced) {
                    return NULL;
                }

                pHandle = this->findFreeHandle();
            }

            if (pHandle != NULL) {
                getStartable().HoldSound(pHandle, id);
                setRemoteSendDefault(pHandle, getUserParam(pName));
                return pHandle;
            }
        }

        return NULL;
    }

    virtual nw4r::snd::SoundHandle*
    holdSoundWithRemotePlayer(u32 id, u32 playerFlag) { // at 0x30
        nw4r::snd::SoundHandle* pHandle = this->findHandle(id);
        if (pHandle == NULL) {
            if (this->mIsSilenced) {
                return NULL;
            }

            pHandle = this->findFreeHandle();
        }

        if (pHandle != NULL) {
            getStartable().HoldSound(pHandle, id);
            setRemoteSend(pHandle, playerFlag, getUserParam(id));
            return pHandle;
        }

        return NULL;
    }

    virtual nw4r::snd::SoundHandle*
    holdSoundWithRemotePlayer(const char* pName, u32 playerFlag) { // at 0x34
        u32 id = getSoundId(pName);
        if (id != -1) {
            nw4r::snd::SoundHandle* pHandle = this->findHandle(id);
            if (pHandle == NULL) {
                if (this->mIsSilenced) {
                    return NULL;
                }

                pHandle = this->findFreeHandle();
            }

            if (pHandle != NULL) {
                getStartable().HoldSound(pHandle, id);
                setRemoteSend(pHandle, playerFlag, getUserParam(pName));
                return pHandle;
            }
        }

        return NULL;
    }

    virtual nw4r::snd::SoundHandle* prepareSound(u32 id) { // at 0x38
        if (this->mIsSilenced) {
            return NULL;
        }

        nw4r::snd::SoundHandle* pHandle = this->findFreeHandle();
        if (pHandle != NULL) {
            getStartable().PrepareSound(pHandle, id);
            this->setHandleParam(pHandle);
            setRemoteSendDefault(pHandle, getUserParam(id));
            return pHandle;
        }

        return NULL;
    }

    virtual nw4r::snd::SoundHandle* prepareSound(u32 id, int index) { // at 0x3C
        if (this->mIsSilenced) {
            return NULL;
        }

        nw4r::snd::SoundHandle* pHandle = this->getHandle(index);
        if (pHandle != NULL) {
            getStartable().PrepareSound(pHandle, id);
            this->setHandleParam(pHandle);
            setRemoteSendDefault(pHandle, getUserParam(id));
            return pHandle;
        }

        return NULL;
    }

    virtual f32 getOuterVolume() { // at 0x40
        return this->mVolume.getValue();
    }

private:
    static nw4r::snd::SoundStartable& getStartable() {
        return *RPSndUtility::getPlayer();
    }

    static u32 getSoundId(const char* pName) {
        return RPSndUtility::getPlayer()
            ->GetSoundArchive()
            .ConvertLabelStringToSoundId(pName);
    }

    static u32 getUserParam(u32 id) {
        return RPSndAudioMgr::instance()->getUserParam(
            RPSndUtility::getPlayer()->GetSoundArchive(), id);
    }

    static u32 getUserParam(const char* pName) {
        u32 id = getSoundId(pName);

        u32 param = 0;
        if (id != -1) {
            param = getUserParam(id);
        }

        return param;
    }

    void setRemoteSendDefault(nw4r::snd::SoundHandle* pHandle, u32 param) {
        if ((param & 0xFFFF0000) == 0) {
            return;
        }

        f32 mainOut = ((param >> 16) & 0x7F) / 127.0f;
        f32 muteOut = ((param >> 8) & 0x7F) / 127.0f;
        f32 remoteOut = (param >> 24) / 127.0f;

        RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, mPlayerFlag, mainOut,
                                                   remoteOut, muteOut);
    }

    static void setRemoteSend(nw4r::snd::SoundHandle* pHandle, u32 playerFlag,
                              u32 param) {
        if ((param & 0xFFFF0000) == 0) {
            return;
        }

        f32 mainOut = ((param >> 16) & 0x7F) / 127.0f;
        f32 muteOut = ((param >> 8) & 0x7F) / 127.0f;
        f32 remoteOut = (param >> 24) / 127.0f;

        RPSndSpeakerMgr::instance()->setRemoteSend(pHandle, playerFlag, mainOut,
                                                   remoteOut, muteOut);
    }

private:
    u32 mPlayerFlag; // at 0x60
};

/******************************************************************************
 *
 * TRPSndAudio3DActor
 *
 ******************************************************************************/

template <int N>
class TRPSndAudio3DActor : public EGG::AudioSoundActorBaseWithCamera<N> {
public:
    TRPSndAudio3DActor(nw4r::snd::SoundArchivePlayer& rPlayer) {
        for (int i = 0; i < N; i++) {
#line 375
            EGG_ASSERT(smCommon3DManager[i]);

            mSound3DActors[i] =
                new nw4r::snd::Sound3DActor(rPlayer, *smCommon3DManager[i]);
        }
    }

protected:
    nw4r::snd::Sound3DActor* mSound3DActors[N];
};

/******************************************************************************
 *
 * TRPSndObject
 *
 ******************************************************************************/

template <int N>
class TRPSndObject : public TRPSndAudio3DActor<N>,
                     public TRPSndAudioActorBaseWithHandles<N, N> {
public:
    enum RemoteFlag {
        FLAG_REMOTE_1 = 1 << 0,
        FLAG_REMOTE_2 = 1 << 1,
        FLAG_REMOTE_3 = 1 << 2,
        FLAG_REMOTE_4 = 1 << 3,

        FLAG_REMOTE_ALL =
            FLAG_REMOTE_1 | FLAG_REMOTE_2 | FLAG_REMOTE_3 | FLAG_REMOTE_4
    };

public:
    TRPSndObject(nw4r::snd::SoundArchivePlayer& rPlayer,
                 nw4r::snd::Sound3DManager& /* rManager */,
                 u32 remoteFlag = FLAG_REMOTE_ALL)
        : TRPSndAudio3DActor<N>(rPlayer),
          TRPSndAudioActorBaseWithHandles<N, N>(0),
          BOOL_0x7C(false),
          mRemoteFlag(remoteFlag) {}

    virtual const nw4r::math::VEC3* get3DPosition(int idx);   // at 0x10
    virtual void set3DPosition(const nw4r::math::VEC3& rPos); // at 0x14

    virtual void calc();   // at 0x18
    virtual void update(); // at 0x1C

    virtual nw4r::snd::SoundHandle* startSoundWithRemotePlayer(u32, u32,
                                                               s32); // at 0x20
    virtual nw4r::snd::SoundHandle*
    startSoundWithRemotePlayer(unsigned int, u32, s32); // at 0x24
    virtual nw4r::snd::SoundHandle* startSoundWithRemotePlayer(const char*, u32,
                                                               s32); // at 0x28

    virtual nw4r::snd::SoundHandle* startSound(u32 id,
                                               u32 handle = 0); // at 0x20
    virtual nw4r::snd::SoundHandle* startSound(unsigned int id,
                                               u32 handle = 0); // at 0x24

    virtual void stopSound(u32 id, int frames);            // at 0xC
    virtual void stopSound(unsigned int id, int frames);   // at 0x10
    virtual void stopSound(const char* pName, int frames); // at 0x14
    virtual void stopAllSound(int frames);                 // at 0x18

    virtual void setActorVolume(f32 volume, int frames); // at 0x1C

    // TODO.... more virtual functions....

private:
    bool BOOL_0x7C;
    u32 mRemoteFlag;
};

//! Shorthand for default specialization
typedef TRPSndObject<RP_MAX_CONTROLLERS> RPSndObject;

/******************************************************************************
 *
 * RPSndObjMgr
 *
 ******************************************************************************/

/**
 * @brief Sound object/actor manager
 */
class RPSndObjMgr {
public:
    /**
     * @brief Fades out all active sounds in the specified number of frames
     *
     * @param frames Fade out time
     */
    static void stopAllActorSound(int frames);

    /**
     * @brief Updates the state of all active sounds
     */
    static void update() {
        RP_NW4R_LIST_FOREACH (RPSndAudioActorBase, it,
                              RPSndAudioActorBase::sActorList) {
            if (it->mVolume.getFrame() > 0) {
                it->update();
            }
        }
    }
};

//! @}

#endif
