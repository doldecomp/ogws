#ifndef RP_SPORTS_WIPE_TEXT_3D_H
#define RP_SPORTS_WIPE_TEXT_3D_H
#include <Pack/RPGraphics.h>
class WipeFade;
class WipeCapture;
class WipeSplit;
class WipeText;
class WipeNumber;
class WipeScore;

struct WipeView {
    RPGrpView* view;
    u8 viewNo, channel;
    RPGrpCamera* camera;
    RPGrpScreen* screen;
    u16 flags;
    s16 textId, numberId;
    void Reset() {
        viewNo = 0;
        channel = 0;
        camera = NULL;
        screen = NULL;
        view = NULL;
        flags = 0;
        textId = -1;
        numberId = -1;
    }
};
class RPSportsWipeText3D {
public:
    explicit RPSportsWipeText3D(u8 sport);
    void Configure();
    void CreateViews(u32 first, u32 second, u32 third);
    void ShowText(u32 channel, int index, int sound, f32 x, f32 y);
    void StartCapture(u32 channel, int type, const GXColor& color);
    bool IsCaptureDone() const;
    void StartFade(u32 channel, int mode);
    bool IsFadeDone() const;
    bool IsFadeActive() const;
    void StartSplit();
    void BeginSplit(u32 channel, int first, int second);
    void SetTextFlagA(int index);
    void SetTextFlagB(int index);
    bool IsTextDone(int index) const;
    void ShowNumber(u32 channel, int index, int value, f32 x, f32 y);
    bool IsNumberDone(int index) const;
    void ShowScore(u32 channel, int* end, int* start, int duration, f32 x,
                   f32 y);
    void ClearScore();

private:
    friend class WipeSplit;
    friend class WipeCapture;
    friend class WipeFade;
    friend class WipeText;
    friend class WipeNumber;
    u8 FindView(u32 channel);
    u8 sport, nextView, unk02;
    WipeView views[3];
    WipeCapture* capture;
    WipeFade* fade;
    WipeSplit* split;
    WipeText* text[18];
    WipeNumber* numbers[2];
    WipeScore* score;
    void* unkAC;
    u32 unkB0;
    void* unkB4;
};
#endif
