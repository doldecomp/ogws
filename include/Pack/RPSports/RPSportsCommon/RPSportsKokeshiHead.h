#ifndef RP_SPORTS_KOKESHI_HEAD_H
#define RP_SPORTS_KOKESHI_HEAD_H
#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPKernel/RPSysKokeshi.h>

class RPSportsKokeshiHead : public RPSysKokeshi, public IRPSysHostIOSocket {
public:
    explicit RPSportsKokeshiHead(const RPSysKokeshiGenInfo* pGenInfo);
    virtual ~RPSportsKokeshiHead() override;

    void Init();
    bool IsFavorite() const { return mAdditionalInfo.favorite; }
    void Calc(bool useSecondGroup);
    void SetTransform(const EGG::Matrix34f& rMtx, const EGG::Vector3f& rScale);

private:
    enum { Flag_Entry = 1 << 0 };
    u32 mFlags;             // at 0xB8
    EGG::Vector3f mScale;   // at 0xBC
    EGG::Matrix34f mMtx;    // at 0xC8
};

#endif
