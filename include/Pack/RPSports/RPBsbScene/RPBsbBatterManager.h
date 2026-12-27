#ifndef RP_SPORTS_BSB_BATTER_MANAGER_H
#define RP_SPORTS_BSB_BATTER_MANAGER_H
#include <Pack/types_pack.h>

class RPBsbAvatar;
class RPBsbField;

class RPBsbBatterManager {
public:
    RPBsbBatterManager();
    virtual ~RPBsbBatterManager();
    virtual void VF_0xC();
    virtual void VF_0x10();

    void SetField(RPBsbField* pField);
    void SetBatter(int, int index, RPBsbAvatar* pBatter);
    void Reset();
    void Advance();
    RPBsbAvatar* GetCurrent() const;
    RPBsbAvatar* GetFirst() const;
    void UpdateTransform();
    void SetBatterValue(int value);

private:
    enum { NUM_BATTERS = 9 };

    s32 mState;                            // at 0x4
    int mTeam;                             // at 0x8
    f32 mUnkC;                             // at 0xC
    int mOrder[2];                         // at 0x10
    RPBsbAvatar* mpBatters[NUM_BATTERS];   // at 0x18
    RPBsbField* mpField;                   // at 0x3C
};

#endif
