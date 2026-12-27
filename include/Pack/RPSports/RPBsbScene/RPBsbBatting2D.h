#ifndef RP_BSB_BATTING_2D_H
#define RP_BSB_BATTING_2D_H
#include <Pack/RPSports/RPBsbScene/RPBsbLytCommon.h>

class RPBsbBatting2D : public RPUtlLayoutObjBase {
public:
    RPBsbBatting2D();
    virtual ~RPBsbBatting2D();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void Reset();
    virtual int Update();
    virtual void Stop();
    virtual void BindTextBoxes();

    void Show();
    void Hide();
    void AnimateRemaining(s32 value);
    void AnimateHits(s32 value);
    void ShowHits();
    void HideHits();
    void SetCombo(s32 value);
    void SetRemaining(s32 value);
    void SetHits(s32 value);

private:
    class Counter : public RPUtlObjBase {
    public:
        Counter() : state(0), frame(0.0f), value(0), type(0), animation(NULL),
                    pane(NULL), owner(NULL) {}
        virtual ~Counter();
        virtual int Update();
        void Show(s32 count) {
            if (!IsActive()) {
                state = 0;
                frame = 0.0f;
                value = count;
                Start(0x4000, 0);
            }
        }
        int state;
        f32 frame;
        s32 value;
        int type;
        Animation* animation;
        void* pane;
        RPBsbBatting2D* owner;
    };

    class Combo : public RPUtlObjBase {
    public:
        Combo() : state(0), intro(NULL), loop(NULL), mark(NULL), count(NULL) {}
        virtual ~Combo();
        virtual int Update();
        void Show() {
            if (!IsActive()) {
                state = 0;
                Start(0x4000, 0);
            }
        }
        int state;
        Animation* intro;
        Animation* loop;
        void* mark;
        void* count;
    };

    Counter* mpRemaining;
    Counter* mpHits;
    Combo* mpCombo;
    f32 mFrame;
};
#endif
