#ifndef RP_BSB_GAME_TEXT_2D_H
#define RP_BSB_GAME_TEXT_2D_H
#include <Pack/RPSports/RPBsbScene/RPBsbLytCommon.h>

class RPSysMessage;

class RPBsbGameText2D : public RPUtlLayoutObjBase {
public:
    static RPBsbGameText2D* spInstance;
    static void CreateInstance();
    static void DestroyInstance();
    virtual ~RPBsbGameText2D();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual void Stop();
    virtual void BindTextBoxes();

    RPSysMessage* GetMessage() const;
    void Show(int id, bool hold);
    bool IsShowing(int id) const;
    bool IsShowing() const;

    struct Entry {
        Entry(int id, int type, u32 group, u32 index, f32 delay, f32 duration,
              bool raised)
            : id(id), type(type), group(group), index(index), delay(delay),
              duration(duration), raised(raised) {}

        int id;
        int type;
        u32 group;
        u32 index;
        f32 delay;
        f32 duration;
        bool raised;
    };

private:
    class Label : public RPUtlObjBase {
    public:
        Label();
        virtual ~Label();
        virtual void Reset();
        virtual int Update();
        virtual int VF_0x1C();
        virtual void Stop();

        int mState;
        f32 mFrame;
        bool mHold;
        wchar_t mText[32];
        const Entry* mpEntry;
        Animation* mpAnimation;
        RPSysMessage* mpMessage;
    };

    RPBsbGameText2D();
    void SetText(const Entry* entry) DECOMP_DONT_INLINE;
    void ShowEntry(const Entry* entry, bool hold) DECOMP_DONT_INLINE;
    const wchar_t* FindMessage(int id) const;
    enum { LABEL_COUNT = 10, ANIMATION_COUNT = 5 };
    RPSysMessage* mpMessage;
    Label* mpLabels[LABEL_COUNT];
    int mUnk58;
};

#endif
