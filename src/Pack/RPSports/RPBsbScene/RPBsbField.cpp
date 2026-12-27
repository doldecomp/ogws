#include <Pack/RPSports/RPBsbScene/RPBsbPitcher.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTraining.h>
#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsCpuData.h>
#include <Pack/RPGraphics/RPGrpModelMaterial.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbFielder.h>
#include <Pack/RPSports/RPBsbScene/RPBsbFielderManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsbSoundActor.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTrainingBall.h>
#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpTexture.h>
#include <cmath>

using nw4r::math::VEC3;

extern "C" {
int fn_801C1838(RPUtlModelSimpleBase*, const char*, const char*, int, int, int);
void fn_801C1794(RPUtlModelSimpleBase&, const VEC3*, const nw4r::math::MTX34*);
void fn_801C1784(RPUtlModelSimpleBase&);
void fn_801C178C(RPUtlModelSimpleBase&);
void fn_801C177C(RPUtlModelSimpleBase&);
VEC3 fn_801BF308(const VEC3*, const VEC3*);
VEC3 fn_801BF1CC(const VEC3*, const VEC3*);
VEC3 fn_80253060(RPBsbTrainingBallData*);
extern EGG::Vector3f lbl_804A6644;
extern EGG::Vector3f lbl_804A6674;
extern EGG::Vector3f lbl_804A668C;
extern EGG::Vector3f lbl_804A6878[];
extern EGG::Vector3f lbl_804A67E8[];
extern EGG::Vector3f lbl_804A66E0[];
extern EGG::Vector3f lbl_804A6734[];
}

static const char* sDigits[] = {
    "bbl_Field_numA1", "bbl_Field_numA2", "bbl_Field_numA3", "bbl_Field_numA4",
    "bbl_Field_numB1", "bbl_Field_numB2", "bbl_Field_numB3", "bbl_Field_numB4",
};
static f32 sLongHitDistance = 300.0f;
static f32 sFielderRadius = 4.0f;

RPBsbFieldBoard::~RPBsbFieldBoard() {}

void RPBsbFieldBoard::LoadScore(const char* file, const char* name) {
    int handle = fn_801C1838(this, file, name, 2, 0, 0);
    RPGrpModel* board = model;
    board->SetDrawGroup(2);
    board->SetPriorityOpa(4);
    board->SetPriorityXlu(4);
    RPGrpModelAnm* anm = board->GetModelAnm();
    anm->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 8);
    for (int i = 0; i < 8; ++i) {
        anm->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt, i, handle, sDigits[i], 0);
        anm->Start(RPGrpModelAnm::Anm_TexSrt, i, 0.0f);
        anm->SetUpdateRate(RPGrpModelAnm::Anm_TexSrt, i, 0.0f);
        anm->SetFrame(RPGrpModelAnm::Anm_TexSrt, i, 0.0f);
    }
}

void RPBsbFieldBoard::LoadScreen(const char* file, const char* name) {
    fn_801C1838(this, file, name, 2, 0, 0);
    RPGrpModel* board = model;
    board->SetDrawGroup(2);
    board->SetPriorityOpa(4);
    board->SetPriorityXlu(4);
}

void RPBsbFieldBoard::Reset() {}
void RPBsbFieldBoard::Update() { fn_801C1784(*this); }

void RPBsbFieldBoard::Draw() {
    if (visible) {
        fn_801C178C(*this);
        fn_801C177C(*this);
    }
}

RPBsbField::~RPBsbField() {}
RPBsbFieldTest::~RPBsbFieldTest() {}

void RPBsbField::Draw() {
    if (mpCapture != NULL) {
        mpCapture->Capture(-1);
    }
}

void RPBsbField::UpdateScene() {
    if (mActive) {
        mpSound->UpdateVolume(mRate);
    }
    fn_801C178C(*this);
    fn_801C177C(*this);
    mpBoards[0]->Draw();
    mpBoards[1]->Draw();
}

void RPBsbField::Update() {
    fn_801C1794(*this, &mScale, &mMatrix);
    fn_801C1784(*this);
    mpBoards[0]->Update();
    mpBoards[1]->Update();
}

void RPBsbField::SetCpu(int team, int cpu) { mCpu[team] = cpu; }
void RPBsbField::SetCpuIndex(int team, int index) { mCpuIndex[team] = index; }

void RPBsbField::SetBoard(int board) {
    switch (board) {
    case 0:
        mpBoards[0]->visible = true;
        mpBoards[1]->visible = false;
        break;
    case 1:
        mpBoards[0]->visible = false;
        mpBoards[1]->visible = true;
        break;
    }
}

void RPBsbField::SetScreenTexture() {
    RPGrpTexture texture(mpCapture);
    mpBoards[0]->model->ReplaceTexture("backscreen", texture, true);
}

