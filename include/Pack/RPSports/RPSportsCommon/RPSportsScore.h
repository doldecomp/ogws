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
    static f32 ConvertMeters(f32 meters);

private:
    int mSport;
    int mEvent;
    int mFormat;
    int mScores[3];
    int mUnk1C;
    int mUnk20;
};

#endif
