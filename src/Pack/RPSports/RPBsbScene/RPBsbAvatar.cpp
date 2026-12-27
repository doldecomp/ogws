#include <Pack/RPSports/RPBsbScene/RPBsbAvatar.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsCpuData.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsFaceChanger.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPKernel/RPSysKokeshiOverloadInfo.h>

#include <float.h>

struct RPBsbAvatarParams {
    f32 x;
    f32 y;
    f32 z;
    int unkC;
    int unk10;
    bool flag14;
    bool flag15;
};

extern "C" {
RPGrpModel* fn_801C143C(RPSysKokeshi*);
RPGrpModel* fn_801C1444(RPSysKokeshi*);
void fn_801C141C(RPSysKokeshi*, bool);
f32 fn_801BEB1C(f32);
void fn_801BEB18(EGG::Matrix34f*);
nw4r::math::VEC3 fn_801BEC2C(const nw4r::math::MTX34*, int);
nw4r::math::VEC3 fn_801BF308(const nw4r::math::VEC3*, const nw4r::math::VEC3*);
void fn_8026EB8C(RPBsbPitchMotion*, f32);
nw4r::math::VEC3 fn_801BEC50(const EGG::Matrix34f*, const nw4r::math::VEC3*);
nw4r::math::VEC3 fn_801BF1CC(const nw4r::math::VEC3*, const nw4r::math::VEC3*);
f32 fn_801BF354(const nw4r::math::VEC3*, const nw4r::math::VEC3*, nw4r::math::VEC3*);
EGG::Matrix34f fn_801BEFC4(const EGG::Matrix34f*, const EGG::Matrix34f*, f32);
extern void* lbl_804BF698;
extern const char* lbl_804BDEF0;
void* fn_801C15D4(void*, const char*, int);
}

static f32 sEyeOffset = 4.0f;
static f32 sRightMin = -0.2f;
static f32 sRightMax = 0.4f;
static f32 sForwardMin = 0.2f;
static f32 sBlendRate = 0.1f;
static const f32 sClipRadius = 20.0f;

RPBsbAvatar::RPBsbAvatar()
    : mUseOfficial(0), mPlayerType(1), mRank(0), mIndex(0), mpKokeshi(NULL),
      mpFace(NULL), mpMotion(NULL), mpUnk4C(NULL), mpInput(NULL), mpLink(NULL),
      mpUnk58(NULL), mpSound(NULL), mpUnk60(NULL), mpParams(NULL), mpUnk68(NULL),
      mBatterValue(-1), mEnabled(true), mLeftHanded(false), mCpu(false),
      mViewNum(2), mLeftWrist(0), mRightWrist(0), mChest(0), mTeam(0),
      mRemote(0), mNumber(0), mUnk110(0), mUnk114(0), mStep(1.0f), mStage(0),
      mTimer(0.0f), mRecovering(false), mBlend(0.0f), mUnk12C(0.0f),
      mUnk130(0.0f), mUnk134(0.0f), mUnk138(0.0f), mUnk13C(0.0f),
      mUnk140(0.0f), mScale(1.0f), mUpdateFace(false) {}

RPBsbAvatar::~RPBsbAvatar() {}

void RPBsbAvatar::Load() {}

u16 RPBsbAvatar::LoadMotions() {
    void* data = fn_801C15D4(lbl_804BF698, lbl_804BDEF0, 0);
    return RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, data, 0);
}

void RPBsbAvatar::RegisterMotion(int index, const char* name, u16 handle) {
    mpKokeshi->GetBodyModel()->GetModelAnm()->RegistFromResFile(
        RPGrpModelAnm::Anm_Chr, index, handle, name, 0);
}

