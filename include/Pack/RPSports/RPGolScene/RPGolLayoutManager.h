#ifndef RP_GOL_LAYOUT_MANAGER_H
#define RP_GOL_LAYOUT_MANAGER_H

#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPSports/RPGolScene/RPGolLayoutArg.h>

class RPSportsLytBase;
class RPSysMessage;
class RPSysLytResAccessor;

class RPGolLayoutManager {
public:
    struct Point {
        Point(f32 x, f32 y) : x(x), y(y) {}
        f32 x;
        f32 y;
    };

    static void CreateInstance();
    static void DestroyInstance();
    RPGolLayoutManager();
    virtual ~RPGolLayoutManager();

    void Configure(u8 view, u8 secondView, int x, int y, u8 overlayView, u32 group);
    void LoadResource(EGG::Archive* local, EGG::Archive* shared, RPSysMessage* message);
    void Reset();
    void Update();
    void Draw(u8 view, RPGrpRenderer::RenderPassState pass);
    void SetVisible(int index, bool visible);
    bool IsFinished(int index);
    Point GetClubPosition() const;
    RPGolLayoutArg* GetArg() const { return mpArg; }
    Point GetShotPosition() const;
    int GetShotWidth() const;
    int GetShotHeight() const;

private:
    struct Entry {
        RPSportsLytBase* layout;
        bool visible;
        bool active;
        int frames;
    };

    u8 mView;
    u8 mSecondView;
    u8 mOverlayView;
    Entry mEntries[14];
    RPSysLytResAccessor* mpAccessors[3];
    RPGolLayoutArg* mpArg;
    int mLastVisible;
    int mX;
    int mY;
};

extern RPGolLayoutManager* lbl_804BF948;

#endif