EGG::Vector3f RPBsbField::GetHome() const {
    EGG::Vector3f result;
    result.x = lbl_804A6644.x;
    result.y = lbl_804A6644.y;
    result.z = lbl_804A6644.z;
    return result;
}
VEC3 RPBsbField::GetTeamPosition(int team) const {
    VEC3 result;
    result.x = lbl_804A6878[team].x;
    result.y = lbl_804A6878[team].y;
    result.z = lbl_804A6878[team].z;
    return result;
}
VEC3 RPBsbField::GetFielderPosition(int index) const {
    VEC3 result;
    result.x = lbl_804A67E8[index].x;
    result.y = lbl_804A67E8[index].y;
    result.z = lbl_804A67E8[index].z;
    return result;
}
VEC3 RPBsbField::GetPositionA(int index) const {
    VEC3 result;
    result.x = lbl_804A66E0[index].x;
    result.y = lbl_804A66E0[index].y;
    result.z = lbl_804A66E0[index].z;
    return result;
}
VEC3 RPBsbField::GetPositionB(int index) const {
    VEC3 result;
    result.x = lbl_804A6734[index].x;
    result.y = lbl_804A6734[index].y;
    result.z = lbl_804A6734[index].z;
    return result;
}

bool RPBsbField::BehindPlate(const VEC3& pos) const {
    return pos.x + pos.z + -1.0f * lbl_804A6674.x + -1.0f * lbl_804A6674.z < 0.0f;
}

bool RPBsbField::BehindLine(const VEC3& pos) const {
    return pos.x + pos.z + -1.0f * lbl_804A668C.x + -1.0f * lbl_804A668C.z < 0.0f;
}

bool RPBsbField::NearHome(const VEC3& pos) const {
    static const EGG::Vector3f limit(209.0f, 0.0f, 209.0f);
    if (pos.x < limit.x && pos.z < limit.z) {
        return true;
    }
    return false;
}

bool RPBsbField::IsFoul(const VEC3& pos) const {
    static const EGG::Vector3f margin(-0.5f, 0.0f, -0.5f);
    VEC3 limit = fn_801BF308(&lbl_804A6644, &margin);
    if (pos.x < limit.x || pos.z < limit.z) {
        return true;
    }
    return false;
}

bool RPBsbField::Outside20(const VEC3& pos) const {
    static const EGG::Vector3f margin(-20.0f, 0.0f, -20.0f);
    VEC3 limit = fn_801BF308(&lbl_804A6644, &margin);
    if (pos.x < limit.x || pos.z < limit.z) {
        return true;
    }
    return false;
}

bool RPBsbField::Outside130(const VEC3& pos) const {
    static const EGG::Vector3f margin(-130.0f, 0.0f, -130.0f);
    VEC3 limit = fn_801BF308(&lbl_804A6644, &margin);
    if (pos.x < limit.x || pos.z < limit.z) {
        return true;
    }
    return false;
}

bool RPBsbField::IsLongHit(const VEC3& pos) const {
    if (!IsFoul(pos)) {
        VEC3 delta = fn_801BF1CC(&pos, &lbl_804A6644);
        delta.y = 0.0f;
        if (PSVECMag(delta) > sLongHitDistance) {
            return true;
        }
    }
    return false;
}

bool RPBsbField::InRange(RPBsbTrainingBall* ball, f32 degrees) const {
    VEC3 dir = fn_80253060(ball->data);
    VEC3 center(1.0f, 0.0f, 1.0f);
    PSVECNormalize(center, center);
    dir.y = 0.0f;
    bool zero = dir.LenSq() <= 1.1920929e-7f;
    if (zero) {
        dir.x = -1.0f;
        dir.y = 0.0f;
        dir.z = -1.0f;
    } else {
        PSVECNormalize(dir, dir);
    }
    f32 angle = acos(nw4r::math::VEC3Dot(&center, &dir));
    if (angle < 0.017453292f * (0.5f * degrees)) {
        return true;
    }
    return false;
}

VEC3 RPBsbFielder::GetVelocity() const {
    VEC3 result;
    result.x = mVelocity.x;
    result.y = mVelocity.y;
    result.z = mVelocity.z;
    return result;
}

void RPBsbField::UpdateFielder(RPBsbFielder* fielder) {
    if (fielder->mDirty) {
        VEC3 pos = fielder->GetPosition();
        EGG::Vector3f center;
        center.x = pos.x;
        center.z = pos.z;
        center.y = pos.y + sFielderRadius;
        static RPBsbFieldTest test;
        test.mask = 2;
        if (CheckSphere(reinterpret_cast<Result&>(test), center, sFielderRadius)) {
            pos.x += test.offset.x;
            pos.y += test.offset.y;
            pos.z += test.offset.z;
            fielder->SetPosition(&pos);
            VEC3 velocity = fielder->GetVelocity();
            velocity.y = 0.0f;
            fielder->mVelocity.x = velocity.x;
            fielder->mVelocity.y = velocity.y;
            fielder->mVelocity.z = velocity.z;
        }
        fielder->SetParams(reinterpret_cast<RPBsbAvatarParams*>(&test));
    }
}

void RPBsbField::UpdateFielders(RPBsbFielderManager* mgr) {
    for (int i = 0; i < 9; ++i) {
        RPBsbFielder* fielder = mgr->GetFielder(i);
        if (fielder != NULL) {
            UpdateFielder(fielder);
        }
    }
}

