#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <cstring>

struct GolfDemoContext;
extern GolfDemoContext* lbl_804BF868;
extern "C" const Vec* fn_80292294(GolfDemoContext*);
extern nw4r::math::VEC3 lbl_804A896C;

struct RPGolCourse {
    const char* name;
    int par;
    int type;
    f32 offsetX, offsetZ, angle;
    nw4r::math::VEC3 target;
    ~RPGolCourse() {}
};

static RPGolCourse sCourses[15] = {
    {"fc1", 4, 0, -136.0f, -216.0f, -2.9000001f, nw4r::math::VEC3(93.0f, 140.3f, -1522.8f)},
    {"fc3", 3, 3, 198.0f, -520.0f, 2.0999999f, nw4r::math::VEC3(160.5f, -6.5999999f, -374.20001f)},
    {"fc8", 5, 3, 958.0f, -246.0f, -4.3000002f, nw4r::math::VEC3(-489.70001f, -42.5f, -2095.6001f)},
    {"fc14", 3, 2, 64.0f, -380.0f, 2.4000001f, nw4r::math::VEC3(-79.400002f, 3.9000001f, -710.0f)},
    {"fc5", 5, 2, -1354.0f, -96.0f, -3.0f, nw4r::math::VEC3(409.20001f, 2.2f, -1959.8f)},
    {"fc16", 4, 1, -980.0f, -451.0f, -1.3f, nw4r::math::VEC3(199.8f, 110.5f, -1720.0f)},
    {"fc12", 4, 0, -331.0f, -940.0f, 2.4000001f, nw4r::math::VEC3(554.0f, 107.8f, -316.60001f)},
    {"fc9", 3, 2, -397.0f, -205.0f, 0.40000001f, nw4r::math::VEC3(335.0f, 195.10001f, -861.0f)},
    {"fc13", 5, 2, 1044.0f, -287.0f, -4.5f, nw4r::math::VEC3(-257.20001f, -61.799999f, -1466.4f)},
    {"fc11", 3, 3, 0.0f, -205.0f, -0.80000001f, nw4r::math::VEC3(0.0f, -24.0f, -910.0f)},
    {"E3", 4, 0, 0.0f, 0.0f, 0.0f, lbl_804A896C},
    {"survey", 5, 0, 0.0f, 0.0f, 0.0f, lbl_804A896C},
    {"angle", 5, 0, 0.0f, 0.0f, 0.0f, lbl_804A896C},
    {"fc18", 5, 0, 0.0f, 0.0f, 0.0f, lbl_804A896C},
};

static int sDirections[9];
static int sSpeeds[9];
static const char* sOnepat = "fc11";
static const char* sNearpin = "fc3";
static const char* sTarget = "fc11";
static bool sSpecial;
RPGolConfig* lbl_804BF8C4;

int RPGolConfig::FindCourse(const char* name) {
    for (int i = 0; i < 15; ++i) {
        if (std::strcmp(name, sCourses[i].name) == 0) return i;
    }
    return FindCourse("fc1");
}

void RPGolConfig::Shuffle(int count, int* order) {
    for (int i = 0; i < count; ++i) order[i] = -count;
    int used = 0;
    for (int i = 0; i < count; ++i) {
        int choice = RPUtlRandom::getU32(count - used);
        for (int j = 0; j < count; ++j) {
            if (order[j] < 0 && --choice < 0) {
                order[j] += count;
                ++used;
                order[i] += j;
                break;
            }
        }
    }
}

void RPGolConfig::GenerateWind(int first, int last, int low, int high) {
    int directions[8];
    int speeds[16];
    Shuffle(8, directions);
    Shuffle(16, speeds);
    int direction = 0;
    int speed = 0;
    for (int i = 0; i < 9; ++i) {
        if (i < first || i > last) {
            sDirections[i] = 8;
            sSpeeds[i] = 16;
            continue;
        }
        int value;
        do {
            value = speeds[speed++];
        } while (value < low || high < value);
        sSpeeds[i] = value;
        if (direction >= 8) {
            if (value == 0) {
                sDirections[i] = 0;
            } else {
                int index = first + RPUtlRandom::getU32(last - first);
                int reused = sDirections[index];
                sSpeeds[index] = 0;
                sDirections[i] = reused;
            }
        } else {
            sDirections[i] = directions[direction];
            if (value > 0) ++direction;
        }
    }
}

void RPGolConfig::CreateInstance() { lbl_804BF8C4 = new RPGolConfig(); }

void RPGolConfig::DestroyInstance() {
    delete lbl_804BF8C4;
    lbl_804BF8C4 = NULL;
}

