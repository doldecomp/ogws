#ifndef RP_BSB_VS_SCORE_2D_H
#define RP_BSB_VS_SCORE_2D_H
#include <Pack/RPSports/RPBsbScene/RPBsbObjectBase.h>

class RPBsbLytVsGame;
struct RPBsbVsScoreData;

class RPBsbVsScore2D : public RPUtlObjBase {
public:
    explicit RPBsbVsScore2D(RPBsbVsScoreData* data);
    virtual ~RPBsbVsScore2D();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual int VF_0x1C();
    virtual void Stop();

    void SetLayout(RPBsbLytVsGame* layout);
    void Show();
    void Hide();
    void ChangeScore(int team, int score);
    void UpdateStatusText();

private:
    class Lamp : public RPUtlObjBase {
    public:
        Lamp() : state(0), type(0), count(-1), frame(0.0f), delay(0.0f), layout(NULL) {}
        virtual ~Lamp();
        virtual void Reset();
        virtual int Update();

        void SetCount(int value) {
            if (count != value) {
                state = 1;
                frame = 0.0f;
                count = value;
            }
        }

        int state;
        int type;
        int count;
        f32 frame;
        f32 delay;
        RPBsbLytVsGame* layout;
    };

    int mVisible;
    int mScoreState;
    int mTeam;
    int mScore;
    f32 mFrame;
    RPBsbVsScoreData* mpData;
    RPBsbLytVsGame* mpLayout;
    Lamp* mpLamps[3];
};
#endif
