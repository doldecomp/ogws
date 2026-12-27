#ifndef RP_GOL_CLUB_MANAGER_H
#define RP_GOL_CLUB_MANAGER_H
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
class RPGolBall;
class RPGolSound3DActor;
class RPSysEffect;
class RPGolClubRumble;
class RPGolClubManagerBase : public RP_DEBUG_STUB_1 {};
class RPGolClubManager : public RPGolClubManagerBase {
public:
    static void DestroyInstance();
    virtual ~RPGolClubManager();
    void LoadResource();
    void Reset();
    void StartHole();
    void PlaySwing(f32 power, u16 surface);
    static f32 GetRange();
    static RPGolModel* GetModel(bool next);
    void SetDrawGroup(u8 group);
    void StopSound(int frames);
    void ResetSamples();
    void BuildSearchOrder();
    f32 ClampPower(f32 power, u16 surface);
    f32 GetSamplePower(u16 surface);
    static f32 GetClubScale();
    void StartOverRumble();
    RPGolClub* Current() const {
        return clubs[index];
    }
    void UpdateLayout();
    RPGolSound3DActor* sound;
    RPSysEffect* effect;
    RPGolClub* clubs[4];
    int index;
    RPGolClubRumble* rumble;
    f32 samples[257];
    f32* center;
    f32 results[257];
    f32 errors[267];
    int order[257];
    int lower[257];
    int upper[257];
    int best;
    f32 error;
    int sample;
    RPGolBall* ball;
};
extern RPGolClubManager* lbl_804BF900;
#endif
