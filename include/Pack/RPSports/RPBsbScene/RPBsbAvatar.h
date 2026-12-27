#ifndef RP_BSB_AVATAR_H
#define RP_BSB_AVATAR_H
#include <Pack/RPSports/RPBsbScene/RPBsbSequenceManager.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <egg/math/eggMatrix.h>

class RPSysKokeshi;
class RPSysKokeshiGenInfo;
class RPSysKokeshiOverloadInfo;
class RPSportsFaceChanger;
class RPBsbSound3DActor;
class RPBsbPitchInput;
struct RPBsbPitchMotion;
struct RPBsbPitchLink;
struct RPBsbAvatarParams;

class RPBsbAvatar : public RPBsbStateMachine, public RP_DEBUG_STUB_1 {
public:
    RPBsbAvatar();
    virtual ~RPBsbAvatar();
    virtual void Configure();
    virtual void Load();
    virtual void Reset();
    virtual void Update(f32 step);
    virtual void Draw();
    virtual void UpdateVisibility();
    virtual void UpdateBallPos();
    virtual void UpdateKokeshi();

    void EntryRightHand();
    void EntryLeftHand();
    void EntryBody();
    void SetClothes(RPSysKokeshiOverloadInfo* info);
    void SetNormal();
    void Blink();
    void CreateFace();
    void VF_8025889C();
    void Mirror(nw4r::math::MTX34* mtx, int column);
    void SetPosition(const nw4r::math::VEC3* pos);
    nw4r::math::VEC3 GetPosition() const;
    void SetInput(RPBsbPitchInput* input);
    void SetBatterValue(int value);
    void BlendHead(const EGG::Matrix34f* src, EGG::Matrix34f* dst);
    void BlendHead(EGG::Matrix34f* dst);
    void UpdateBlend(f32 step);
    void CalcHeadTarget(const EGG::Matrix34f* src, EGG::Matrix34f* dst);
    void UpdateMotion(f32 step);
    void SetParams(const RPBsbAvatarParams* params);
    void SetModelTransform(const nw4r::math::VEC3* scale,
                           const nw4r::math::MTX34* transform);
    void SetTeam(int team, int remote);
    void SetPitchHand();
    void SetBatHand();
    void RegisterMotion(int index, const char* name, u16 handle);
    u16 LoadMotions();
    bool IsOfficial() const;
    const wchar_t* GetName() const;
    void SetGenInfo(RPSysKokeshiGenInfo* info);

protected:
    friend class RPBsbBatterManager;
    friend class RPBsbCtrl;
    friend struct RPBsbTrainingPitch;
    friend class RPBsbField;
    friend class RPBsbSequenceVs;

    int mUseOfficial;
    int mPlayerType;
    s32 mRank;
    int mIndex;
    RPSysKokeshi* mpKokeshi;
    RPSportsFaceChanger* mpFace;
    RPBsbPitchMotion* mpMotion;
    void* mpUnk4C;
    RPBsbPitchInput* mpInput;
    RPBsbPitchLink* mpLink;
    void* mpUnk58;
    RPBsbSound3DActor* mpSound;
    void* mpUnk60;
    RPBsbAvatarParams* mpParams;
    void* mpUnk68;
    int mBatterValue;
    nw4r::math::VEC3 mOffset;
    EGG::Matrix34f mTransform;
    EGG::Matrix34f mSecondary;
    nw4r::math::VEC3 mStartPosition;
    nw4r::math::VEC3 mRotation;
    bool mEnabled;
    u8 mLeftHanded;
    bool mCpu;
    u8 mViewNum;
    int mLeftWrist;
    int mRightWrist;
    int mChest;
    int mTeam;
    u32 mRemote;
    int mNumber;
    int mUnk110;
    int mUnk114;
    f32 mStep;
    int mStage;
    f32 mTimer;
    bool mRecovering;
    f32 mBlend;
    f32 mUnk12C;
    f32 mUnk130;
    f32 mUnk134;
    f32 mUnk138;
    f32 mUnk13C;
    f32 mUnk140;
    f32 mScale;
    nw4r::math::VEC3 mBallPos;
    bool mUpdateFace;
};
#endif
