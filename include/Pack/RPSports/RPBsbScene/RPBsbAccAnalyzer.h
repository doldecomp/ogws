#ifndef RP_SPORTS_BSB_ACC_ANALYZER_H
#define RP_SPORTS_BSB_ACC_ANALYZER_H
#include <Pack/types_pack.h>

#include <egg/core/eggController.h>

class RPBsbAccAnalyzer {
public:
    RPBsbAccAnalyzer();
    virtual ~RPBsbAccAnalyzer();

    void Reset();
    void Update(EGG::CoreController* controller, int count);
    void BeginMagnitude(f32 threshold);
    void BeginZ(const EGG::Vector3f& threshold);
    f32 AverageY() const;
    f32 PeakDelta() const;

private:
    bool BelowMagnitude(const EGG::Vector3f& sample) const;
    bool BelowZ(const EGG::Vector3f& sample) const;

    typedef bool (RPBsbAccAnalyzer::*Test)(const EGG::Vector3f&) const;

    EGG::Vector3f* mpSamples; // at 0x4
    int mIndex;               // at 0x8
    int mStart;               // at 0xC
    int mEnd;                 // at 0x10
    f32* mpVertical;          // at 0x14
    int mVerticalIndex;       // at 0x18
    EGG::Vector3f mSum;       // at 0x1C
    Test mTest;               // at 0x28
    EGG::Vector3f mThreshold; // at 0x34
    f32 mMagnitude;           // at 0x40
};

#endif
