#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathXluSnap.h>
#include <Pack/RPGraphics/RPGrpDrawPathLightMap.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsKokeshiMgr.h>
#include <Pack/RPKernel/RPSysConKokeStoreManager.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>

RPSportsKokeshiMgr::~RPSportsKokeshiMgr() {}

void RPSportsKokeshiMgr::releaseKokeshi(s32 chan, u8 index) {
    int group = chan + 2;
    mHeads[group][index] = NULL;
    mCount[group] = 0;
}

void RPSportsKokeshiMgr::createKokeshi(s32 chan, u8 index) {
    int group = chan + 2;
    RPSysKokeshiLocation location;
    location.SetDataSource(static_cast<RFLDataSource>(RFLDataSource_Controller1 + chan));
    location.SetIndex(index);
    RPSysKokeshiGenInfo info;
    info.SetGenType(RPSysKokeshiManager::cGenType_Direct);
    info.SetBodyType(9);
    info.SetLocation(location);
    mHeads[group][mCount[group]] = new RPSportsKokeshiHead(&info);
    RPSysKokeshiOverloadInfo overload;
    overload.SetClothesType(4);
    mHeads[group][mCount[group]]->LoadResource(&overload);
    mHeads[group][mCount[group]]->GetHeadModel()->SetDrawScene(mScene);
    mHeads[group][mCount[group]]->GetBodyModel()->SetDrawScene(mScene);
    mHeads[group][mCount[group]]->ApplyLightTexture(mScene);
    mHeads[group][mCount[group]]->Init();
    ++mCount[group];
}

void RPSportsKokeshiMgr::Bind(nw4r::lyt::Pane* pane, nw4r::lyt::Pane* scale,
                              int group, int index) {
    mHeads[group][index]->GetHeadModel()->RPGrpModel::SetJointVisible(0, true);
    mHeads[group][index]->GetBodyModel()->RPGrpModel::SetJointVisible(0, true);
    mBinding[group].panes[index] = pane;
    mBinding[group].scales[index] = scale;
}

void RPSportsKokeshiMgr::Hide(int group, int index) {
    mHeads[group][index]->GetHeadModel()->RPGrpModel::SetJointVisible(0, false);
    mHeads[group][index]->GetBodyModel()->RPGrpModel::SetJointVisible(0, false);
    mBinding[group].panes[index] = NULL;
    mBinding[group].scales[index] = NULL;
}

void RPSportsKokeshiMgr::HideGroup(int group) {
    for (int i = 0; i < mCount[group]; ++i) {
        Hide(group, i);
    }
}

void RPSportsKokeshiMgr::Select(int group, u16 index, int player) {
    Selection& sel = mPlayers[player];
    sel.head = mHeads[group][index];
    sel.group = group;
    sel.index = index;
    switch (group) {
    case 0: sel.source = RFLDataSource_Official; break;
    case 1: sel.source = RFLDataSource_Default; break;
    case 2: sel.source = RFLDataSource_Controller1; break;
    case 3: sel.source = RFLDataSource_Controller2; break;
    case 4: sel.source = RFLDataSource_Controller3; break;
    case 5: sel.source = RFLDataSource_Controller4; break;
    }
    mPlayers[player].dbIndex = sel.head->GetGenInfo().GetLocation().GetIndex();
}

void RPSportsKokeshiMgr::SelectSource(s8 source, u16 index, int player) {
    Selection& sel = mPlayers[player];
    sel.source = source;
    sel.dbIndex = index;
    switch (source) {
    case RFLDataSource_Official: sel.group = 0; break;
    case RFLDataSource_Default: sel.group = 1; break;
    case RFLDataSource_Controller1: sel.group = 2; break;
    case RFLDataSource_Controller2: sel.group = 3; break;
    case RFLDataSource_Controller3: sel.group = 4; break;
    case RFLDataSource_Controller4: sel.group = 5; break;
    }
    int group = mPlayers[player].group;
    int count = mCount[group];
    for (int i = 0; i < count; ++i) {
        if (index == mHeads[group][i]->GetGenInfo().GetLocation().GetIndex()) {
            Selection& choice = *GetSelection(player);
            choice.head = mHeads[choice.group][i];
            choice.index = i;
            break;
        }
    }
}