RPGolConfig::RPGolConfig() : hole(15) {
    SetMode();
    mUnk9C = true;
    mUnk9D = false;
    mUnkA0 = 0;
    mUnkA4 = 0;
    mUnkA8 = 2;
    mUnkAC = 0;
    mUnkB0 = 0;
    mUnkB4 = 0;
    mUnkB8 = 0;
    mCourseIndex = 0;
    mPointIndex = 0;
    for (int i = 0; i < 16; ++i) {
        mCourses[i] = -1;
        mCounts[i] = 0;
        for (int j = 0; j < 32; ++j) mPoints[i][j] = -1;
    }
    mDefaultPoint = -1;
    for (int i = 0; i < 11; ++i) {
        mGroupCounts[i] = 0;
        for (int j = 0; j < 32; ++j) {
            mGroupCourses[i][j] = -1;
            mGroupPoints[i][j] = -1;
        }
    }
}

RPGolConfig::~RPGolConfig() {}

void RPGolConfig::Reset() { mUnkA4 = 0; }

const char* RPGolConfig::GetCourseName() { return sCourses[lbl_804BF8C4->hole].name; }

bool RPGolConfig::IsAvailable() { return true; }

void RPGolConfig::SetCourse(int index, int course) { mCourses[index] = course; }

void RPGolConfig::AddPoint(int index, int point, int group, bool single) {
    if (!single && group == 0) {
        mDefaultPoint = point;
        for (int i = 0; i < 16; ++i) {
            if (mCourses[i] != -1) AddPoint(i, point, 0, true);
        }
    } else {
        int n = mCounts[index]++;
        mPoints[index][n] = point;
        mGroups[index][n] = group;
        n = mGroupCounts[group]++;
        mGroupCourses[group][n] = mCourses[index];
        mGroupPoints[group][n] = point;
    }
}

void RPGolConfig::SetMode() {
    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    mode = 2;
    switch (mem->GetMode()) {
    case 0:
        sSpecial = false;
        SetTraining();
        break;
    case 1:
        sSpecial = false;
        SetFitness();
        break;
    case 2:
        SetStroke();
        break;
    default:
        sSpecial = false;
        break;
    }
}

void RPGolConfig::SetTraining() {
    switch (RPSportsStaticMem::GetInstance()->GetCurrentEvent()) {
    case 0: hole = FindCourse(sOnepat); mode = 3; break;
    case 1: hole = FindCourse(sNearpin); mode = 4; break;
    case 2: hole = FindCourse(sTarget); mode = 5; break;
    }
}

void RPGolConfig::SetFitness() {
    switch (RPSportsStaticMem::GetInstance()->GetCurrentEvent()) {
    case 0: hole = FindCourse(sOnepat); mode = 6; break;
    case 1: hole = FindCourse(sNearpin); mode = 7; break;
    case 2: hole = FindCourse(sTarget); mode = 8; break;
    }
}

static inline void StartRound(RPGolConfig* config, int start) {
    if (RPSportsStaticMem::GetInstance()->GetGolfStage() == 0) {
        sSpecial = RPSysCoreController::getActiveController()->down(0x100);
        config->hole = start;
    }
}

void RPGolConfig::SetStroke() {
    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    hole = mem->GetGolfStage() - 4;
    switch (mem->GetGolfCourse()) {
    case 0: StartRound(this, 0); mode = 9; break;
    case 1: StartRound(this, 0); mode = 10; break;
    case 2: StartRound(this, 3); mode = 11; break;
    case 3: StartRound(this, 6); mode = 12; break;
    default: sSpecial = false; break;
    }
    RPSportsStaticMem* saved = RPSportsStaticMem::GetInstance();
    if (!saved->GetGolfStage()) {
        for (u32 i = 0; i < 9; ++i) {
            for (int j = 0; j < 4; ++j) scores[i][j] = 0;
        }
        InitWind();
    } else {
        for (u32 i = 0; i < 9; ++i) {
            for (int j = 0; j < 4; ++j) scores[i][j] = saved->GetValue(i, j);
        }
    }
}

bool RPGolConfig::IsType1() { return sCourses[lbl_804BF8C4->hole].type == 1; }
bool RPGolConfig::IsType2() { return sCourses[lbl_804BF8C4->hole].type == 2; }
bool RPGolConfig::IsType3() { return sCourses[lbl_804BF8C4->hole].type == 3; }

static inline bool IsOnepat(int value) {
    bool result = true;
    if (value != 3 && value != 6) result = false;
    return result;
}

static inline bool IsNearpin(RPGolConfig* config, int value) {
    bool result = false;
    if (value == 4 || config->mode == 7) result = true;
    return result;
}

static inline bool IsTarget(RPGolConfig* config, int value) {
    bool result = false;
    if (value == 5 || config->mode == 8) result = true;
    return result;
}

static inline bool IsShortGame(RPGolConfig* config, int value) {
    bool result = true;
    if (!IsOnepat(value) && !IsNearpin(config, value)) result = false;
    return result;
}

bool RPGolConfig::IsTraining() {
    int value = lbl_804BF8C4->mode;
    RPGolConfig* config = lbl_804BF8C4;
    bool result = true;
    if (!IsShortGame(config, value) && !IsTarget(config, value)) result = false;
    return result;
}

