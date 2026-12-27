#ifndef RP_GOL_AUDIO_H
#define RP_GOL_AUDIO_H

#include <Pack/RPAudio/RPSndAudioMgr.h>

namespace RPGolAudio {
// Golf uses the unsigned int overload of startSound (vtable offset 0xB8).
// The existing u32 remote helper dispatches through 0xB4 instead.
inline void PlayRemote(unsigned int id, u32 playerFlag) {
    RPSndAudioMgr* audio = RPSndAudioMgr::GetInstance();
    // Provisional access to RPSndAudioMgr::mHandleSystemSe.
    nw4r::snd::SoundHandle* handle = reinterpret_cast<nw4r::snd::SoundHandle*>(
        reinterpret_cast<u8*>(audio) + 0x928);
    if (audio->startSound(handle, id))
        audio->setRemote(playerFlag);
}
} // namespace RPGolAudio

#endif
