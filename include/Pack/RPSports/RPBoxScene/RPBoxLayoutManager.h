#ifndef RP_BOX_LAYOUT_MANAGER_H
#define RP_BOX_LAYOUT_MANAGER_H
#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSingleton.h>
#include <Pack/RPSports/RPBoxScene/RPBoxLayoutArg.h>

class RPSysLytResAccessor;
class RPSysMessage;
class RPBoxLytGauge;
class RPBoxLytJudge;
class RPBoxLytFTest;
class RPBoxLytExplain;

class RPBoxLayoutManager : public RP_DEBUG_STUB_1, public IRPSysHostIOSocket {
    RP_SINGLETON_DECL(RPBoxLayoutManager);

public:
    virtual void Create();
    virtual void LoadResource();
    virtual void Reset();
    virtual void Calculate();
    virtual void Draw();
    virtual void Finish();
    void Dispatch(RPBoxLayoutArg arg);
    void SetTime(int frames);
    void SetScale(f32 scale) { mScale = scale; }
    void SetTestValue(f32 value);
    bool IsExplaining() const;
    int GetJudgeState() const;
    RPSysLytResAccessor* GetAccessor() const {
        return mpAccessor;
    }
    RPSysMessage* GetMessage() const {
        return mpMessage;
    }

private:
    void DispatchJudge(const RPBoxLayoutArg& arg) DECOMP_DONT_INLINE;
    void DispatchTest(const RPBoxLayoutArg& arg) DECOMP_DONT_INLINE;
    void DispatchExplain(const RPBoxLayoutArg& arg) DECOMP_DONT_INLINE;

    RPSysLytResAccessor* mpAccessor; // at 0x8
    RPSysMessage* mpMessage;
    RPBoxLayoutArg mArg;    // at 0x10
    RPBoxLytGauge* mpGauge; // at 0x58
    u32 unk5C;
    RPBoxLytJudge* mpJudge;
    RPBoxLytFTest* mpTest;
    RPBoxLytExplain* mpExplain;
    f32 mScale;
    u8 unk70[0x8C - 0x70];
};

#endif
