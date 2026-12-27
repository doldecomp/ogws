#ifndef RP_BSB_TRAINING_H
#define RP_BSB_TRAINING_H
#include <Pack/RPSports/RPBsbScene/RPBsbCtrl.h>
#include <Pack/RPSports/RPBsbScene/RPBsbAvatar.h>
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceBase.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>

class RPBsbTrainingBatter : public RPBsbAvatar {
public:
    RPBsbTrainingBatter();
    virtual ~RPBsbTrainingBatter();
    void InitPlayer(int player) {
        mPlayerType = 0;
        SetTeam(player, RPSportsPlayerMgr::GetInstance()->GetChannel(player));
        mUnk114 = 0;
        Configure();
    }
    void SetStart(const nw4r::math::VEC3& pos) {
        mStartPosition.x = pos.x;
        mStartPosition.y = pos.y;
        mStartPosition.z = pos.z;
    }
    void SetHand(u8 left) { mLeftHanded = left; }

    u8 unk155[0x280 - 0x155];
    u8 GetHand() const { return mLeftHanded; }

    bool hit;
    u8 unk281;
    bool enabled;
    u8 unk283;
    bool flag284;
    u8 unk285;
    bool flag286;
    u8 unk287[0x28C - 0x287];
    f32 rangeX;
    f32 rangeY;
    f32 rangeZ;
    f32 frame;
    f32 rate;
    u8 unk2A0[8];
    void* bat;
    u8 unk2AC[0x4F0 - 0x2AC];
};

struct RPBsbPitchView {
    RPBsbPitchView();
    u8 unk0[0xEC];
    void* camera;
    RPBsbSequenceBase* owner;
    u8 unkF4[0x180 - 0xF4];
    struct GameScore* score;
    u32 unk184;
    u32 flags;
};

#endif
