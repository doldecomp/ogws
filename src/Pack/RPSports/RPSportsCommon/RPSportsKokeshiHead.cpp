#include <Pack/RPSports/RPSportsCommon/RPSportsKokeshiHead.h>

RPSportsKokeshiHead::RPSportsKokeshiHead(const RPSysKokeshiGenInfo* pGenInfo)
    : RPSysKokeshi(pGenInfo), IRPSysHostIOSocket("Kokeshi Head"), mFlags(0) {}

RPSportsKokeshiHead::~RPSportsKokeshiHead() {}

void RPSportsKokeshiHead::Init() {
    mFlags |= Flag_Entry;
    mScale.z = mScale.y = mScale.x = 1.0f;
    PSMTXIdentity(mMtx);
}

void RPSportsKokeshiHead::Calc(bool useSecondGroup) {
    nw4r::g3d::ScnObj* pBody = GetBodyModel()->GetScnObj();
    if (pBody != NULL) {
        pBody->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mMtx);
    }
    GetBodyModel()->SetBaseScale(mScale);
    GetBodyModel()->Calc();

    EGG::Matrix34f headMtx;
    GetHeadJointMtx(&headMtx);
    nw4r::g3d::ScnObj* pHead = GetHeadModel()->GetScnObj();
    if (pHead != NULL) {
        pHead->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &headMtx);
    }
    GetHeadModel()->SetBaseScale(mScale);
    GetHeadModel()->Calc();

    if (useSecondGroup) {
        GetHeadModel()->SetDrawGroup(1);
        GetBodyModel()->SetDrawGroup(1);
    } else {
        GetHeadModel()->SetDrawGroup(0);
        GetBodyModel()->SetDrawGroup(0);
    }

    if (mFlags & Flag_Entry) {
        GetHeadModel()->Entry();
        GetBodyModel()->Entry();
    }
}

void RPSportsKokeshiHead::SetTransform(const EGG::Matrix34f& rMtx,
                                       const EGG::Vector3f& rScale) {
    mMtx = rMtx;
    mScale = rScale;
}
