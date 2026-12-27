#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbFielderManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsbFielder.h>
#include <Pack/RPSports/RPBsbScene/RPBsbTrainingBall.h>
#include <float.h>

using nw4r::math::VEC3;


extern "C" {
void fn_801BEB18(EGG::Matrix34f*);
VEC3 fn_801BF1CC(const VEC3*, const VEC3*);
VEC3 fn_801BF308(const VEC3*, const VEC3*);
VEC3 fn_801BF32C(const VEC3*, f32);
void fn_802539B8(RPBsbTrainingBall*, RPBsbTrainingBall*);
VEC3 fn_80254AD0(RPBsbTrainingBallData*);
bool fn_80256B7C(RPBsbField*, RPBsbFieldTest*, RPBsbTrainingBall*);
bool fn_802629CC(RPBsbFielder*);
void fn_80263138(RPBsbFielder*);
void fn_80263140(RPBsbFielder*);
void fn_80263150(RPBsbFielder*, const VEC3*, int);
void fn_80263158(RPBsbFielder*);
void fn_802631B0(RPBsbFielder*);
void fn_802631C8(RPBsbFielder*, f32, f32);
}

static f32 sRefreshTime = 3.0f;
static int sProjectionFrames = 60;
static f32 sProjectionStep = 1.0f;
static int sLandingFrames = 60;
static f32 sLandingStep = 1.0f;
static f32 sCatchRange = 10.0f;

extern "C" void fn_802656A0() {}

#pragma push
#pragma force_active on
DECL_SECTION(".ctors")
void (*gFielderManagerInit)() = fn_802656A0;
#pragma pop

RPBsbFielderManager::RPBsbFielderManager()
    : mState(0), mTeam(0), mNearest(-1), mTimer(0.0f), mpBall(NULL),
      mpProjection(NULL), mpLanding(NULL), mpField(NULL), mpUnk48(NULL) {
    for (int i = 0; i < Count; ++i) {
        mpFielders[i] = NULL;
    }
}

RPBsbFielderManager::~RPBsbFielderManager() {}

void RPBsbFielderManager::Create(RPBsbField* field) {
    mpField = field;
    mpProjection = new RPBsbTrainingBall();
    mpLanding = new RPBsbTrainingBall();
}

void RPBsbFielderManager::SetFielder(int, int index, RPBsbFielder* fielder) {
    mpFielders[index] = fielder;
}

void RPBsbFielderManager::Reset() {
    mState = 0;
    mpProjection->Reset();
    mpLanding->Reset();
    mNearest = -1;
    mLandingPosition.x = mLandingPosition.y = mLandingPosition.z = 0.0f;
    mProjectedPosition.x = mProjectedPosition.y = mProjectedPosition.z = 0.0f;
    mRotation.x = mRotation.y = mRotation.z = 0.0f;
    for (int i = 0; i < Count; ++i) {
        mDistanceOrder[i] = 0;
        mInfieldOrder[i] = 0;
        mOutfieldOrder[i] = 0;
    }
}

void RPBsbFielderManager::ResetFielders() {
    for (int i = 0; i < Count; ++i) {
        RPBsbFielder* fielder = mpFielders[i];
        fielder->Reset();
        fn_802631B0(fielder);
    }
}

void RPBsbFielderManager::SetTeamTransform() {
    VEC3 pos = mpField->GetTeamPosition(mTeam);
    EGG::Matrix34f mtx;
    fn_801BEB18(&mtx);
    mtx._03 = pos.x;
    mtx._13 = pos.y;
    mtx._23 = pos.z;
    for (int i = 0; i < Count; ++i) {
        RPBsbFielder* fielder = mpFielders[i];
        fielder->mTransform = mtx;
        fn_80263158(fielder);
    }
}