RPSportsKokeshiMgr::Selection* RPSportsKokeshiMgr::GetSelection(int player) {
    return &mPlayers[player];
}

bool RPSportsKokeshiMgr::IsSelected(int group, u16 index, int count) const {
    for (int i = 0; i < count; ++i) {
        if (mPlayers[i].group == group && mPlayers[i].index == index) {
            return true;
        }
    }
    return false;
}

void RPSportsKokeshiMgr::Highlight(int count) {
    RPSysKokeshiManager* mgr = RPSysKokeshiManager::GetInstance();
    for (int group = 0; group < 6; ++group) {
        for (int i = 0; i < mCount[group]; ++i) {
            RPGrpModel* head = mHeads[group][i]->GetHeadModel();
            RPGrpModel* body = mHeads[group][i]->GetBodyModel();
            mgr->SetMaterialType(head, RPGrpModelRfl::MaterialType_0);
            mgr->SetMatTevColorEffect(body, 255, 0, 0, 0);
        }
    }
    for (int i = 0; i < count; ++i) {
        RPSportsKokeshiHead* avatar = mHeads[mPlayers[i].group][mPlayers[i].index];
        RPGrpModel* head = avatar->GetHeadModel();
        RPGrpModel* body = avatar->GetBodyModel();
        mgr->SetMaterialType(head, RPGrpModelRfl::MaterialType_2);
        mgr->SetBrightnessColor(head, mColor);
        mgr->SetMatTevColorEffect(body, mColor.a, mColor.r, mColor.g, mColor.b);
    }
}

void RPSportsKokeshiMgr::RequestLoad(s32 chan) { mpStore->requestLoad(chan); }
bool RPSportsKokeshiMgr::IsFinished(s32 chan) const { return mpStore->isFinish(chan); }
void RPSportsKokeshiMgr::RequestCreate(s32 chan) { mpStore->requestCreate(chan); }
BOOL RPSportsKokeshiMgr::IsError(s32 chan) const { return mpStore->isErrorOccured(chan); }
bool RPSportsKokeshiMgr::IsDirty() const { return mDirty; }
void RPSportsKokeshiMgr::ClearDirty() { mDirty = false; }
void RPSportsKokeshiMgr::SetVisible(bool visible) { mVisible = visible; }
u8 RPSportsKokeshiMgr::GetAlpha() const { return mAlpha; }

const wchar_t* RPSportsKokeshiMgr::GetName(int group, int index) const {
    return mHeads[group][index]->GetName();
}

EGG::Vector3f RPSportsKokeshiMgr::GetScale(const nw4r::lyt::Pane* pane) const {
    nw4r::math::VEC2 scale = pane->GetScale();
    EGG::Vector3f result;
    result.x = scale.x;
    result.y = scale.y;
    result.z = scale.x;
    result.x *= mScale;
    result.y *= mScale;
    result.z *= mScale;
    return result;
}

static inline bool HasID(const RFLCreateID& id) {
    bool valid = false;
    for (int i = 0; i < RFL_CREATEID_LEN; ++i) {
        if (id.data[i] != 0) {
            valid = true;
        }
    }
    return valid;
}

void RPSportsKokeshiMgr::CheckSportsData() {
    mDirty = false;
    RPSysSaveDataMgr* save = RPSysSaveDataMgr::GetInstance();
    for (int i = 0; i < 100; ++i) {
        RPSportsPlayerData data = save->getSportsPlayerData(i);
        RFLCreateID id;
        data.getCreateID(&id);
        if (HasID(id) && i != RPSysKokeshiManager::GetOfficialDBIndexFromCreateID(&id)) {
            mDirty = true;
            data.reset();
            save->setSportsPlayerData(data, i);
        }
    }
}

void RPSportsKokeshiMgr::CheckPartyData() {
    mDirty = false;
    RPSysSaveDataMgr* save = RPSysSaveDataMgr::GetInstance();
    for (int i = 0; i < 100; ++i) {
        RPPartyPlayerData data = save->getPartyPlayerData(i);
        RFLCreateID id;
        data.getCreateID(&id);
        if (HasID(id) && i != RPSysKokeshiManager::GetOfficialDBIndexFromCreateID(&id)) {
            mDirty = true;
            data.reset();
            save->setPartyPlayerData(data, i);
        }
    }
}

