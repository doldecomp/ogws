#ifndef RP_BSB_FIELDER_H
#define RP_BSB_FIELDER_H
#include <Pack/RPSports/RPBsbScene/RPBsbAvatar.h>

class RPBsbFielder : public RPBsbAvatar {
public:
    RPBsbFielder();
    virtual ~RPBsbFielder();
    virtual void Configure();
    virtual void Load();
    virtual void Reset();
    void LoadEquipment() DECOMP_DONT_INLINE;
    f32 GetErrorRate() const DECOMP_DONT_INLINE;
    bool CheckError(f32 chance) const;
    void UpdateBallDirection();
    bool CheckGlove(int requireInPlay);
    virtual void ResetTransform();
    virtual void VF_0x48();
    virtual bool IsReady();
    virtual bool VF_0x50();
    virtual bool VF_0x54();
    virtual bool VF_0x58();
    virtual bool VF_0x5C();
    virtual bool VF_0x60();
    nw4r::math::VEC3 GetBasePosition() const DECOMP_DONT_INLINE;
    nw4r::math::VEC3 GetVelocity() const DECOMP_DONT_INLINE;

    nw4r::math::VEC3 GetFieldPosition(int index) const;
    void PlayCatchSound();
    void ScheduleCatch();
    void StopEffects();
    void StartEffects(int force);
    void UpdateGlove();
    nw4r::math::VEC3 GetHandOffset() const DECOMP_DONT_INLINE;
    f32 GetPositionScale() const;
    void StartMotion5();
    void BlendMotion3();
    void BlendMotion2();
    void BlendMotion0();
    void StartMotion0();
    void StartMotion1();
    void ResetMotion();
    void SetTargetB(const nw4r::math::VEC3* pos, f32 time);
    void SetTargetA(const nw4r::math::VEC3* pos, f32 time);
    bool IsGloveLow() const;
    bool IsRunning() const;
    bool IsRunnerVisible() const;
    bool CheckMove();
    bool IsInfielder() const;
    void AdvanceRunner(int bases);
    void ResetMove();
    void StopMove();
    void MoveTo(const nw4r::math::VEC3* pos, int mode);
    void SavePosition();
    void ResetOffset();
    void SetSpeed(f32 speed, f32 scale);

protected:
    friend class RPBsbFielderManager;
    friend class RPBsbField;
    friend class RPBsbFielderSequence;
    friend class RPBsbRunnerManager;

    u8 unk155[0x164 - 0x155];
    nw4r::math::VEC3 mVelocity;
    EGG::Vector3f mRunnerOffset;
    nw4r::math::VEC3 mPrevPosition;
    nw4r::math::VEC3 mDestination;
    nw4r::math::VEC3 mTargetA;
    nw4r::math::VEC3 mTargetB;
    nw4r::math::VEC3 mTargetC;
    nw4r::math::VEC3 mBasePos;
    nw4r::math::VEC3 mLastPosition;
    nw4r::math::VEC3 mEffectOffset;
    nw4r::math::MTX34 mGloveTransform;
    u8 unk20C[12];
    nw4r::math::VEC3 mUnk218;
    f32 mSpeed;
    f32 mTimeA;
    f32 mTimeB;
    class RPBsbFielderSequence* mpMove;
    u8 unk234[4];
    class RPBsbFielderEffect* mpEffectA;
    RPBsbFielderEffect* mpEffectB;
    u8 unk240[8];
    bool mEffectsActive;
    int mEffectType;
    class RPBsbCatchTimer* mpCatchTimer;
    u8 unk254[4];
    class RPUtlModelSimpleBase* mpGlove;
    nw4r::math::MTX34 mJointMtx;
    class RPBsbGlove* mpMask;
    RPBsbGlove* mpProtector;
    nw4r::math::MTX34 mEquipmentMtx[6];
    nw4r::math::VEC3 mUnk3B4;
    nw4r::math::VEC3 mUnk3C0;
    nw4r::math::VEC3 mUnk3CC;
    f32 mUnk3D8;
    f32 mUnk3DC;
    bool mFlag3E0, mFlag3E1;
    f32 mUnk3E4;
    f32 mUnk3E8;
    int mUnk3EC;
    int mUnk3F0;
    int mUnk3F4;
    f32 mUnk3F8;
    bool mDirty;
    bool mFlag3FD;
    bool mFlag3FE;
    bool mFlag;
    int mDistanceRank;
    int mAngleRank;
    bool mFlag408;
    bool mFlag409;
    u8 unk40A[2];
    int mBase;
    int mUnk410;
};
#endif