void RPBsbAvatar::Reset() {
    mOffset.x = mOffset.y = mOffset.z = 0.0f;
    mRotation.x = mRotation.y = mRotation.z = 0.0f;
    fn_801BEB18(&mTransform);
    fn_801BEB18(&mSecondary);
    mStage = 0;
    mStep = 1.0f;
    mTimer = 0.0f;
    mRecovering = false;
    mBlend = 0.0f;
    mScale = 1.0f;
    mBallPos.x = mBallPos.y = mBallPos.z = 0.0f;
    fn_801C141C(mpKokeshi, mLeftHanded);
    mpKokeshi->GetBodyModel()->SetPriorityOpa(12);
    mpKokeshi->GetBodyModel()->SetPriorityXlu(12);
    mpKokeshi->GetHeadModel()->SetPriorityOpa(12);
    mpKokeshi->GetHeadModel()->SetPriorityXlu(12);
    fn_801C1444(mpKokeshi)->SetPriorityOpa(12);
    fn_801C1444(mpKokeshi)->SetPriorityXlu(12);
    fn_801C143C(mpKokeshi)->SetPriorityOpa(12);
    fn_801C143C(mpKokeshi)->SetPriorityXlu(12);
}

void RPBsbAvatar::Update(f32) {
    mUpdateFace = true;
}

bool RPBsbAvatar::IsOfficial() const {
    RPSysKokeshiGenInfo info = mpKokeshi->GetGenInfo();
    if (info.GetLocation().GetDataSource() == RFLDataSource_Official) {
        return true;
    }
    return false;
}

const wchar_t* RPBsbAvatar::GetName() const {
    RPSportsCpuData* cpu = RPSportsBaseScene::GetInstance()->GetCpuData();
    RPSysKokeshiGenInfo info = mpKokeshi->GetGenInfo();
    if (info.GetLocation().GetDataSource() == RFLDataSource_Middle) {
        return cpu->FindBaseballPlayer(mRank)->GetName();
    }
    return mpKokeshi->GetName();
}

void RPBsbAvatar::SetGenInfo(RPSysKokeshiGenInfo* info) {
    RPSportsCpuData* cpu = RPSportsBaseScene::GetInstance()->GetCpuData();
    RPSysMiddleDB* db = cpu->GetMiddleDB();
    u8 team = mTeam;
    info->SetViewNum(mViewNum);
    if (mPlayerType == 0) {
        info->SetPlayerNo(team);
        info->SetGenType(RPSysKokeshiManager::cGenType_Player);
    } else {
        RPSysKokeshiLocation location;
        if (mUseOfficial == 1 && RPSysKokeshiManager::GetOfficialDBValidNum() != 0) {
            location.SetDataSource(RFLDataSource_Official);
            info->SetGenType(RPSysKokeshiManager::cGenType_Friend);
            info->SetLocation(location);
            return;
        } else {
            mIndex = cpu->FindBaseballPlayer(mRank)->GetIndex();
            db->SetCurrentIndex(mIndex);
            location.SetDataSource(RFLDataSource_Middle);
            location.SetMiddleDB(db);
            info->SetGenType(RPSysKokeshiManager::cGenType_Friend);
            info->SetLocation(location);
        }
    }
}

void RPBsbAvatar::SetBatHand() {
    RPSportsCpuData* cpu = RPSportsBaseScene::GetInstance()->GetCpuData();
    if (cpu->FindBaseballPlayer(mRank)->GetBaseballHand() == 0) {
        mLeftHanded = false;
    } else {
        mLeftHanded = true;
    }
}

void RPBsbAvatar::SetPitchHand() {
    RPSportsCpuData* cpu = RPSportsBaseScene::GetInstance()->GetCpuData();
    if (cpu->FindBaseballPlayer(mRank)->GetPitchHand() == 0) {
        mLeftHanded = false;
    } else {
        mLeftHanded = true;
    }
}

void RPBsbAvatar::SetTeam(int team, int remote) {
    mTeam = team;
    if (remote < 0) {
        mRemote = 0;
    } else {
        mRemote = 1u << remote;
    }
}

