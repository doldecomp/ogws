#ifndef RP_GOL_AVATAR_H
#define RP_GOL_AVATAR_H
#include <Pack/RPGraphics/IRPGrpModelCallback.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSports/RPGolScene/RPGolMain.h>

struct RPGolModel;
class RPSportsFaceChanger;

class RPGolAvatar : public RPGolMainBase, public RPSysKokeshi, public IRPGrpModelCallback {
public:
    RPGolAvatar(const RPSysKokeshiGenInfo* info);
    virtual ~RPGolAvatar();
    virtual void EditWorldMtx(RPGrpModel* model);

    void SetReverseCulling(int reverse);
    void ClearBlends();
    void SetFrame(f32 frame);
    void SetBlend(f32 blend) { mUnkCC = blend; }
    void SetJointTransform(const nw4r::math::MTX34& transform);
    void PlayRemotePairA();
    void PlayRemotePairB();

private:
    RPGolModel* mpBody; // at 0xBC
    RPGolModel* mpHead;
    RPGolModel* mpHand;
    RPSportsFaceChanger* mpFace;
    f32 mUnkCC;
    nw4r::math::MTX34 mJoint; // at 0xD0
};

#endif
