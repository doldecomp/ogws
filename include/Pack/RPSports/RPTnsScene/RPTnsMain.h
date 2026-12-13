#ifndef RP_SPORTS_TNS_MAIN_H
#define RP_SPORTS_TNS_MAIN_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio.h>
#include <Pack/RPSingleton.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <egg/core.h>

//! @addtogroup rp_tns
//! @{

// Forward declarations
class RPTnsCameraMgr;
class RPTnsCourtMgr;
class RPTnsEffectMgr;
class RPTnsGameConfig;
class RPTnsModelMgr;
class RPTnsPlayerMgr;
class RPTnsSeqMgr;
class RPTnsUiMgr;

/**
 * @brief Sports Pack Tennis main manager
 */
class RPTnsMain : public RP_DEBUG_STUB_2 {
    RP_SINGLETON_DECL(RPTnsMain);

public:
    /**
     * @brief Base class for objects which configure the audio effects
     */
    class SndFxSetterBase : public EGG::Disposer {
    public:
        SndFxSetterBase() {
            mpAudioMgr = RPSndAudioMgr::instance();
            unk10 = -1;
        }
        virtual ~SndFxSetterBase() {} // at 0x8

        virtual void Apply(bool reset) = 0; // at 0xC

    protected:
        s32 unk10;                  // at 0x10
        RPSndAudioMgr* mpAudioMgr; // at 0x14
    };

    /**
     * @brief Applies the Tennis 3D audio and effect settings
     */
    class SndFxSetter : public SndFxSetterBase {
    public:
        virtual ~SndFxSetter() {} // at 0x8

        virtual void Apply(bool reset); // at 0xC
    };

    /**
     * @brief Tennis non-positional sound actor
     */
    class SndActor : public TRPSndAudioActor<6> {};

public:
    void Configure();
    void LoadResource();
    void Create();
    void Reset();
    void PreCalculate();
    void SubCalculate();
    void PostCalculate();
    void CalcView();
    void UserDraw();
    void pauseCallBack(bool enter);

    BOOL IsPaused() const {
        return mIsPaused;
    }

    RPTnsCameraMgr* GetCameraMgr() const {
        return mpCameraMgr;
    }
    RPTnsPlayerMgr* GetPlayerMgr() const {
        return mpPlayerMgr;
    }
    RPTnsCourtMgr* GetCourtMgr() const {
        return mpCourtMgr;
    }
    RPTnsEffectMgr* GetEffectMgr() const {
        return mpEffectMgr;
    }
    RPTnsUiMgr* GetUiMgr() const {
        return mpUiMgr;
    }

private:
    f32 unk4;                          // at 0x4
    s32 mWaitTimer;                    // at 0x8
    s32 mWaitRequest;                  // at 0xC
    BOOL mIsPaused;                    // at 0x10
    RPTnsCameraMgr* mpCameraMgr;       // at 0x14
    RPTnsPlayerMgr* mpPlayerMgr;       // at 0x18
    RPTnsCourtMgr* mpCourtMgr;         // at 0x1C
    RPTnsGameConfig* mpConfig;         // at 0x20
    RPTnsSeqMgr* mpSeqMgr;             // at 0x24
    RPTnsModelMgr* mpModelMgr;         // at 0x28
    RPTnsEffectMgr* mpEffectMgr;       // at 0x2C
    RPTnsUiMgr* mpUiMgr;               // at 0x30
    UNKWORD unk34;                     // at 0x34
    SndFxSetterBase* mpSndFxSetter;    // at 0x38
    SndActor* mpSndActor;              // at 0x3C
};

//! @}

#endif