void RPSportsKokeshiMgr::Sort() {
    int firstNew = 0;
    if (RPSysProjectLocal::GetInstance()->getPackType() == RPSysSceneCreator::cPackType_SportsPack) {
        CheckSportsData();
        for (int i = 0; i < mCount[0] - 1; ++i) {
            for (int j = i + 1; j < mCount[0]; ++j) {
                int a = mHeads[0][i]->GetGenInfo().GetLocation().GetIndex();
                int b = mHeads[0][j]->GetGenInfo().GetLocation().GetIndex();
                u32 first = RPSysSaveDataMgr::GetInstance()->getSportsPlayerData(a).getDebutTime();
                u32 second = RPSysSaveDataMgr::GetInstance()->getSportsPlayerData(b).getDebutTime();
                if (first < second) {
                    RPSportsKokeshiHead* temp = mHeads[0][i];
                    mHeads[0][i] = mHeads[0][j];
                    mHeads[0][j] = temp;
                }
            }
        }
        for (int i = 0; i < mCount[0]; ++i) {
            int idx = mHeads[0][i]->GetGenInfo().GetLocation().GetIndex();
            if (RPSysSaveDataMgr::GetInstance()->getSportsPlayerData(idx).getDebutTime() == 0) {
                firstNew = i;
                break;
            }
        }
    } else {
        CheckPartyData();
        for (int i = 0; i < mCount[0] - 1; ++i) {
            for (int j = i + 1; j < mCount[0]; ++j) {
                int a = mHeads[0][i]->GetGenInfo().GetLocation().GetIndex();
                int b = mHeads[0][j]->GetGenInfo().GetLocation().GetIndex();
                u32 first = RPSysSaveDataMgr::GetInstance()->getPartyPlayerData(a).getDebutTime();
                u32 second = RPSysSaveDataMgr::GetInstance()->getPartyPlayerData(b).getDebutTime();
                if (first < second) {
                    RPSportsKokeshiHead* temp = mHeads[0][i];
                    mHeads[0][i] = mHeads[0][j];
                    mHeads[0][j] = temp;
                }
            }
        }
        for (int i = 0; i < mCount[0]; ++i) {
            int idx = mHeads[0][i]->GetGenInfo().GetLocation().GetIndex();
            if (RPSysSaveDataMgr::GetInstance()->getPartyPlayerData(idx).getDebutTime() == 0) {
                firstNew = i;
                break;
            }
        }
    }
    for (; firstNew < mCount[0] - 1; ++firstNew) {
        if (!mHeads[0][firstNew]->IsFavorite()) {
            for (int j = firstNew + 1; j < mCount[0]; ++j) {
                if (mHeads[0][j]->IsFavorite()) {
                    RPSportsKokeshiHead* temp = mHeads[0][firstNew];
                    mHeads[0][firstNew] = mHeads[0][j];
                    mHeads[0][j] = temp;
                }
            }
        }
    }
}

extern "C" void fn_801DABE8(RPGrpLightManager*, void*);
extern "C" void fn_801DAABC(EGG::LightTextureManager*, void*);

void RPSportsKokeshiMgr::Load(EGG::Archive* archive) {
    RPSysKokeshiManager::CreateLightTexture(mScene);
    void* light = RPSysResourceManager::GetFileFromArchive(archive, "Environment/scene_Light.plight");
    fn_801DABE8(static_cast<RPGrpLightManager*>(RPGrpModelManager::GetCurrent()->GetLightManager(mScene)), light);
    void* map = RPSysResourceManager::GetFileFromArchive(archive, "Environment/scene_Lm.plmap");
    RPGrpDrawPathLightMap* path = RPGrpModelManager::GetCurrent()->GetDrawPathManager(mScene)->GetDrawPathLightMap();
    path->GetTextureManager()->setFlag2();
    fn_801DAABC(path->GetTextureManager(), map);
    RPSysKokeshiOverloadInfo overload;
    overload.SetClothesType(4);
    for (int group = 0; group < 6; ++group) {
        for (int i = 0; i < mCount[group]; ++i) {
            if (mHeads[group][i]) {
                mHeads[group][i]->LoadResource(&overload);
                mHeads[group][i]->GetHeadModel()->SetDrawScene(mScene);
                mHeads[group][i]->GetBodyModel()->SetDrawScene(mScene);
                mHeads[group][i]->ApplyLightTexture(mScene);
            }
        }
    }
    Sort();
}

