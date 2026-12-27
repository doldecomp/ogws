#ifndef RP_GOL_PLAYER_MANAGER_H
#define RP_GOL_PLAYER_MANAGER_H
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPGolScene/RPGolUtlVec.h>

#include <Pack/RPSports/RPGolScene/RPGolPlayer.h>

struct RPGolModel;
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


    RPGolPlayer players[4];
    RPGolPlayer* settings;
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
