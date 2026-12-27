#ifndef RP_BOX_CAMERA_MANAGER_H
#define RP_BOX_CAMERA_MANAGER_H
#include <Pack/RPSports/RPBoxScene/RPBoxMiiManager.h>

class RPBoxViewCamera;

class RPBoxCameraManager : public RPUtlDohObjBase {
public:
    RPBoxCameraManager();
    virtual ~RPBoxCameraManager();
    virtual void Create();
    virtual void LoadResource();
    virtual void Reset();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();

private:
    RPBoxViewCamera* mRing;
    RPBoxViewCamera* mMatch;
    RPBoxViewCamera* mCut;
    RPBoxViewCamera* mPlayers[2];
};
#endif