bool RPBsbField::CheckSphere(Result& result, const EGG::Vector3f& position, f32 radius) {
    if (RPBsbKCol::CheckSphere(result, position, radius)) {
        RPBsbFieldTest& test = reinterpret_cast<RPBsbFieldTest&>(result);
        test.flag = true;
        switch (test.type) {
        case 9:
        case 10:
        case 11:
        case 12:
            test.enabled = false;
            break;
        default:
            test.enabled = true;
            break;
        }
        return true;
    }
    return false;
}

void RPBsbField::CreateIcons() {
    RPSysMiddleDB* db = RPSportsBaseScene::GetInstance()->GetCpuData()->GetMiddleDB();
    RPSysKokeshiGenInfo info;
    info.SetWidth(128);
    info.SetHeight(128);
    info.SetOverSampling(true);
    info.SetIconBGType(RFLIconBG_Direct);
    const GXColor black = EGG::DrawGX::BLACK;
    info.SetIconBGColor(black);
    info.SetEdgeWidth(3);
    info.SetIconView(RPSysKokeshiManager::cIconView_Front);
    info.SetEdge(true);

    for (int i = 0; i < 2; ++i) {
        if (mCpu[i] == 0) {
            info.SetPlayerNo(i);
            info.SetGenType(RPSysKokeshiManager::cGenType_Player);
            info.SetEdgeColor(black);
        } else {
            db->SetCurrentIndex(mCpuIndex[i]);
            RPSysKokeshiLocation location;
            location.SetDataSource(RFLDataSource_Middle);
            location.SetMiddleDB(db);
            info.SetGenType(RPSysKokeshiManager::cGenType_Friend);
            info.SetLocation(location);
            info.SetEdgeColor(black);
        }
        mpIcons[i] = new RPSysKokeshiIcon(&info);
    }
}

static const char* sDigitMaterials[] = {
    "numA1", "numA2", "numA3", "numA4",
    "numB1", "numB2", "numB3", "numB4",
};

extern "C" void fn_801B2CF0(RPGrpModelMaterial*, RPGrpModelMaterial::GenMode*);
extern "C" void fn_801B28C8(RPGrpModelMaterial*, const RPGrpModelMaterial::GenMode*);

void RPBsbField::SetDigit(bool visible, int team, int column, int value) {
    int index = team * 4 + column - 1;
    mpBoards[1]->model->GetModelAnm()->SetFrame(RPGrpModelAnm::Anm_TexSrt, index, value);
    RPGrpModelMaterial* material = mpBoards[1]->model->GetMaterial(sDigitMaterials[index]);
    if (visible) {
        RPGrpModelMaterial::GenMode mode;
        fn_801B2CF0(material, &mode);
        mode.cullMode = GX_CULL_BACK;
        fn_801B28C8(material, &mode);
    } else {
        RPGrpModelMaterial::GenMode mode;
        fn_801B2CF0(material, &mode);
        mode.cullMode = GX_CULL_FRONT;
        fn_801B28C8(material, &mode);
    }
}

void RPBsbField::Reset() {
    mActive = true;
    mpBoards[0]->Reset();
    mpBoards[1]->Reset();
    for (int team = 0; team < 2; ++team) {
        for (int column = 1; column <= 3; ++column) {
            SetDigit(false, team, column, 0);
        }
        SetDigit(true, team, 4, 0);
    }
}

extern "C" RPGrpModel* fn_801C143C(RPSysKokeshi*);
extern "C" RPGrpModel* fn_801C1444(RPSysKokeshi*);

void RPBsbField::ResetShadow(int player) {
    mpShadows[player]->ResetList();
}

// EGG::ShadowTexture currently exposes the field at 0x74 as opaque storage.
static inline void PrepareShadow(RPGrpShadowTexture* shadow) {
    shadow->ResetList();
    *reinterpret_cast<f32*>(&shadow->UNK_0x72[2]) = 1.5f;
}

void RPBsbField::SetBatterShadow(RPBsbTrainingBatter* batter) {
    RPSysKokeshi* avatar = batter->mpKokeshi;
    RPGrpShadowTexture* shadow = mpShadows[0];
    PrepareShadow(shadow);
    shadow->AddModel(avatar->GetBodyModel(), 1.0f);
    shadow->AddModel(avatar->GetHeadModel(), 1.0f);
    shadow->AddModel(fn_801C1444(avatar), 1.0f);
    shadow->AddModel(static_cast<RPUtlModelSimpleBase*>(batter->bat)->model, 1.0f);
}

void RPBsbField::SetPitcherShadow(RPBsbPitcher* pitcher) {
    RPSysKokeshi* avatar = pitcher->mpKokeshi;
    RPGrpShadowTexture* shadow = mpShadows[1];
    PrepareShadow(shadow);
    shadow->AddModel(avatar->GetBodyModel(), 1.0f);
    shadow->AddModel(avatar->GetHeadModel(), 1.0f);
    shadow->AddModel(fn_801C143C(avatar), 1.0f);
    shadow->AddModel(pitcher->mpGlove->model, 1.0f);
}
