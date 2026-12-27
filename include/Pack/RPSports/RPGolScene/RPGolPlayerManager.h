#ifndef RP_GOL_PLAYER_MANAGER_H
#define RP_GOL_PLAYER_MANAGER_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPGolScene/RPGolUtlVec.h>

struct RPGolModel;
struct RPGolShotData {
    u8 pad[0xc];
    f32 power;
};

struct ClubSettings {
    ClubSettings();
    ~ClubSettings();
    u8 pad[0x37];
    bool finished;
    bool mUnk38;
    u8 pad39[3];
    f32 heading;
    nw4r::math::VEC2 aim;
    u8 pad48[0xC];
    Vec position;
    Vec lastPosition;
    u16 surface;
    u16 lastSurface;
    u8 pad70[4];
    f32 mUnk74;
    int strokes;
    int limit;
    bool useModelA;
    u8 pad81[3];
    int controller;
    u8 pad88[4];
    RPGolShotData* shot;
    u8 pad90[0x3C];

    bool AtLimit() const { return limit == strokes + 2; }
};

class RPGolPlayerManagerBase : public RP_DEBUG_STUB_1 {};

class RPGolPlayerManager : public RPGolPlayerManagerBase {
public:
    static void CreateInstance();
    static void DestroyInstance();
    RPGolPlayerManager();
    virtual ~RPGolPlayerManager();
    void LoadResource();
    void Reset();
    void StartHole(int player);
    void UpdateGuide();
    void UpdateModels();
    void Step();
    void DrawGuide();
    void EndShot();
    static bool HideGuide();
    void UpdateLayout();
    bool AllFinished() const;
    void SelectPlayer();
    void SetOrder(int hole);
    static void FinishCurrent();
    void CheckFirstShot();
    void DelayShot();


    ClubSettings players[4];
    ClubSettings* settings;
    int playerCount;
    bool mUnk33C;
    bool shotEnabled;
    int holdFrames;
    bool guideVisible;
    int practiceCount;
    int order[4];
    RPGolUtlVec guide[33];
    RPGolModel* helpBalls;
    RPGolModel* helpSquare;
    bool firstShot;
    int delay;

    bool ShowGuide() const;

    int CurrentIndex() const { return settings - players; }
    bool ShowBall(int i) const {
        if (players[i].strokes <= 0) {
            return false;
        }
        if (i == CurrentIndex() && !mUnk33C) {
            return true;
        }
        if (players[i].finished || players[i].AtLimit()) {
            return false;
        }
        return true;
    }
};

extern RPGolPlayerManager* lbl_804BF8D0;

#endif
