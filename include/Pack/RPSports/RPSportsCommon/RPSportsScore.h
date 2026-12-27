#ifndef RP_SPORTS_SCORE_H
#define RP_SPORTS_SCORE_H
#include <Pack/types_pack.h>

class RPSportsScore {
public:
    RPSportsScore();
    explicit RPSportsScore(int first);
    RPSportsScore(int first, int second);
    virtual ~RPSportsScore();
    int GetScore(int index) const;
    void SetScore(int index, int value);
    bool SelectBest(const RPSportsScore& rScore, RPSportsScore* pBest) const;
    static f32 ConvertMeters(f32 meters);
    void SetSport(int sport) { mSport = sport; }
    void SetEvent(int event) { mEvent = event; }
    void SetFormat(int format) { mFormat = format; }

private:
    int mSport;
    int mEvent;
    int mFormat;
    int mScores[3];
    int mUnk1C;
    int mUnk20;
};

#endif
