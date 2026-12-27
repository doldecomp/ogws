#include <Pack/RPSports/RPGolScene/RPGolAvatar.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPGolScene/RPGolModel.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolUtlMtx2.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsFaceChanger.h>

class RPGolClubManager {
public:
    u8 pad[0x1C];
    int index;
};

extern RPGolClubManager* lbl_804BF900;
extern u16 lbl_804BF92A;
extern u16 lbl_804BF92C;

void RPGolAvatar::SetReverseCulling(int reverse) {
    mpBody->SetReverseCulling(reverse);
    mpHand->SetReverseCulling(reverse);
}

void RPGolAvatar::ClearBlends() {
    RPGrpModelAnm* anm = mpBody->mpModel->GetModelAnm();
    for (u32 i = 0; i < 6; ++i) {
        anm->RemoveBlendAnm(RPGrpModelAnm::Anm_Chr, i, 0);
    }
}

void RPGolAvatar::SetFrame(f32 frame) {
    RPGrpModelAnm* anm = mpBody->mpModel->GetModelAnm();
    int base = lbl_804BF900->index == 3 ? 6 : 0;
    anm->SetFrame(RPGrpModelAnm::Anm_Chr, base, frame);
    anm->SetFrame(RPGrpModelAnm::Anm_Chr, base + 1, frame);
    anm->SetFrame(RPGrpModelAnm::Anm_Chr, base + 2, frame);
}

void RPGolAvatar::EditWorldMtx(RPGrpModel* model) {
    RPGolUtlMtx2::ConcatKeepPosition(mJoint, *model->ReferWorldMtx(lbl_804BF92A));
    RPGolUtlMtx2::ConcatKeepPosition(mJoint, *model->ReferWorldMtx(lbl_804BF92C));
}

void RPGolAvatar::SetJointTransform(const nw4r::math::MTX34& transform) {
    mJoint = transform;
}

void RPGolAvatar::PlayRemotePairA() {
    RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(0x1D, 1 << lbl_804BF8D0->settings->controller);
    RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(0x1E, 1 << lbl_804BF8D0->settings->controller);
}

void RPGolAvatar::PlayRemotePairB() {
    RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(0x1B, 1 << lbl_804BF8D0->settings->controller);
    RPSndAudioMgr::GetInstance()->startSystemSeWithRemote(0x1C, 1 << lbl_804BF8D0->settings->controller);
}

RPGolAvatar::RPGolAvatar(const RPSysKokeshiGenInfo* info) : RPSysKokeshi(info) {
    mpBody = new RPGolModel();
    mpHead = new RPGolModel();
    mpHand = new RPGolModel();
    mpFace = new RPSportsFaceChanger();
}

RPGolAvatar::~RPGolAvatar() {}
