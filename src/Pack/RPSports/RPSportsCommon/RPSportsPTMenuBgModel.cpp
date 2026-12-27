#include <Pack/RPSports/RPSportsCommon/RPSportsPTMenuBgModel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPTUtility.h>
#include <Pack/RPSystem.h>

namespace {
f32 sIdleRate = 0.3f;
f32 sScrollRate = 0.3f;
}

RPSportsPTMenuBgModel* RPSportsPTMenuBgModel::spInstance;

RPSportsPTMenuBgModel* RPSportsPTMenuBgModel::Create(u8 view, u8 scene, bool showTV) {
    return spInstance = new RPSportsPTMenuBgModel(view, scene, showTV);
}

RPSportsPTMenuBgModel::~RPSportsPTMenuBgModel() {}

void RPSportsPTMenuBgModel::Destroy() {
    delete spInstance;
    spInstance = NULL;
}

RPSportsPTMenuBgModel::RPSportsPTMenuBgModel(u8 view, u8 scene, bool showTV)
    : mView(view), mScene(scene), mShowTV(showTV) {
    mFlags = 0;
    mpCamera = new RPGrpCamera();
    mpCamera->SetCameraType(RPGrpCamera::ECameraType_LookAt);
    RPGrpScreen* screen = new RPGrpScreen();
    screen->SetCanvasMode(EGG::Screen::CANVAS_CC);
    screen->SetNearZ(20.0f);
    RPGrpRenderer::GetCurrent()->CreateView3D(mView, mpCamera, screen);
    RPGrpRenderer::GetCurrent()->GetView(mView)->SetDrawScene(mScene);
}

void RPSportsPTMenuBgModel::LoadResource() {
    EGG::Archive* archive = RP_GET_INSTANCE(RPSysResourceManager)->GetStaticCommonArchive();
    RPGrpModelResManager* mgr = RPGrpModelResManager::GetCurrent();
    RPGrpHandle handle = mgr->CreateData(RPGrpModelResManager::Type_ResFile,
        RPSysResourceManager::GetFileFromArchive(archive, "G3D/PT_menu_BG_model.brres"));
    mpBackground = RPGrpModel::Construct(handle, "PT_menu_BG_model", 1, 0, 0);
    mpBackground->SetDrawScene(mScene);
    mpBackground->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
    mpBackground->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Clr, 1);
    mpBackground->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 1);
    if (EGG::Screen::GetTVMode() == EGG::Screen::TV_MODE_STD) {
        mpBackground->GetModelAnm()->RegistFromResFile(RPGrpModelAnm::Anm_Chr, 0, handle, "PT_menu_BG_4_3");
    } else {
        mpBackground->GetModelAnm()->RegistFromResFile(RPGrpModelAnm::Anm_Chr, 0, handle, "PT_menu_BG_16_9");
    }
    mpBackground->GetModelAnm()->RegistFromResFile(RPGrpModelAnm::Anm_Clr, 0, handle, "PT_menu_BG_model");
    mpBackground->GetModelAnm()->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt, 0, handle, "PT_menu_BG_model");

    if (mShowTV) {
        handle = mgr->CreateData(RPGrpModelResManager::Type_ResFile,
            RPSysResourceManager::GetFileFromArchive(archive, "G3D/PT_menu_TV_model.brres"));
        mpTV = RPGrpModel::Construct(handle, "PT_menu_TV_model", 1, 0, 0);
        mpTV->SetDrawScene(mScene);
        mpTV->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
        mpTV->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Clr, 1);
        mpTV->GetModelAnm()->RegistFromResFile(RPGrpModelAnm::Anm_Chr, 0, handle, "PT_menu_TV_model");
        mpTV->GetModelAnm()->RegistFromResFile(RPGrpModelAnm::Anm_Clr, 0, handle, "PT_menu_TV_model");
    }
}

void RPSportsPTMenuBgModel::Reset(int index) {
    mpCamera->SetPosition(nw4r::math::VEC3(0.0f, 0.0f, 65.0f));
    mpCamera->SetTarget(nw4r::math::VEC3(0.0f, 0.0f, 0.0f));
    mpCamera->SetUp(nw4r::math::VEC3(0.0f, 1.0f, 0.0f));
    mPosition = EGG::Vector3f::zero;
    mpBackground->GetModelAnm()->Start(RPGrpModelAnm::Anm_Chr, 0);
    mpBackground->GetModelAnm()->Start(RPGrpModelAnm::Anm_Clr, 0);
    mpBackground->GetModelAnm()->Start(RPGrpModelAnm::Anm_TexSrt, 0);

    if (mShowTV) {
        mIndex = index;
        RPPartySystemData data = RP_GET_INSTANCE(RPSysSaveDataMgr)->getPartySystemData();
        f32 lastOpen = 8.0f;
        for (int i = 0; i < 9; ++i) {
            if (!data.isGameOpen(RPSportsPTUtility::FindIndex(i))) {
                lastOpen = i - 1.0f;
                break;
            }
        }
        mpTV->GetModelAnm()->Start(RPGrpModelAnm::Anm_Clr, 0, lastOpen);
        mpTV->GetModelAnm()->SetUpdateRate(RPGrpModelAnm::Anm_Clr, 0, 0.0f);
        mInitialFrame = 0.0f;
        if (mIndex != 9) {
            mInitialFrame = 40.0f * RPSportsPTUtility::GetId(mIndex);
        }
        mpTV->GetModelAnm()->Start(RPGrpModelAnm::Anm_Chr, 0, mInitialFrame);
        mRate = sIdleRate;
        mpTV->GetModelAnm()->SetUpdateRate(RPGrpModelAnm::Anm_Chr, 0, mRate);
    }
}

void RPSportsPTMenuBgModel::Calculate() {
    mpCamera->CalcMatrix();
    EGG::Matrix34f mtx;
    mtx.makeIdentity();
    mtx.setTranslation(mPosition);
    nw4r::g3d::ScnObj* obj = mpBackground->GetScnObj();
    if (obj) {
        obj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }
    mpBackground->SetBaseScale(1.0f);
    mpBackground->UpdateFrame();
    mpBackground->Calc();
    mpBackground->Entry();
    if (mShowTV) {
        CalculateTV();
    }
}

void RPSportsPTMenuBgModel::CalculateTV() {
    f32 frame = mpTV->GetModelAnm()->GetFrame(RPGrpModelAnm::Anm_Chr, 0);
    if (mIndex != 9) {
        f32 target = 40.0f * RPSportsPTUtility::GetId(mIndex);
        if ((frame <= target && frame >= target - 1.01f * mRate) ||
            (frame <= 360.0f + target && frame >= 360.0f + target - 1.01f * mRate)) {
            mRate = 0.0f;
            mpTV->GetModelAnm()->SetFrame(RPGrpModelAnm::Anm_Chr, 0, target);
        } else {
            mRate = sScrollRate;
        }
    } else {
        mRate = sIdleRate;
    }
    mpTV->GetModelAnm()->SetUpdateRate(RPGrpModelAnm::Anm_Chr, 0, mRate);

    EGG::Matrix34f mtx;
    mtx.makeIdentity();
    mtx.setTranslation(mPosition);
    nw4r::g3d::ScnObj* obj = mpTV->GetScnObj();
    if (obj) {
        obj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }
    mpTV->SetBaseScale(1.0f);
    mpTV->UpdateFrame();
    mpTV->Calc();
    mpTV->Entry();
}
