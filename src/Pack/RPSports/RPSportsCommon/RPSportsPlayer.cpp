#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPlayer.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsScore.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPSystem/RPSysPlayer.h>
#include <Pack/RPSystem/RPSysSystem.h>

inline bool RPSportsPlayer::HasAllMedals(int medal) const {
    RPSportsPlayerData* pData = GetData();
    for (int sport = 0; sport < 5; ++sport) {
        for (int game = 0; game < 3; ++game) {
            if (pData->getTrainingMedal(
                    static_cast<RPSportsPlayerData::ESport>(sport),
                    static_cast<RPSportsPlayerData::EGame>(game)) < medal) {
                return false;
            }
        }
    }
    return true;
}

// The original dispatches sport 3 to the Box data accessors and sport 4 to
// Bow. Preserve these targets until the save data names are confirmed.
inline u16 RPSportsPlayer::GetTrainingValue(RPSportsPlayerData* pData) const {
    RPSportsPlayerData::EGame game = GetEvent();
    u16 value = 0;
    switch (mSport) {
    case RPSportsPlayerData::ESport_Bsb:
        break;
    case RPSportsPlayerData::ESport_Tns:
        value = pData->getTnsTrainingBest(game);
        break;
    case RPSportsPlayerData::ESport_Gol:
        value = pData->getGolTrainingBest(game);
        break;
    case RPSportsPlayerData::ESport_Bow:
        value = pData->getBoxTrainingBest(game);
        break;
    case RPSportsPlayerData::ESport_Box:
        value = pData->getBowTrainingBest(game);
        break;
    }
    return value;
}

inline RPSportsPlayerData* RPSportsPlayer::GetData() const {
    return mpPlayer != NULL ? mpPlayer->getSportsPlayerData() : mpGuest;
}

inline RPSportsPlayerData::EGame RPSportsPlayer::GetEvent() const {
    return static_cast<RPSportsPlayerData::EGame>(
        RPSportsStaticMem::GetInstance()->GetCurrentEvent());
}

RPSportsPlayer::RPSportsPlayer() {
    mSport = RPSportsPlayerData::ESport_Bsb;
    mpPlayer = NULL;
    mpIcon = NULL;
    mIndex = 0;
    mUnk14 = 0;
    mpOriginal = NULL;
    mpGuest = NULL;
    mUnk28 = false;
    mUnk29 = false;
    mNewChampion = false;
    mUnk3A = false;
    mUnk20 = 0;
    mUnk24 = 0;
    for (int i = 0; i < 10; ++i) {
        mFlags[i] = false;
    }
    for (int i = 0; i < 5; ++i) {
        mNewAllMedals[i] = false;
    }
}

RPSportsPlayer::~RPSportsPlayer() {}

void RPSportsPlayer::CreateKokeshi() {
    RPSportsStaticMem* pMem = RPSportsStaticMem::GetInstance();
    RPSysKokeshiGenInfo info;
    info.SetWidth(128);
    info.SetHeight(128);
    info.SetOverSampling(true);
    info.SetIconBGType(RFLIconBG_Direct);
    info.SetIconBGColor(EGG::DrawGX::BLACK);
    info.SetEdgeColor(EGG::DrawGX::BLACK);
    info.SetEdgeWidth(3);
    if (pMem->GetMode() == 2) {
        info.SetEdge(true);
        info.SetIconView(RPSysKokeshiManager::cIconView_Front);
    } else {
        info.SetIconView(RPSysKokeshiManager::cIconView_CloseUp);
        info.SetEdge(false);
    }
    info.SetGenType(RPSysKokeshiManager::cGenType_Player);
    info.SetPlayerNo(mIndex);
    mpIcon = new RPSysKokeshiIcon(&info);
}

void RPSportsPlayer::LoadResource() {
    mpIcon->LoadResource(NULL);
}

const wchar_t* RPSportsPlayer::GetName() const {
    return mpIcon->GetName();
}

const wchar_t* RPSportsPlayer::GetProLabel() const {
    f32 skill = GetSkillLevel(0);
    return GetProLabel(skill);
}

RPSysKokeshiIcon* RPSportsPlayer::GetIcon() const {
    return mpIcon;
}

RPSportsPlayerData::EHand RPSportsPlayer::GetHandPrimary() const {
    return GetData()->getHandPrimary(mSport);
}

RPSportsPlayerData::EHand RPSportsPlayer::GetHandSecondary() const {
    return GetData()->getHandSecondary(mSport);
}

bool RPSportsPlayer::IsPro() const {
    f32 skill = GetSkillLevel(0);
    return skill >= 1000.0f;
}

f32 RPSportsPlayer::GetSkillLevel(int index) const {
    RPSportsPlayerData* pData = GetData();
    f32 skill = pData->getSkillLevel(mSport);
    if (index > 0) {
        f32 offset = 0.1f * pData->getSkillGraphPoint(mSport, index - 1);
        skill += offset;
    }
    return skill;
}

