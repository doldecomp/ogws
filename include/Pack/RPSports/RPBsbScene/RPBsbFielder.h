#ifndef RP_BSB_FIELDER_H
#define RP_BSB_FIELDER_H
#include <Pack/RPSports/RPBsbScene/RPBsbAvatar.h>

class RPBsbFielder : public RPBsbAvatar {
public:
    RPBsbFielder();
    virtual ~RPBsbFielder();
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

protected:
    friend class RPBsbFielderManager;
    friend class RPBsbField;
    friend class RPBsbRunnerManager;

    u8 unk155[0x164 - 0x155];
    nw4r::math::VEC3 mVelocity;
    EGG::Vector3f mRunnerOffset;
    u8 unk17C[0x1B8 - 0x17C];
    nw4r::math::VEC3 mBasePos;
    u8 unk1C4[0x258 - 0x1C4];
    class RPUtlModelSimpleBase* mpGlove;
    nw4r::math::MTX34 mJointMtx;
    u8 unk28C[0x3FC - 0x28C];
    bool mDirty;
    u8 unk3FD[2];
    bool mFlag;
    int mDistanceRank;
    int mAngleRank;
    int mUnk408;
    int mBase;
    int mUnk410;
};
#endif