void RPBsbAvatar::SetModelTransform(const nw4r::math::VEC3* scale,
                                    const nw4r::math::MTX34* transform) {
    RPGrpModel* model = mpKokeshi->GetBodyModel();
    if (model->GetScnObj() != NULL) {
        model->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, transform);
    }
    model->SetBaseScale(*scale);
}

void RPBsbAvatar::SetParams(const RPBsbAvatarParams* params) {
    *mpParams = *params;
}

void RPBsbAvatar::UpdateMotion(f32 step) {
    RPGrpModel* model = mpKokeshi->GetBodyModel();
    fn_8026EB8C(mpMotion, step);
    model->UpdateFrame();
    model->Calc();
}

static inline void CopyAxis(nw4r::math::VEC3& dst, const nw4r::math::VEC3& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

static inline void LimitLook(nw4r::math::VEC3& direction,
                             nw4r::math::VEC3& axis,
                             const nw4r::math::VEC3& projection, f32 limit) {
    axis.x *= limit;
    axis.y *= limit;
    axis.z *= limit;
    nw4r::math::VEC3 delta = fn_801BF1CC(&axis, &projection);
    direction.x += delta.x;
    direction.y += delta.y;
    direction.z += delta.z;
    PSVECNormalize(direction, direction);
}

static inline void SetColumn(EGG::Matrix34f* dst, int column,
                             const nw4r::math::VEC3& axis) {
    dst->m[0][column] = axis.x;
    dst->m[1][column] = axis.y;
    dst->m[2][column] = axis.z;
}

void RPBsbAvatar::CalcHeadTarget(const EGG::Matrix34f* src, EGG::Matrix34f* dst) {
    nw4r::math::VEC3 right = fn_801BEC2C(src, 0);
    nw4r::math::VEC3 forward = fn_801BEC2C(src, 1);
    nw4r::math::VEC3 position = fn_801BEC2C(src, 3);
    nw4r::math::VEC3 origin(sEyeOffset, 0.0f, 0.0f);
    CopyAxis(origin, fn_801BEC50(src, &origin));
    nw4r::math::VEC3 dir = fn_801BF1CC(&mBallPos, &origin);
    bool zero = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z <= FLT_EPSILON;
    if (zero) {
        CopyAxis(dir, forward);
    } else {
        PSVECNormalize(dir, dir);
    }

    nw4r::math::VEC3 axis, projection;
    CopyAxis(axis, forward);
    if (fn_801BF354(&dir, &axis, &projection) < sForwardMin) {
        LimitLook(dir, axis, projection, sForwardMin);
    }
    CopyAxis(axis, right);
    f32 side = fn_801BF354(&dir, &axis, &projection);
    if (side > sRightMax) {
        LimitLook(dir, axis, projection, sRightMax);
    } else if (side < sRightMin) {
        LimitLook(dir, axis, projection, sRightMin);
    }

    nw4r::math::VEC3 x, z;
    CopyAxis(x, right);
    PSVECCrossProduct(x, dir, z);
    PSVECNormalize(z, z);
    PSVECCrossProduct(dir, z, x);
    SetColumn(dst, 0, x);
    SetColumn(dst, 1, dir);
    SetColumn(dst, 2, z);
    SetColumn(dst, 3, position);
}

void RPBsbAvatar::UpdateBlend(f32 step) {
    if (mRecovering) {
        mBlend += step * ((1.0f - mBlend) * sBlendRate);
        if (mBlend > 0.999f) {
            mBlend = 1.0f;
        }
    } else {
        mBlend += step * (-mBlend * sBlendRate);
        if (mBlend < 0.001f) {
            mBlend = 0.0f;
        }
    }
}

static inline void MirrorColumn(nw4r::math::MTX34* mtx, int column) {
    nw4r::math::VEC3 axis = fn_801BEC2C(mtx, column);
    axis.x *= -1.0f;
    axis.y *= -1.0f;
    axis.z *= -1.0f;
    mtx->m[0][column] = axis.x;
    mtx->m[1][column] = axis.y;
    mtx->m[2][column] = axis.z;
}

void RPBsbAvatar::BlendHead(EGG::Matrix34f* dst) {
    EGG::Matrix34f head, target;
    mpKokeshi->GetHeadJointMtx(&head);
    if (mLeftHanded) {
        MirrorColumn(&head, 2);
    }
    CalcHeadTarget(&head, &target);
    *dst = fn_801BEFC4(&head, &target, mBlend);
}

void RPBsbAvatar::BlendHead(const EGG::Matrix34f* src, EGG::Matrix34f* dst) {
    EGG::Matrix34f head, target;
    mpKokeshi->GetHeadJointMtx(&head);
    if (mLeftHanded) {
        MirrorColumn(&head, 2);
    }
    CalcHeadTarget(src, &target);
    *dst = fn_801BEFC4(&head, &target, mBlend);
}

void RPBsbAvatar::Draw() {
    if (mpFace != NULL && mUpdateFace) {
        mpFace->Calc();
        mUpdateFace = false;
    }
}

void RPBsbAvatar::UpdateVisibility() {
    f32 radius = sClipRadius;
    nw4r::math::VEC3 pos(mTransform._03, mTransform._13, mTransform._23);
    if (RPGrpRenderer::GetCurrentView()->Clip(pos, radius)) {
        mpKokeshi->GetHeadModel()->RPGrpModel::SetJointVisible(0, false);
        mpKokeshi->GetBodyModel()->RPGrpModel::SetJointVisible(0, false);
    } else {
        mpKokeshi->GetHeadModel()->RPGrpModel::SetJointVisible(0, true);
        mpKokeshi->GetBodyModel()->RPGrpModel::SetJointVisible(0, true);
    }
}

void RPBsbAvatar::SetBatterValue(int value) {
    mBatterValue = value;
}

void RPBsbAvatar::SetInput(RPBsbPitchInput* input) {
    mpInput = input;
}

nw4r::math::VEC3 RPBsbAvatar::GetPosition() const {
    nw4r::math::VEC3 pos;
    pos.x = mTransform._03;
    pos.y = mTransform._13;
    pos.z = mTransform._23;
    pos.x -= mOffset.x;
    pos.y -= mOffset.y;
    pos.z -= mOffset.z;
    return pos;
}

void RPBsbAvatar::SetPosition(const nw4r::math::VEC3* pos) {
    nw4r::math::VEC3 translated = fn_801BF308(pos, &mOffset);
    mTransform._03 = translated.x;
    mTransform._13 = translated.y;
    mTransform._23 = translated.z;
}

void RPBsbAvatar::Mirror(nw4r::math::MTX34* mtx, int column) {
    if (mLeftHanded) {
        MirrorColumn(mtx, column);
    }
}

void RPBsbAvatar::VF_8025889C() {}

void RPBsbAvatar::CreateFace() {
    mpFace = new RPSportsFaceChanger();
    mpFace->SetModel(mpKokeshi->GetHeadModel());
    mpFace->SetBlinkRate(1.0f + fn_801BEB1C(1.0f));
}

void RPBsbAvatar::Blink() {
    mpFace->SetExpression(RFLExp_Blink);
}

void RPBsbAvatar::SetNormal() {
    mpFace->SetExpression(RFLExp_Normal);
}

void RPBsbAvatar::SetClothes(RPSysKokeshiOverloadInfo* info) {
    if (mTeam == 0) {
        info->SetClothesType(6);
    } else {
        info->SetClothesType(7);
    }
}

void RPBsbAvatar::UpdateKokeshi() {}
void RPBsbAvatar::UpdateBallPos() {}

void RPBsbAvatar::EntryBody() {
    RPGrpModel* head = mpKokeshi->GetHeadModel();
    mpKokeshi->GetBodyModel()->Entry();
    head->Entry();
}

void RPBsbAvatar::EntryLeftHand() {
    fn_801C1444(mpKokeshi)->Entry();
}

void RPBsbAvatar::EntryRightHand() {
    fn_801C143C(mpKokeshi)->Entry();
}
