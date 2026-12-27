#ifndef RP_GOL_CONFIG_H
#define RP_GOL_CONFIG_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <nw4r/math.h>

class RPGolConfigBase : public RP_DEBUG_STUB_1 {};

class RPGolConfig : public RPGolConfigBase {
public:
    static void CreateInstance();
    static void DestroyInstance();
    RPGolConfig();
    virtual ~RPGolConfig();

    static int FindCourse(const char* name);
    static void Shuffle(int count, int* order);
    static void GenerateWind(int first, int last, int low, int high);
    void Reset();
    static const char* GetCourseName();
    static bool IsAvailable();
    void SetCourse(int index, int course);
    void AddPoint(int index, int point, int group, bool single);
    void SetMode() DECOMP_DONT_INLINE;
    void SetTraining();
    void SetFitness();
    void SetStroke();
    static bool IsType1();
    static bool IsType2();
    static bool IsType3();
    static bool IsTraining();
    void SelectPoint(int group, int* course, int* point);
    void FindPoint(int course, int point);
    void ChooseCourse();
    static int GetPar();
    static int GetPar(int hole);
    static int GetHoleNumber();
    bool NextHole();
    void SaveScores();
    void InitWind();
    void GetWind(int* direction, int* speed);
    static int GetHoleCount();
    static int GetAbsoluteHole(int hole);
    static int GetTotal(int player, bool includeCurrent);
    static int GetScore(int hole, int player);
    static int GetRelativeScore(int hole, int player);
    static bool IsFirstHole();
    static int GetHoleIndex();
    static bool IsSpecial();
    static void OffsetMap(Vec* position);
    static void OffsetAngle(f32* angle);
    void LoadResource();
    static const Vec* GetMapTarget();

    int scores[9][4];
    int mode;
    int hole;
    bool mUnk9C, mUnk9D;
    int mUnkA0, mUnkA4, mUnkA8, mUnkAC, mUnkB0, mUnkB4, mUnkB8;
    int mCourseIndex, mPointIndex;
    int mCourses[16];
    int mCounts[16];
    int mPoints[16][32];
    int mGroups[16][32];
    int mDefaultPoint;
    int mGroupCounts[11];
    int mGroupCourses[11][32];
    int mGroupPoints[11][32];

    bool IsFirstMode(int value) const {
        bool result = true;
        if (value != 4 && value != 7) {
            result = false;
        }
        return result;
    }

    bool IsSecondMode(int value) const {
        bool result = false;
        if (value == 3 || mode == 6) {
            result = true;
        }
        return result;
    }
};

extern RPGolConfig* lbl_804BF8C4;
#endif
