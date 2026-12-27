#include <Pack/RPSports/RPBoxScene/RPBoxMiiManager.h>
#include <Pack/RPSports/RPBoxScene/RPBoxContext.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsAppMiiManager.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsCpuData.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayerMgr.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility/RPUtlRandom.h>

extern "C" f32 fn_801EFA00(void*, int);
extern "C" bool fn_802CB9CC(BoxMatch*, int);
extern "C" void* fn_802CA950(const char*);
extern const u16 lbl_804C53D0;

u16 lbl_804BE930 = 1500;
u16 lbl_804BE932 = 1600;
u16 lbl_804BE934 = 50;

static const char* sBodyAnimations[] = {
    "box_wait1R", "box_down1R",
    "box_down2R", "box_pose_waitR",
    "box_pose_walkR", "box_c_nobR",
    "box_c_waitR", "box_c_weaveR",
    "box_c_shadowR", "box_c_throw1_cR",
    "box_c_throw1_1R", "box_c_throw1_2R",
    "box_c_throw1_1L", "box_c_throw1_2L",
    "box_c_throw2_L", "box_c_throw2_R",
};

static const char* sPunchAnimations[] = {
    "box_punch_jab_R", "box_punch_straight_l_R",
    "box_punch_straight_r_R", "box_punch_upper_l_R",
    "box_punch_upper_r_R", "box_punch_hook_l_R",
    "box_punch_hook_r_R", "box_punch_jab_L",
    "box_punch_straight_l_L", "box_punch_straight_r_L",
    "box_punch_upper_l_L", "box_punch_upper_r_L",
    "box_punch_hook_l_L", "box_punch_hook_r_L",
};

RPBoxMiiManager::RPBoxMiiManager() : mpDatabase(NULL) {
    for (int i = 0; i < 6; ++i) {
        mSlots[i].avatar = NULL;
        mSlots[i].icon = NULL;
    }
}

RPBoxMiiManager::~RPBoxMiiManager() {}

void RPBoxMiiManager::Create() {
    RPSportsCpuData* cpu = lbl_804BF958->cpuData;
    int players = RPSportsPlayerMgr::GetInstance()->GetPlayerNum();
    RPSysMiddleDBGenInfo database;
    RPSportsAppMiiManager* miis = RPSysResourceManager::GetInstance()->GetAppMiiManager();
    database.SetType(RFLMiddleDBType_UserSet);
    database.SetNum(cpu->GetCount() + 4);
    database.SetMiiManager(miis);
    mpDatabase = new RPSysMiddleDB(&database);

    RPSysKokeshiLocation location;
    location.SetDataSource(RFLDataSource_Middle);
    location.SetMiddleDB(mpDatabase);
    for (int i = 0; i < 6; ++i) {
        mSlots[i].flags = 0;
        mSlots[i].cpuIndex = -1;
        RPSysKokeshiGenInfo info;
        info.SetViewNum(3);
        info.SetResolution(RFLResolution_128M);
        info.SetExpressionFlag(0x21);
        info.SetBodyType(7);
        if (i < players) {
            info.SetGenType(RPSysKokeshiManager::cGenType_Player);
            info.SetPlayerNo(i);
            mSlots[i].flags |= 3;
        } else if (i == 4) {
            mDifficulty = GetSkill(0) / lbl_804BE930;
            if (mDifficulty > 1.0f) {
                mDifficulty = 1.0f;
            }
            if (0.0f < mDifficulty && mDifficulty < 1.0f) {
                f32 level = 0.0f;
                while (level <= 0.0f || level >= 1.0f) {
                    f32 range = f32(lbl_804BE934) / lbl_804BE930;
                    f32 sample = RPUtlRandom::getF32();
                    f32 offset = range * sample;
                    level = mDifficulty + offset;
                }
                mDifficulty = level;
            }
            mRank = 38.0f * (1.0f - mDifficulty);
            if (1.0f != mDifficulty && mRank == 0) {
                mRank = 1;
            }
            if (mRank == 0 && GetSkill(0) >= lbl_804BE932 &&
                fn_802CB9CC(lbl_804BF958->match, 0)) {
                mRank = 39.0f * RPUtlRandom::getF32();
            }
            mSlots[i].cpuIndex = cpu->FindBoxingPlayer(s16(mRank))->GetIndex();
            mpDatabase->SetCurrentIndex(mSlots[i].cpuIndex);
            info.SetGenType(RPSysKokeshiManager::cGenType_Friend);
            info.SetLocation(location);
            mSlots[i].flags |= 2;
        } else if (i == 5) {
            mSlots[i].cpuIndex = 24;
            mpDatabase->SetCurrentIndex(24);
            info.SetBodyType(8);
            info.SetGenType(RPSysKokeshiManager::cGenType_Friend);
            info.SetLocation(location);
            mSlots[i].flags |= 2;
        }

        if (mSlots[i].flags & 2) {
            mSlots[i].avatar = new RPSysKokeshi(&info);
            RPSysKokeshiGenInfo icon(mSlots[i].avatar->GetGenInfo());
            icon.SetGenType(RPSysKokeshiManager::cGenType_Direct);
            icon.SetWidth(56);
            icon.SetHeight(56);
            icon.SetOverSampling(true);
            icon.SetIconBGType(RFLIconBG_Direct);
            icon.SetIconView(RPSysKokeshiManager::cIconView_Front);
            mSlots[i].icon = new RPSysKokeshiIcon(&icon);
        }
    }
    mRecord = 0;
}

