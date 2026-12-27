#ifndef RP_BSB_FIELD_H
#define RP_BSB_FIELD_H
#include <Pack/RPSports/RPBsbScene/RPBsbKCol.h>
#include <nw4r/math.h>

class RPGrpModel;
class RPGrpCaptureTexture;
class RPGrpShadowTexture;
class RPBsbSoundActor;
class RPBsbFielder;
class RPBsbPitcher;
class RPBsbTrainingBatter;
class RPBsbFielderManager;
class RPBsbTrainingBall;
class RPSysKokeshiIcon;

// Provisional interface shared with the training target models.
class RPUtlModelSimpleBase {
public:
    RPUtlModelSimpleBase();
    virtual ~RPUtlModelSimpleBase();
    RPGrpModel* model;
};

class RPBsbFieldBoard : public RPUtlModelSimpleBase {
public:
    virtual ~RPBsbFieldBoard();
    virtual void LoadScore(const char* file, const char* name);
    virtual void LoadScreen(const char* file, const char* name);
    virtual void Reset();
    virtual void Update();
    virtual void Draw();
    bool visible;
};

struct RPBsbFieldTest {
    RPBsbFieldTest() : mask(13), enabled(true), flag(false) {}
    ~RPBsbFieldTest();
    nw4r::math::VEC3 offset;
    int type;
    int mask;
    bool enabled;
    bool flag;
};

class RPBsbField : public RPBsbKCol, public RPUtlModelSimpleBase {
public:
    RPBsbField();
    virtual ~RPBsbField();
    virtual bool CheckSphere(Result& result, const EGG::Vector3f& position, f32 radius);
    virtual void Create();
    virtual void Load();
    virtual void Reset();
    virtual void Update();
    virtual void UpdateScene();
    virtual void Draw();
    void Init() { Create(); }
    void SetBoard(int board);
    void SetCpu(int team, int cpu);
    void SetCpuIndex(int team, int index);
    void CreateIcons();
    void SetDigit(bool visible, int team, int column, int value);
    void SetScreenTexture();
    void ResetShadow(int player);
    void SetPitcherShadow(RPBsbPitcher* pitcher);
    void SetBatterShadow(RPBsbTrainingBatter* batter);
    nw4r::math::VEC3 GetTeamPosition(int team) const;
    nw4r::math::VEC3 GetFielderPosition(int index) const;
    nw4r::math::VEC3 GetPositionA(int index) const;
    nw4r::math::VEC3 GetPositionB(int index) const;
    EGG::Vector3f GetHome() const;
    bool BehindPlate(const nw4r::math::VEC3& pos) const;
    bool BehindLine(const nw4r::math::VEC3& pos) const;
    bool IsFoul(const nw4r::math::VEC3& pos) const;
    bool Outside20(const nw4r::math::VEC3& pos) const;
    bool Outside130(const nw4r::math::VEC3& pos) const;
    bool IsLongHit(const nw4r::math::VEC3& pos) const;
    bool NearHome(const nw4r::math::VEC3& pos) const;
    bool InRange(RPBsbTrainingBall* ball, f32 degrees) const;
    void UpdateFielders(RPBsbFielderManager* mgr);
    void UpdateFielder(RPBsbFielder* fielder);

    nw4r::math::VEC3 mScale;
    nw4r::math::MTX34 mMatrix;
    RPBsbSoundActor* mpSound;
    RPGrpShadowTexture* mpShadows[2];
    f32 mRate;
    bool mActive;
    RPBsbFieldBoard* mpBoards[2];
    RPGrpCaptureTexture* mpCapture;
    int mCpuIndex[2];
    int mCpu[2];
    RPSysKokeshiIcon* mpIcons[2];
};
#endif