static inline void CopyPosition(VEC3& dst, const VEC3& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

void RPBsbFielderManager::SetBasePositions() {
    for (int i = 0; i < Count; ++i) {
        RPBsbFielder* fielder = mpFielders[i];
        CopyPosition(fielder->mBasePos, mpField->GetFielderPosition(fielder->mUnk114));
    }
}

void RPBsbFielderManager::BeginFielding() {
    for (int i = 0; i < Count; ++i) {
        fn_80263138(mpFielders[i]);
    }
}

VEC3 RPBsbFielder::GetBasePosition() const {
    VEC3 pos;
    CopyPosition(pos, mBasePos);
    return pos;
}

void RPBsbFielderManager::ReturnToBase() {
    for (int i = 0; i < Count; ++i) {
        RPBsbFielder* fielder = mpFielders[i];
        VEC3 pos = fielder->GetBasePosition();
        fn_80263150(fielder, &pos, 1);
        if (fn_802629CC(fielder)) {
            fn_802631C8(fielder, 2.0f, 1.0f);
        } else {
            fn_802631C8(fielder, 3.0f, 1.0f);
        }
    }
}

void RPBsbFielderManager::ResetTransforms() {
    for (int i = 0; i < Count; ++i) {
        mpFielders[i]->ResetTransform();
    }
}

void RPBsbFielderManager::StopOthers(int position) {
    for (int i = 0; i < Count; ++i) {
        RPBsbFielder* fielder = mpFielders[i];
        if (position != fielder->mUnk114) {
            fn_80263140(fielder);
        }
    }
}

bool RPBsbFielderManager::FindActive(int* position) const {
    for (int i = 0; i < Count; ++i) {
        RPBsbFielder* fielder = mpFielders[i];
        if (fielder->VF_0x50()) {
            if (position != NULL) {
                *position = fielder->mUnk114;
            }
            return true;
        }
    }
    return false;
}

bool RPBsbFielderManager::AnyThrowing() const {
    for (int i = 0; i < Count; ++i) {
        if (mpFielders[i]->VF_0x5C()) {
            return true;
        }
    }
    return false;
}

bool RPBsbFielderManager::FindCatcher(int* position) const {
    for (int i = 0; i < Count; ++i) {
        RPBsbFielder* fielder = mpFielders[i];
        if (fielder->VF_0x54() || fielder->VF_0x58()) {
            if (position != NULL) {
                *position = fielder->mUnk114;
            }
            return true;
        }
    }
    return false;
}

bool RPBsbFielderManager::AllReady() const {
    for (int i = 0; i < Count; ++i) {
        if (!mpFielders[i]->IsReady()) {
            return false;
        }
    }
    return true;
}

VEC3 RPBsbFielderManager::GetBallPosition() const {
    return fn_80254AD0(mpProjection->data);
}

bool RPBsbFielderManager::HasLanded() const {
    return mpProjection->data->landed;
}

VEC3 RPBsbFielderManager::GetLandingPosition() const {
    VEC3 pos;
    CopyPosition(pos, mLandingPosition);
    return pos;
}

VEC3 RPBsbFielderManager::GetProjectedPosition() const {
    VEC3 pos;
    CopyPosition(pos, mProjectedPosition);
    return pos;
}

bool RPBsbFielderManager::IsInfield(int position) const {
    if (position >= 1 && position <= 6) {
        return true;
    }
    return false;
}

RPBsbFielder* RPBsbFielderManager::GetFielder(int index) const {
    return mpFielders[index];
}

void RPBsbFielderManager::Draw() {
    for (int i = 0; i < Count; ++i) {
        RPBsbFielder* fielder = mpFielders[i];
        if (fielder != NULL) {
            CopyPosition(fielder->mRotation, mRotation);
            fielder->Draw();
        }
    }
}

void RPBsbFielderManager::SetBatterValue(int value) {
    for (int i = 0; i < Count; ++i) {
        if (mpFielders[i] != NULL) {
            mpFielders[i]->SetBatterValue(value);
        }
    }
}

void RPBsbFielderManager::ProjectBall(f32) {
    RPBsbTrainingBall* ball = mpProjection;
    RPBsbTrainingBallData* data = ball->data;
    static RPBsbFieldTest test;
    for (int i = 0; i < sProjectionFrames; ++i) {
        ball->Update(sProjectionStep);
        if (fn_80256B7C(mpField, &test, ball)) {
            CopyPosition(mProjectedPosition, fn_80254AD0(data));
            mProjectedPosition.y = 0.0f;
        }
    }
}

void RPBsbFielderManager::PredictLanding(f32 step) {
    RPBsbTrainingBallData* data = mpLanding->data;
    RPBsbTrainingBall* ball = mpLanding;
    static RPBsbFieldTest test;
    if (data->landed) {
        return;
    }
    for (int i = 0; i < sLandingFrames; ++i) {
        VEC3 before = fn_80254AD0(data);
        ball->Update(sLandingStep * step);
        VEC3 after = fn_80254AD0(data);
        if (fn_80256B7C(mpField, &test, ball)) {
            CopyPosition(mLandingPosition, after);
            mLandingPosition.y = 0.0f;
            break;
        }
        if (after.y < 0.0f) {
            VEC3 sum = fn_801BF308(&before, &after);
            CopyPosition(mLandingPosition, fn_801BF32C(&sum, 0.5f));
            mLandingPosition.y = 0.0f;
            data->landed = true;
            break;
        }
    }
}

static inline bool IsNearZero(const VEC3& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z <= FLT_EPSILON;
}

static inline VEC3 Difference(const VEC3& target, const VEC3& pos) {
    return fn_801BF1CC(&target, &pos);
}

void RPBsbFielderManager::SelectNearest() {
    RPBsbTrainingBallData* data = mpLanding->data;
    VEC3 target;
    CopyPosition(target, mLandingPosition);
    if (mNearest < 0 && data->landed && !IsNearZero(target)) {
        f32 distance[Count];
        for (int i = 0; i < Count; ++i) {
            VEC3 delta = Difference(target, mpFielders[i]->GetPosition());
            distance[i] = PSVECMag(delta);
        }
        f32 best = 9999.9f;
        RPBsbFielder* fielder;
        int nearest;
        int i;
        nearest = -1;
        for (i = 0; i < Count; ++i) {
            fielder = mpFielders[i];
            if (distance[i] < best) {
                nearest = fielder->mNumber;
                best = distance[i];
            }
        }
        if (best < sCatchRange) {
            mNearest = nearest;
        }
    }
}

// Rank ties in roster order by moving each duplicate to the next free slot.
void RPBsbFielderManager::RankByDistance(const VEC3& target) {
    f32 distance[Count];
    for (int i = 0; i < Count; ++i) {
        VEC3 delta = Difference(target, mpFielders[i]->GetPosition());
        distance[i] = PSVECMag(delta);
        mDistanceOrder[i] = 0;
    }
    RPBsbFielder* fielder;
    int i;
    int rank;
    for (i = 0; i < Count; ++i) {
        f32 value = distance[i];
        rank = 0;
        for (int j = 0; j < Count; ++j) {
            if (distance[j] < value) {
                ++rank;
            }
        }
        fielder = mpFielders[i];
        for (int j = 0; j < Count; ++j, ++rank) {
            if (mDistanceOrder[rank] == 0) {
                mDistanceOrder[rank] = fielder->mUnk114;
                break;
            }
        }
    }
}

static inline void NormalizeDirection(VEC3& v) {
    if (v.x != 0.0f || v.y != 0.0f || v.z != 0.0f) {
        PSVECNormalize(v, v);
    }
}

static inline f32 AngleCost(VEC3& pos, const VEC3& target) {
    VEC3 dir;
    pos.y = 0.0f;
    CopyPosition(dir, target);
    dir.y = 0.0f;
    NormalizeDirection(pos);
    NormalizeDirection(dir);
    f32 dot = nw4r::math::VEC3Dot(&pos, &dir);
    if (dot > 1.0f) {
        dot = 1.0f;
    } else if (dot < -1.0f) {
        dot = -1.0f;
    }
    return -1.0f * dot + 1.0f;
}

void RPBsbFielderManager::RankInfield(const VEC3& target) {
    f32 cost[Count];
    for (int i = 2; i <= 5; ++i) {
        VEC3 pos = mpFielders[i]->GetPosition();
        cost[i] = AngleCost(pos, target);
        mInfieldOrder[i] = 0;
    }
    RPBsbFielder* fielder;
    int i;
    int rank;
    for (i = 2; i <= 5; ++i) {
        f32 value = cost[i];
        int closer = 0;
        for (int j = 2; j <= 5; ++j) {
            if (cost[j] < value) {
                ++closer;
            }
        }
        rank = closer + 2;
        fielder = mpFielders[i];
        for (int j = 2; j <= 5; ++j, ++rank) {
            if (mInfieldOrder[rank] == 0) {
                mInfieldOrder[rank] = fielder->mUnk114;
                break;
            }
        }
    }
}

void RPBsbFielderManager::RankOutfield(const VEC3& target) {
    f32 cost[Count];
    for (int i = 6; i <= 8; ++i) {
        VEC3 pos = mpFielders[i]->GetPosition();
        cost[i] = AngleCost(pos, target);
        mOutfieldOrder[i] = 0;
    }
    RPBsbFielder* fielder;
    int i;
    int rank;
    for (i = 6; i <= 8; ++i) {
        f32 value = cost[i];
        int closer = 0;
        for (int j = 6; j <= 8; ++j) {
            if (cost[j] < value) {
                ++closer;
            }
        }
        rank = closer + 6;
        fielder = mpFielders[i];
        for (int j = 6; j <= 8; ++j, ++rank) {
            if (mOutfieldOrder[rank] == 0) {
                mOutfieldOrder[rank] = fielder->mUnk114;
                break;
            }
        }
    }
}

RPBsbFielder* RPBsbFielderManager::FindPosition(int position) const {
    for (int i = 0; i < Count; ++i) {
        RPBsbFielder* fielder = mpFielders[i];
        if (position == fielder->mUnk114) {
            return fielder;
        }
    }
    return NULL;
}

// The pitcher and catcher are excluded from the two angular rankings.
void RPBsbFielderManager::ApplyRanks() {
    for (int i = 2, rank = 0; i <= 5; ++rank, ++i) {
        int id = mInfieldOrder[i];
        RPBsbFielder* f = FindPosition(id);
        f->mAngleRank = rank;
    }
    for (int i = 6, rank = 0; i <= 8; ++rank, ++i) {
        int id = mOutfieldOrder[i];
        RPBsbFielder* f = FindPosition(id);
        f->mAngleRank = rank;
    }
}

void RPBsbFielderManager::Update(f32 step) {
    RPBsbTrainingBall* ball = mpBall;
    switch (mState) {
    case 0:
        if (ball->data->inPlay) {
            fn_802539B8(mpLanding, ball);
            mState = 10;
        }
        break;
    case 10:
        fn_802539B8(mpProjection, ball);
        ProjectBall(step);
        RankByDistance(fn_80254AD0(mpProjection->data));
        for (int i = 0; i < Count; ++i) {
            FindPosition(mDistanceOrder[i])->mDistanceRank = i;
        }
        RankInfield(fn_80254AD0(mpProjection->data));
        RankOutfield(fn_80254AD0(mpProjection->data));
        ApplyRanks();
        mTimer = 0.0f;
        ++mState;
        break;
    case 11:
        PredictLanding(step);
        SelectNearest();
        mTimer += step;
        if (mTimer > sRefreshTime) {
            mState = 10;
        }
        break;
    }
    for (int i = 0; i < Count; ++i) {
        RPBsbFielder* fielder = mpFielders[i];
        fielder->mpLink = reinterpret_cast<RPBsbPitchLink*>(ball);
        fielder->Update(step);
    }
}