void RPSportsPlayer::SetSkillLevel(f32 skill) {
    RPSportsPlayerData* pData = GetData();
    f32 old = pData->getSkillLevel(mSport);
    int current = int(10.0f * skill);
    int previous = int(10.0f * old);
    s16 delta = previous - current;
    int index = 48;
    for (int i = 0; i < 48; ++i, --index) {
        s16 point = pData->getSkillGraphPoint(mSport, index - 1);
        pData->setSkillGraphPoint(delta + point, mSport, index);
    }
    pData->setSkillGraphPoint(delta, mSport, index);
    pData->setSkillLevel(mSport, skill);
}

RPTime16 RPSportsPlayer::GetStandardFirstDate() const {
    return GetData()->getStandardFirstDate(mSport);
}

RPTime16 RPSportsPlayer::GetTrainingFirstDate() const {
    return GetData()->getTrainingFirstDate(mSport, GetEvent());
}

void RPSportsPlayer::AddStandardPlayCount(int amount) {
    u16 count = GetData()->getStandardPlayCount(mSport);
    if (count == 0) {
        RPTime16 date = RPSysSystem::GetInstance()->getCalendarTime16();
        GetData()->setStandardFirstDate(date, mSport);
    }
    if (count + amount <= 0xFFFF) {
        count += amount;
    }
    GetData()->setStandardPlayCount(count, mSport);
}

u16 RPSportsPlayer::GetStandardPlayCount() const {
    return GetData()->getStandardPlayCount(mSport);
}

void RPSportsPlayer::IncrementTrainingPlayCount() {
    u16 count = GetData()->getTrainingPlayCount(mSport, GetEvent());
    if (count == 0) {
        RPTime16 date = RPSysSystem::GetInstance()->getCalendarTime16();
        GetData()->setTrainingFirstDate(date, mSport, GetEvent());
    }
    if (count < 0xFFFF) {
        ++count;
    }
    GetData()->setTrainingPlayCount(count, mSport, GetEvent());
}

u16 RPSportsPlayer::GetTrainingPlayCount() const {
    return GetData()->getTrainingPlayCount(mSport, GetEvent());
}

u8 RPSportsPlayer::GetTrainingMedal() const {
    return GetData()->getTrainingMedal(mSport, GetEvent());
}

void RPSportsPlayer::SetTrainingMedal(u8 medal) {
    SetTrainingMedal(medal, mSport, GetEvent());
}

bool RPSportsPlayer::IsDefeatChampion() const {
    return GetData()->isDefeatChampion(mSport);
}

void RPSportsPlayer::SetDefeatChampion() {
    RPSportsPlayerData* pData = GetData();
    if (!pData->isDefeatChampion(mSport)) {
        mNewChampion = true;
    } else {
        mNewChampion = false;
    }
    pData->setDefeatChampion(mSport);
}

f32 RPSportsPlayer::GetTnsDifficulty() const {
    return GetData()->getTnsDifficulty();
}

void RPSportsPlayer::SetTnsDifficulty(f32 value) {
    GetData()->setTnsDifficulty(value);
}

f32 RPSportsPlayer::GetTnsSuccess() const {
    return GetData()->getTnsSuccess();
}

void RPSportsPlayer::SetTnsSuccess(f32 value) {
    GetData()->setTnsSuccess(value);
}

u8 RPSportsPlayer::GetBsbHomerunRunsBest() const {
    return GetData()->getBsbHomerunRunsBest();
}

u8 RPSportsPlayer::GetBsbUchiwakeBest() const {
    return GetData()->getBsbUchiwakeBest();
}

u8 RPSportsPlayer::GetBsbRenzokuBest() const {
    return GetData()->getBsbRenzokuBest();
}

u16 RPSportsPlayer::GetBowStandardBest() const {
    return GetData()->getBowStandardBest();
}

void RPSportsPlayer::SetBowStandardBest(u16 value) {
    GetData()->setBowStandardBest(value);
}

u8 RPSportsPlayer::GetBowPerfectCount() const {
    return GetData()->getBowPerfectCount();
}

void RPSportsPlayer::SetBowPerfectCount(u8 value) {
    GetData()->setBowPerfectCount(value);
}

s8 RPSportsPlayer::GetGolStandardBest(
    RPSportsPlayerData::ECourse course) const {
    return GetData()->getGolStandardBest(course);
}

void RPSportsPlayer::SetGolStandardBest(int value,
                                        RPSportsPlayerData::ECourse course) {
    GetData()->setGolStandardBest(value, course);
}

u8 RPSportsPlayer::GetGolAceCount() const {
    return GetData()->getGolAceCount();
}

void RPSportsPlayer::SetGolAceCount(u8 value) {
    GetData()->setGolAceCount(value);
}

bool RPSportsPlayer::GetFlag(int index) const {
    return mFlags[index];
}

void RPSportsPlayer::SetFlag(int index, bool value) {
    mFlags[index] = value;
}

RPSportsScore RPSportsPlayer::GetTrainingBest() const {
    return GetTrainingBest(GetData());
}

