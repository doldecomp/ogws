#ifndef RP_SPORTS_SOUND_BASE_H
#define RP_SPORTS_SOUND_BASE_H
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <egg/core/eggDisposer.h>

// Shared by the Golf and Baseball scene audio controllers.
class RPGolSoundBase : public EGG::Disposer {
public:
    RPGolSoundBase() {
        mpAudio = RPSndAudioMgr::GetInstance();
        mMode = -1;
    }
    virtual ~RPGolSoundBase() {}
    virtual void Setup(int mode);

protected:
    int mMode;
    RPSndAudioMgr* mpAudio;
};

#endif