void RPBoxMiiManager::LoadResource() {
    for (int i = 0; i < 6; ++i) {
        if (!(mSlots[i].flags & 2)) {
            continue;
        }
        RPSysKokeshiOverloadInfo info;
        info.SetClothesType(8 + (i == 5));
        mSlots[i].avatar->LoadResource(&info);
        mSlots[i].avatar->ApplyLightTexture(0);
        mSlots[i].avatar->GetHeadModel()->CreateBoundingInfo(1);
        RPGrpModel* body = mSlots[i].avatar->GetBodyModel();
        body->CreateBoundingInfo(1);
        mSlots[i].avatar->GetLeftHandModel()->CreateBoundingInfo(1);
        mSlots[i].avatar->GetRightHandModel()->CreateBoundingInfo(1);

        RPGrpHandle poses = RPGrpModelResManager::GetCurrent()->CreateData(
            RPGrpModelResManager::Type_ResFile, fn_802CA950("G3D/box_avatarC0.brres"));
        RPGrpHandle punches = RPGrpModelResManager::GetCurrent()->CreateData(
            RPGrpModelResManager::Type_ResFile, fn_802CA950("G3D/box_punch.brres"));
        body->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Chr, 30);
        for (int j = 0; j < 16; ++j) {
            body->GetModelAnm()->RegistFromResFile(
                RPGrpModelAnm::Anm_Chr, j, poses, sBodyAnimations[j]);
        }
        for (int j = 16; j < 30; ++j) {
            body->GetModelAnm()->RegistFromResFile(
                RPGrpModelAnm::Anm_Chr, j, punches, sPunchAnimations[j - 16]);
        }
    }
    for (int i = 0; i < 2; ++i) {
        mpRecords[i] = new RPGrpModelRecord(lbl_804C53D0, mSlots[0].avatar->GetBodyModel());
        mpRecords[i]->Clear();
    }
}

void RPBoxMiiManager::Reset() {
    mRecord = 0;
    for (int i = 0; i < 2; ++i) {
        mpRecords[i]->Clear();
    }
}

void RPBoxMiiManager::BindModels(u8 slot, Models& models) {
    models.head = mSlots[slot].avatar->GetHeadModel();
    models.body = mSlots[slot].avatar->GetBodyModel();
    models.leftHand = mSlots[slot].avatar->GetLeftHandModel();
    models.rightHand = mSlots[slot].avatar->GetRightHandModel();
    models.body->SetRecord(mpRecords[mRecord]);
    mpRecords[mRecord]->Clear();
    if (++mRecord >= 2) {
        mRecord = 0;
    }
}

f32 RPBoxMiiManager::GetSkill(int player) const {
    if (lbl_804BF958->skill == NULL) {
        return 0.0f;
    } else {
        return fn_801EFA00(lbl_804BF958->skill, player);
    }
}

const wchar_t* RPBoxMiiManager::GetName(u8 slot) const {
    if (mSlots[slot].flags & 1) {
        return mSlots[slot].avatar->GetName();
    }
    return lbl_804BF958->cpuData->GetPlayer(u16(mSlots[slot].cpuIndex))->GetName();
}

s16 RPBoxMiiManager::GetCpuIndex(u8 slot) const {
    return mSlots[slot].cpuIndex;
}

s16 RPBoxMiiManager::GetCpuRank(u8 slot) const {
    s16 index = mSlots[slot].cpuIndex;
    if (index != -1) {
        return lbl_804BF958->cpuData->GetPlayer(index)->GetBoxingRank();
    }
    return -1;
}

int RPBoxMiiManager::GetHand(u8 slot) const {
    s16 index = mSlots[slot].cpuIndex;
    if (index == -1) {
        return RPSportsPlayerMgr::GetInstance()->GetPlayer(slot)->GetHandPrimary();
    }
    return lbl_804BF958->cpuData->GetPlayer(u16(index))->GetBoxingHand() == 1;
}

bool RPBoxMiiManager::IsChampion(u8 slot) const {
    return mSlots[slot].cpuIndex == 24;
}
