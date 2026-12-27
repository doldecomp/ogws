#ifndef RP_BSB_LYT_COMMON_H
#define RP_BSB_LYT_COMMON_H
#include <Pack/RPSports/RPBsbScene/RPBsbObjectBase.h>

#include <nw4r/ut/ut_Color.h>

class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytTextBox;

// Provisional interface for the layout utility used by the Baseball HUD.
class RPUtlLayoutObjBase : public RPUtlObjBase {
public:
    class Animation {
    public:
        void Bind(const char* name);
        void PlayForward();
        void PlayReverse();
        void Reset();
        void HoldFirstFrame();
        void Play();
        void SetRate(f32 rate);
        void SetFrame(f32 frame);
        void Stop();
        void Resume();
        bool IsFinished() const;

    private:
        u32 unk0;
        RPSysLytAnmObj* mpAnimation;
        RPSysLayout* mpLayout;
        u8 unkC[8];
    };
    RPUtlLayoutObjBase();
    virtual ~RPUtlLayoutObjBase();
    virtual int Update();
    virtual int VF_0x1C();
    virtual void BindTextBoxes();
    void Allocate(int animations, int textBoxes);
    void Load(const char* archive, const char* layout);
    Animation* CreateAnimation(int index, const char* name, int count);
    Animation* GetAnimation(int index);
    RPSysLytTextBox* GetTextBox(int index);
    void SetTextBox(int index, RPSysLytTextBox* pTextBox);

protected:
    void* mpAccessor;
    RPSysLayout* mpLayout;
    Animation* mpAnimations;
    int mAnimationCount;
    RPSysLytTextBox** mppTextBoxes;
    int mTextBoxCount;
};

class RPBsbLytCommon : public RPUtlLayoutObjBase {
public:
    RPBsbLytCommon();
    virtual ~RPBsbLytCommon();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual void Stop();
    virtual void BindTextBoxes();
    void ShowSpeed(s32 speed, bool highlight);
    void HideSpeed();
    void SetDistance(s32 distance);
    void SetPitchName(u32 group, u32 index);
    void SetSpeedUnit(u32 group, u32 index);
    void SetDistanceUnit(u32 group, u32 index);
    void ShowDistance();
    void HideDistance();
    void SetSpeed(s32 speed, const nw4r::ut::Color& color) DECOMP_DONT_INLINE;

private:
    f32 mUnk2C;
};
#endif