void RPSportsKokeshiMgr::Reset() {
    mVisible = false;
    mAlpha = 0;
    mOffset = -2.0f;
    mScale = 14.0f;
    mpCamera->SetPosition(nw4r::math::VEC3(0.0f, 0.0f, 50.0f));
    for (int group = 0; group < 6; ++group) {
        for (int i = 0; i < mCount[group]; ++i) {
            mHeads[group][i]->Init();
            Hide(group, i);
        }
    }
    Highlight(0);
}

void RPSportsKokeshiMgr::Update() {
    if (mVisible) {
        mAlpha += 30;
        if (mAlpha > 255) {
            mAlpha = 255;
        }
    } else {
        mAlpha -= 30;
        if (mAlpha < 0) {
            mAlpha = 0;
        }
    }
    u8 alpha = GetAlpha();
    EGG::DrawPathXluSnap* snap = RPGrpModelManager::GetCurrent()->GetDrawPathManager(1)->GetDrawPathXluSnap()->GetXluSnap();
    // The effect's alpha has no public setter yet.
    reinterpret_cast<u8*>(snap)[0x7D] = alpha;
    mpCamera->CalcMatrix();
    for (int group = 0; group < 6; ++group) {
        for (int i = 0; i < mCount[group]; ++i) {
            if (mBinding[group].panes[i]) {
                EGG::Vector3f scale(mScale, mScale, mScale);
                if (mBinding[group].scales[i]) {
                    scale = GetScale(mBinding[group].scales[i]);
                }
                EGG::Matrix34f matrix = GetMatrix(mBinding[group].panes[i]);
                mHeads[group][i]->SetTransform(matrix, scale);
                mHeads[group][i]->Calc(mAlpha != 255);
            }
        }
    }
    mpStore->calc();
}

void RPSportsKokeshiMgr::SetView(int mode, int size) {
    const f32 settings[5][2] = {
        {-2.0f, 14.0f}, {6.0f, 18.0f}, {6.0f, 18.0f}, {5.0f, 17.0f}, {2.0f, 16.0f}
    };
    size = mode == 2 ? size : 0;
    mOffset = settings[size][0];
    mScale = settings[size][1];
    RPGrpScreen* screen = RPGrpRenderer::GetCurrent()->GetView(mView)->GetScreen();
    const f32 y = screen->GetPosition().y;
    if (mode == 0) {
        if (EGG::Screen::GetTVMode() == EGG::Screen::TV_MODE_STD) {
            nw4r::math::VEC2 pos(38.0f, y);
            screen->SetPosition(pos);
            screen->SetSizeX(532.0f);
        } else {
            nw4r::math::VEC2 pos(51.0f, y);
            screen->SetPosition(pos);
            screen->SetSizeX(734.0f);
        }
    } else {
        nw4r::math::VEC2 pos(0.0f, y);
        screen->SetPosition(pos);
        screen->SetSizeX(EGG::Screen::GetSizeXMax());
    }
}

EGG::Matrix34f RPSportsKokeshiMgr::GetMatrix(const nw4r::lyt::Pane* pane) const {
    nw4r::math::MTX34 global = pane->GetGlobalMtx();
    EGG::Vector3f position;
    nw4r::math::VEC2 screen(global._03, global._13);
    RPGrpRenderer::GetCurrent()->GetView(mView)->GetScreenToWorld(&position, screen);
    position.y += mOffset;
    nw4r::math::MTX34 view = mpCamera->GetViewMatrix();
    EGG::Vector3f origin(view._03, view._13, view._23);
    EGG::Vector3f forward = origin - position;
    EGG::Vector3f up(0.0f, 1.0f, 0.0f);
    EGG::Vector3f right = up.cross(forward);
    up = forward.cross(right);
    right.normalise();
    up.normalise();
    forward.normalise();
    EGG::Matrix34f result;
    result._00 = right.x;
    result._10 = right.y;
    result._20 = right.z;
    result._01 = up.x;
    result._11 = up.y;
    result._21 = up.z;
    result._02 = forward.x;
    result._12 = forward.y;
    result._22 = forward.z;
    result._03 = position.x;
    result._13 = position.y;
    result._23 = position.z;
    return result;
}
