#include <Pack/RPSports/RPSportsCommon/RPSportsBodyManager.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPGraphics/RPGrpModel.h>

const u16 RPSportsBodyManager::sFriendStart = 12;
const char* RPSportsBodyManager::spClothesFile = "G3D/clothes.brres";

namespace {
struct Clothes {
    const char* a;
    const char* b;
};

static Clothes sClothes[][2] = {
    {{"body_tex00_a", "body_tex00_b"}, {"body_tex00_a", "body_tex00_b"}},
    {{"body_tex01_a", "body_tex01_b"}, {"body_tex01_a", "body_tex01_b"}},
    {{"body_tex02_a", "body_tex02_b"}, {"body_tex02_a", "body_tex02_b"}},
    {{"body_tex03_a", "body_tex03_b"}, {"body_tex03_a", "body_tex03_b"}},
    {{"body_tex04_a", "body_tex04_b"}, {"body_tex04_a", "body_tex04_b"}},
    {{"body_tex05_a", "body_tex05_b"}, {"body_tex05_a", "body_tex05_b"}},
    {{"body_tex06_a", "body_tex06_b"}, {"body_tex06_a", "body_tex06_b"}},
    {{"body_tex07_a", "body_tex07_b"}, {"body_tex07_a", "body_tex07_b"}},
    {{"body_tex08_a", "body_tex08_b"}, {"body_tex09_a", "body_tex09_b"}},
    {{"body_tex09_a", "body_tex09_b"}, {"body_tex09_a", "body_tex09_b"}},
    {{"body_tex10_a", "body_tex10_b"}, {"body_tex10_a", "body_tex10_b"}},
    {{"body_tex11_a", "body_tex11_b"}, {"body_tex11_a", "body_tex11_b"}},
    {{"body_tex50_a", "body_tex50_b"}, {"body_tex50_a", "body_tex50_b"}},
    {{"body_tex51_a", "body_tex51_b"}, {"body_tex51_a", "body_tex51_b"}},
    {{"body_tex52_a", "body_tex52_b"}, {"body_tex52_a", "body_tex52_b"}},
    {{"body_tex53_a", "body_tex53_b"}, {"body_tex53_a", "body_tex53_b"}},
    {{"body_tex54_a", "body_tex54_b"}, {"body_tex54_a", "body_tex54_b"}},
    {{"body_tex55_a", "body_tex55_b"}, {"body_tex55_a", "body_tex55_b"}},
    {{"body_tex56_a", "body_tex56_b"}, {"body_tex56_a", "body_tex56_b"}},
    {{"body_tex57_a", "body_tex57_b"}, {"body_tex57_a", "body_tex57_b"}},
    {{"body_tex58_a", "body_tex58_b"}, {"body_tex58_a", "body_tex58_b"}},
    {{"body_tex59_a", "body_tex59_b"}, {"body_tex59_a", "body_tex59_b"}},
    {{"body_tex60_a", "body_tex60_b"}, {"body_tex60_a", "body_tex60_b"}},
    {{"body_tex61_a", "body_tex61_b"}, {"body_tex61_a", "body_tex61_b"}},
};

static const char* sBodies[][2] = {
    {"G3D/ava_bodyA0.brres", "G3D/ava_bodyB0.brres"},
    {"G3D/ava_bodyA0.brres", "G3D/ava_bodyA0.brres"},
    {"G3D/ava_bodyA1.brres", "G3D/ava_bodyB1.brres"},
    {"G3D/ava_bodyA1.brres", "G3D/ava_bodyA1.brres"},
    {"G3D/ava_bodyA2.brres", "G3D/ava_bodyB2.brres"},
    {"G3D/ava_bodyA2.brres", "G3D/ava_bodyA2.brres"},
    {"G3D/ava_bodyA3.brres", "G3D/ava_bodyB3.brres"},
    {"G3D/ava_bodyC0.brres", "G3D/ava_bodyC1.brres"},
    {"G3D/ava_bodyC1.brres", "G3D/ava_bodyC1.brres"},
    {"G3D/ava_bodyE0.brres", "G3D/ava_bodyE0.brres"},
};
} // namespace

inline IRPSysKokeshiBodyManager::~IRPSysKokeshiBodyManager() {}

RPSportsBodyManager::RPSportsBodyManager() {}

RPSportsBodyManager::~RPSportsBodyManager() {}

const char* RPSportsBodyManager::GetBodyFileName(u16 bodyType, RFLSex sex) {
    return sBodies[bodyType][sex];
}

void RPSportsBodyManager::GetClothesName(u16 clothesType, RFLSex sex,
                                         const char** ppNameA,
                                         const char** ppNameB) {
    *ppNameA = sClothes[clothesType][sex].a;
    *ppNameB = sClothes[clothesType][sex].b;
}

void RPSportsBodyManager::GetHeadJointMtx(u16, RPGrpModel* pBodyModel,
                                          EGG::Matrix34f* pMtx) {
    RPSysKokeshiManager* pManager = RPSysKokeshiManager::GetInstance();
    u16 joint = pBodyModel->GetJointIndex("head_set");
    pBodyModel->GetWorldMtx(joint, pMtx);
    pManager->GetModelBaseScaleInvalidatedMtx(pMtx, pBodyModel, pMtx);
}

void RPSportsBodyManager::GetLeftHandJointMtx(u16 bodyType,
                                              RPGrpModel* pBodyModel,
                                              EGG::Matrix34f* pMtx) {
    RPSysKokeshiManager* pManager = RPSysKokeshiManager::GetInstance();
    u16 joint;
    switch (bodyType) {
    case 0:
    case 1:
        joint = pBodyModel->GetJointIndex("hand_l");
        break;
    default:
        joint = pBodyModel->GetJointIndex("wrist_l");
        break;
    }
    pBodyModel->GetWorldMtx(joint, pMtx);
    pManager->GetModelBaseScaleInvalidatedMtx(pMtx, pBodyModel, pMtx);
}

void RPSportsBodyManager::GetRightHandJointMtx(u16 bodyType,
                                              RPGrpModel* pBodyModel,
                                              EGG::Matrix34f* pMtx) {
    RPSysKokeshiManager* pManager = RPSysKokeshiManager::GetInstance();
    u16 joint;
    switch (bodyType) {
    case 0:
    case 1:
        joint = pBodyModel->GetJointIndex("hand_r");
        break;
    default:
        joint = pBodyModel->GetJointIndex("wrist_r");
        break;
    }
    pBodyModel->GetWorldMtx(joint, pMtx);
    pManager->GetModelBaseScaleInvalidatedMtx(pMtx, pBodyModel, pMtx);
}
