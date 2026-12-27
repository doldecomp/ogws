#ifndef RP_GOL_SWING_H
#define RP_GOL_SWING_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <nw4r/math.h>
struct RPGolSwingBase : public RP_DEBUG_STUB_1 {};
struct RPGolSwingHistory {
    nw4r::math::VEC2* items;
    int count, index;
    explicit RPGolSwingHistory(int n) DECOMP_DONT_INLINE;
};
struct RPGolShotData : public RPGolSwingBase {
    RPGolShotData();
    virtual ~RPGolShotData();
    static void ConfigureControllers();
    void ResetPlayer(u8 id);
    void Reset();
    bool IsSteady() const;
    inline void ResetAll();
    void ConfigureClub() DECOMP_DONT_INLINE;
    void ClearSamples() DECOMP_DONT_INLINE;
    void ResetMotion() DECOMP_DONT_INLINE;
    void ForceShot();
    f32 GetPower(int force) const;
    static void CreateEffects();
    void StartEffects();
    static void EnableEffects();
    void StopEffects();
    void Finish();
    bool IsFinished() const;
    f32 frame, unk08, power, finalPower, scale;
    f32 samples[10];
    bool forced;
    u8 unk41[7];
    f32 params[17];
    int count1, count2, count3;
    f32 unk98;
    RPGolSwingHistory history;
    u8 player;
    f32 motion[16];
    f32 values[7];
    u8 unk108[0x188 - 0x108];
    int unk188, timer;
    bool unk190;
    f32 unk194, unk198, unk19c, unk1a0;
    int state;
    f32 unk1a8, unk1ac, unk1b0, unk1b4, unk1b8;
    int unk1bc;
};
#endif
