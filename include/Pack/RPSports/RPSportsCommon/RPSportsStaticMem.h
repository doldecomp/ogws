#ifndef RP_SPORTS_STATIC_MEM_H
#define RP_SPORTS_STATIC_MEM_H
#include <Pack/RPSingleton.h>

class RPSportsStaticMem {
    RP_SINGLETON_DECL(RPSportsStaticMem);

public:
    s32 GetCurrentSport() const { return mCurrentSport; }
    void SetMode(u32 mode) { mUnk8 = mode; }
    void SetCurrentSport(s32 sport) { mCurrentSport = sport; }
    void SetCurrentEvent(s32 event) { mCurrentEvent = event; }
    s32 GetCurrentEvent() const { return mCurrentEvent; }
    s32 GetMode() const { return mUnk8; }

    int GetGolfStage() const { return mUnk10; }
    void SetGolfStage(int stage) { mUnk10 = stage; }
    int GetGolfCourse() const { return mUnkAC; }

    u32 GetRound() const { return mRound; }
    u32 BeginRound() {
        mCurrentSport = mSports[mRound];
        mCurrentEvent = mEvents[mRound];
        return ++mRound;
    }

    void SetValue(u32 value, int index, int player);
    u32 GetValue(int index, int player) const;
    void SetCurrentScore(u16 score);
    void NextScene();
    void SetEvents(s32* sports, s32* events);
    u8 GetEventIndex(int sport, int event) const;
    void SetScore(u16 score, int index);
    u16 GetScore(int index) const;
    void GetEvent(s32* sport, s32* event, int index);
    void SetComplete();
    void Reset();

private:
    s32 mCurrentSport;
    u32 mUnk8;
    s32 mCurrentEvent;
    u32 mUnk10;
    u32 mValues[9][4];
    u16 mScores[3];
    u32 mUnkAC;
    u32 mRound;
    s32 mSports[3];
    s32 mEvents[3];
    bool mComplete;
};

#endif