void RPGolConfig::SelectPoint(int group, int* course, int* point) {
    int n = RPUtlRandom::getU32(mGroupCounts[group]);
    *course = mGroupCourses[group][n];
    *point = mGroupPoints[group][n];
}

void RPGolConfig::FindPoint(int course, int point) {
    for (mCourseIndex = 0; mCourseIndex < 16; ++mCourseIndex) {
        if (course == mCourses[mCourseIndex]) break;
    }
    for (mPointIndex = 0; mPointIndex < mCounts[mCourseIndex]; ++mPointIndex) {
        if (point == mPoints[mCourseIndex][mPointIndex]) break;
    }
}

void RPGolConfig::ChooseCourse() {
    mCourseIndex = -1;
    int count = 0;
    for (int i = 0; i < 3; ++i) {
        if (mCourses[i] != -1) ++count;
    }
    int choice = RPUtlRandom::getU32(count);
    for (int i = 0; i < 3; ++i) {
        if (mCourses[i] != -1 && choice-- == 0) {
            mCourseIndex = i;
            break;
        }
    }
}

int RPGolConfig::GetPar() { return sCourses[lbl_804BF8C4->hole].par; }
int RPGolConfig::GetPar(int index) { return sCourses[index].par; }
int RPGolConfig::GetHoleNumber() { return lbl_804BF8C4->hole + 1; }

bool RPGolConfig::NextHole() {
    SaveScores();
    int current = hole;
    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    if (current + 1 == mem->GetGolfStage() - 4) return true;
    switch (mode) {
    case 9: if (current >= 8) return false; break;
    case 10: if (current >= 2) return false; break;
    case 11: if (current >= 5) return false; break;
    case 12: if (current >= 8) return false; break;
    }
    mem->SetGolfStage(current + 5);
    return true;
}

void RPGolConfig::SaveScores() {
    RPSportsStaticMem* mem = RPSportsStaticMem::GetInstance();
    for (int p = 0; p < 4; ++p) scores[hole][p] = lbl_804BF8D0->players[p].strokes;
    for (u32 i = 0; i < 9; ++i) {
        for (int j = 0; j < 4; ++j) mem->SetValue(scores[i][j], i, j);
    }
}

void RPGolConfig::InitWind() {
    switch (mode) {
    case 9:
    default: GenerateWind(0, 8, 0, 15); break;
    case 10: GenerateWind(0, 2, 0, 5); break;
    case 11: GenerateWind(3, 5, 5, 10); break;
    case 12: GenerateWind(6, 8, 10, 15); break;
    }
}

void RPGolConfig::GetWind(int* direction, int* speed) {
    *direction = sDirections[hole];
    *speed = sSpeeds[hole];
}

int RPGolConfig::GetHoleCount() {
    int count = 3;
    if (lbl_804BF8C4->mode == 9) count = 9;
    return count;
}

static inline int FirstHole() {
    int first;
    switch (lbl_804BF8C4->mode) {
    case 9: first = 0; break;
    case 10: first = 0; break;
    case 11: first = 3; break;
    case 12: first = 6; break;
    }
    return first;
}

int RPGolConfig::GetAbsoluteHole(int index) { int start = FirstHole(); return start + index; }

int RPGolConfig::GetTotal(int player, bool includeCurrent) {
    int count = GetHoleIndex();
    int total = 0;
    if (includeCurrent) ++count;
    for (int i = 0; i < count; ++i) {
        int par = GetPar(GetAbsoluteHole(i));
        total += GetScore(i, player) - par;
    }
    return total;
}

int RPGolConfig::GetScore(int index, int player) {
    return lbl_804BF8C4->scores[GetAbsoluteHole(index)][player];
}

int RPGolConfig::GetRelativeScore(int index, int player) {
    int absolute = GetAbsoluteHole(index);
    return lbl_804BF8C4->scores[absolute][player] - sCourses[absolute].par;
}

bool RPGolConfig::IsFirstHole() { return GetHoleIndex() == 0; }
int RPGolConfig::GetHoleIndex() { return lbl_804BF8C4->hole - FirstHole(); }
bool RPGolConfig::IsSpecial() { return sSpecial; }

void RPGolConfig::OffsetMap(Vec* position) {
    RPGolCourse& course = sCourses[lbl_804BF8C4->hole];
    f32 z = position->z, x = position->x;
    position->x = x + course.offsetX;
    position->z = z + course.offsetZ;
}

void RPGolConfig::OffsetAngle(f32* angle) {
    *angle += sCourses[lbl_804BF8C4->hole].angle;
}

void RPGolConfig::LoadResource() {}

static inline bool IsZero(const nw4r::math::VEC3& v) {
    return 0.0f == v.x && 0.0f == v.y && 0.0f == v.z;
}

const Vec* RPGolConfig::GetMapTarget() {
    int index = lbl_804BF8C4->hole;
    const nw4r::math::VEC3& target = sCourses[index].target;
    if (IsZero(target)) {
        return fn_80292294(lbl_804BF868);
    }
    return reinterpret_cast<const Vec*>(&target);
}