void RPSportsPlayer::SetTrainingBest(const RPSportsScore& rScore) {
    RPSportsScore score(rScore);
    RPSportsPlayerData::EGame game = GetEvent();
    switch (mSport) {
    case RPSportsPlayerData::ESport_Bsb:
        switch (game) {
        case RPSportsPlayerData::EGame_1st:
            SetBsbHomerunRunsBest(score.GetScore(0));
            SetBsbHomerunDistBest(score.GetScore(1));
            break;
        case RPSportsPlayerData::EGame_2nd:
            SetBsbUchiwakeBest(score.GetScore(0));
            break;
        case RPSportsPlayerData::EGame_3rd:
            SetBsbRenzokuBest(score.GetScore(0));
            break;
        }
        break;
    case RPSportsPlayerData::ESport_Bow:
        SetTrainingValue(score.GetScore(0));
        mUnk20 = score.GetScore(1);
        mUnk24 = score.GetScore(2);
        break;
    default:
        SetTrainingValue(score.GetScore(0));
        break;
    }
}

void RPSportsPlayer::SetTrainingValue(u16 value) {
    RPSportsPlayerData::EGame game = GetEvent();
    RPSportsPlayerData* pData = GetData();
    switch (mSport) {
    case RPSportsPlayerData::ESport_Bsb:
        break;
    case RPSportsPlayerData::ESport_Tns:
        pData->setTnsTrainingBest(value, game);
        break;
    case RPSportsPlayerData::ESport_Gol:
        pData->setGolTrainingBest(value, game);
        break;
    case RPSportsPlayerData::ESport_Bow:
        pData->setBoxTrainingBest(value, game);
        break;
    case RPSportsPlayerData::ESport_Box:
        pData->setBowTrainingBest(value, game);
        break;
    }
}

bool RPSportsPlayer::WasPro() const {
    f32 skill = mpOriginal->getSkillLevel(mSport);
    return skill >= 1000.0f;
}

RPSportsScore RPSportsPlayer::GetOriginalTrainingBest() const {
    return GetTrainingBest(mpOriginal);
}

u16 RPSportsPlayer::GetOriginalBowBest() const {
    return mpOriginal->getBowStandardBest();
}

s8 RPSportsPlayer::GetOriginalGolBest(
    RPSportsPlayerData::ECourse course) const {
    return mpOriginal->getGolStandardBest(course);
}

void RPSportsPlayer::Init(const RPSysPlayer* pPlayer, s32 index) {
    if (pPlayer != NULL) {
        mpPlayer = pPlayer;
        mpOriginal = new RPSportsPlayerData();
        *mpOriginal = *mpPlayer->getSportsPlayerData();
    } else {
        mpGuest = new RPSportsPlayerData();
        mpGuest->reset();
    }
    mIndex = index;
}

RPSportsScore RPSportsPlayer::GetTrainingBest(RPSportsPlayerData* pData) const {
    RPSportsPlayerData::EGame game = GetEvent();
    RPSportsScore score;
    score.SetSport(mSport);
    score.SetEvent(0);
    score.SetFormat(game);
    switch (mSport) {
    case RPSportsPlayerData::ESport_Bsb:
        switch (game) {
        case RPSportsPlayerData::EGame_1st:
            score.SetScore(0, GetBsbHomerunRunsBest(pData));
            score.SetScore(1, GetBsbHomerunDistBest(pData));
            break;
        case RPSportsPlayerData::EGame_2nd:
            score.SetScore(0, GetBsbUchiwakeBest(pData));
            break;
        case RPSportsPlayerData::EGame_3rd:
            score.SetScore(0, GetBsbRenzokuBest(pData));
            break;
        }
        break;
    case RPSportsPlayerData::ESport_Bow:
        score.SetScore(0, GetTrainingValue(pData));
        score.SetScore(1, mUnk20);
        score.SetScore(2, mUnk24);
        break;
    default:
        score.SetScore(0, GetTrainingValue(pData));
        break;
    }
    return score;
}

const wchar_t* RPSportsPlayer::GetProLabel(f32 skill) const {
    if (skill >= 1000.0f) {
        RPSysMessage* pMessage = RPSportsBaseScene::GetInstance()->GetMessage();
        if (pMessage != NULL) {
            return pMessage->GetMsg(0x74E0, 0);
        }
    }
    return RPSportsBaseScene::GetEmptyMessage();
}

void RPSportsPlayer::SetTrainingMedal(u8 medal,
                                      RPSportsPlayerData::ESport sport,
                                      RPSportsPlayerData::EGame game) {
    RPSportsPlayerData* pData = GetData();
    bool hadAll[5];
    for (int i = 0; i < 5; ++i) {
        hadAll[i] = HasAllMedals(i);
    }
    pData->setTrainingMedal(medal, sport, game);
    for (int i = 0; i < 5; ++i) {
        if (!hadAll[i] && HasAllMedals(i)) {
            mNewAllMedals[i] = true;
        } else {
            mNewAllMedals[i] = false;
        }
    }
}
